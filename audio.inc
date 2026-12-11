; WASAPI endpoints use the Windows shared-mode converter to supply stereo PCM16.
.data
align 8
clsEnumerator dd 0bcde0395h
    dw 0e52fh,467ch
    db 8eh,3dh,0c4h,57h,92h,91h,69h,2eh
iidEnumerator dd 0a95664d2h
    dw 9614h,4f35h
    db 0a7h,46h,0deh,8dh,0b6h,36h,17h,0e6h
iidAudioClient dd 01cb9ad4ch
    dw 0dbfah,4c32h
    db 0b1h,78h,0c2h,0f5h,68h,0a7h,03h,0b2h
iidCapture dd 0c8adbd64h
    dw 0e71eh,48a0h
    db 0a4h,0deh,18h,5ch,39h,5ch,0d3h,17h
pcmFormat dw 1,2
    dd 48000,192000
    dw 4,16,0
.data?
align 8
enumerator dq ?
endpoint dq ?
; Each source has a client, capture service, and a flag indicating Start succeeded.
speakers dq 3 dup(?)
microphone dq 3 dup(?)
packetBytes dq ?
packetFrames dd ?
packetFlags dd ?
packetClock dq ?
clockFreq dq ?
epoch dq ?
audioCursor dq ?
align 16
PUBLIC mixRing
mixRing dd 65536 dup(?)
audioBlock dd 1024 dup(?)

.code
routine clock100ns,40
    lea rcx,[rsp+32]
    call QueryPerformanceCounter
    mov rax,[rsp+32]
    mov ecx,10000000
    mul rcx
    div clockFreq
finish clock100ns

routine closeEndpoint,32,rsi
    mov rsi,rcx
    cmp byte ptr [rsi+16],0
    je releaseEndpoint
    method 11,qword ptr [rsi]
    mov byte ptr [rsi+16],0
releaseEndpoint:
    release [rsi+8]
    release [rsi]
finish closeEndpoint

routine openEndpoint,64,rbx,rsi,rdi
    ; RCX source record, EDX data flow (0 render loopback, 1 microphone).
    mov rsi,rcx
    mov ebx,edx
    method 4,enumerator,rbx,0,OFFSET endpoint
    failed endpointFailed
    method 3,endpoint,OFFSET iidAudioClient,23,0,rsi
    mov edi,eax
    release endpoint
    test edi,edi
    js endpointFailed
    mov edx,88000000h                ; AUTOCONVERTPCM | SRC_DEFAULT_QUALITY
    test ebx,ebx
    jnz initialize
    or edx,20000h                    ; LOOPBACK
initialize:
    method 3,qword ptr [rsi],0,rdx,3000000,0,OFFSET pcmFormat,0
    failed endpointFailed
    lea rax,[rsi+8]
    method 14,qword ptr [rsi],OFFSET iidCapture,rax
    failed endpointFailed
    method 10,qword ptr [rsi]
    failed endpointFailed
    mov byte ptr [rsi+16],1
    mov eax,1
    jmp endpointReturn
endpointFailed:
    win closeEndpoint,rsi
    xor eax,eax
endpointReturn:
finish openEndpoint

; Place one timestamped packet in a common timeline, saturating both PCM channels.
; RCX points to PCM16 stereo, EDX is the frame count, R8 is signed start frame.
mixPacket PROC
    mov r9,audioCursor
mixNext:
    test edx,edx
    jz mixDone
    cmp r8,r9
    jl mixSkip
    mov rax,r8
    sub rax,r9
    cmp rax,65536
    jae mixDone
    movzx eax,r8w
    lea r10,mixRing
    movd xmm0,dword ptr [r10+rax*4]
    movd xmm1,dword ptr [rcx]
    paddsw xmm0,xmm1
    movd dword ptr [r10+rax*4],xmm0
mixSkip:
    add rcx,4
    inc r8
    dec edx
    jmp mixNext
mixDone:
    ret
mixPacket ENDP

; At 48 kHz, three frames take 625 units of 100 ns.
audioFrameTime PROC
    imul rax,625
    xor edx,edx
    mov ecx,3
    div rcx
    ret
audioFrameTime ENDP

routine drainEndpoint,56,rsi,rdi
    mov rsi,rcx
    cmp qword ptr [rsi+8],0
    je drainDone
nextPacket:
    method 3,qword ptr [rsi+8],OFFSET packetBytes,OFFSET packetFrames,OFFSET packetFlags,0,OFFSET packetClock
    failed drainReturn
    cmp packetFrames,0
    je drainDone
    test packetFlags,2
    jnz releasePacket
    mov rax,packetClock
    test packetFlags,4
    jz packetTime
    call clock100ns
    mov rdi,rax
    mov eax,packetFrames
    call audioFrameTime
    sub rdi,rax
    mov rax,rdi
packetTime:
    sub rax,epoch
    imul rax,3
    cqo
    mov ecx,625
    idiv rcx
    mov edx,packetFrames
    win mixPacket,packetBytes,rdx,rax
releasePacket:
    mov edx,packetFrames
    method 4,qword ptr [rsi+8],rdx
    failed drainReturn
    jmp nextPacket
drainDone:
    xor eax,eax
drainReturn:
finish drainEndpoint

routine flushAudio,48,rbx,rsi,rdi
    ; RCX is the elapsed recording time up to which audio is due.
    imul rax,rcx,3
    xor edx,edx
    mov ecx,625
    div rcx
    mov rdi,rax
flushAgain:
    mov rax,rdi
    sub rax,audioCursor
    jbe flushDone
    mov ebx,1024
    cmp rax,rbx
    cmovb rbx,rax
    mov rdx,audioCursor
    lea rsi,audioBlock
    lea r10,mixRing
    mov ecx,ebx
copyBlock:
    movzx eax,dx
    mov r8d,[r10+rax*4]
    mov dword ptr [r10+rax*4],0
    mov [rsi],r8d
    add rsi,4
    inc rdx
    dec ecx
    jnz copyBlock
    mov rax,audioCursor
    call audioFrameTime
    mov rsi,rax
    mov rax,audioCursor
    add rax,rbx
    call audioFrameTime
    sub rax,rsi
    lea rdx,[rbx*4]
    mov r10d,audioTrack
    win writeSample,OFFSET audioBlock,rdx,rsi,rax,r10
    failed flushReturn
    add audioCursor,rbx
    jmp flushAgain
flushDone:
    xor eax,eax
flushReturn:
finish flushAudio


routine drainInputs,40
    win drainEndpoint,OFFSET speakers
    failed inputsDone
    win drainEndpoint,OFFSET microphone
inputsDone:
finish drainInputs
