# WASAPI loopback, Windows voice processing and clock-aligned mixing.

.text
EncodeCapturedAudio:
    .seh_proc EncodeCapturedAudio
    push r15
    .seh_pushreg r15
    push r14
    .seh_pushreg r14
    push r13
    .seh_pushreg r13
    push r12
    .seh_pushreg r12
    push rsi
    .seh_pushreg rsi
    push rdi
    .seh_pushreg rdi
    push rbp
    .seh_pushreg rbp
    push rbx
    .seh_pushreg rbx
    sub rsp, 136
    .seh_stackalloc 136
    movaps xmmword ptr [rsp + 112], xmm6
    .seh_savexmm xmm6, 112
    .seh_endprologue
    mov esi, ecx
    mov rax, qword ptr [rip + __security_cookie]
    xor rax, rsp
    mov qword ptr [rsp + 104], rax
    lea rcx, [rsp + 48]
    call qword ptr [rip + __imp_QueryPerformanceCounter]
    cmp qword ptr [rip + gMic], 0
    je .LEncodeCapturedAudio_13
    mov dword ptr [rsp + 44], esi
    mov r8, qword ptr [rip + gTickFreq]
    mov rcx, qword ptr [rsp + 48]
    mov edx, 10000000
    xor r9d, r9d
    call MFllMulDiv
    mov rdi, rax
    lea rbp, [rsp + 80]
    xorps xmm6, xmm6
    lea rsi, [rsp + 68]
    lea rbx, [rsp + 72]
    lea r14, [rsp + 56]
    lea r15, [rsp + 64]
.LEncodeCapturedAudio_2:
    and qword ptr [rbp + 16], 0
    movups xmmword ptr [rbp], xmm6
    mov rcx, qword ptr [rip + gMic+8]
    mov qword ptr [rsp + 72], rcx
    mov rax, qword ptr [rcx]
    xor edx, edx
    call qword ptr [rax + 24]  # IMediaBuffer_SetLength
    test eax, eax
    js .LEncodeCapturedAudio_5
    mov rcx, qword ptr [rip + gMic]
    mov rax, qword ptr [rcx]
    mov qword ptr [rsp + 32], rsi
    xor edx, edx
    mov r8d, 1
    mov r9, rbx
    call qword ptr [rax + 176]  # IMediaObject_ProcessOutput
    test eax, eax
    js .LEncodeCapturedAudio_5
    mov rcx, qword ptr [rip + gMic+8]
    mov rax, qword ptr [rcx]
    mov rdx, r14
    mov r8, r15
    call qword ptr [rax + 40]  # IMediaBuffer_GetBufferAndLength
.LEncodeCapturedAudio_5:
    test eax, eax
    js .LEncodeCapturedAudio_11
    mov r12d, dword ptr [rsp + 64]
    test r12d, r12d
    je .LEncodeCapturedAudio_11
    shr r12d
    mov rcx, qword ptr [rsp + 88]
    mov edx, 16000
    mov r8d, 10000000
    xor r9d, r9d
    call MFllMulDiv
    mov r13, rax
    mov edx, 16000
    mov r8d, 10000000
    mov rcx, rdi
    xor r9d, r9d
    call MFllMulDiv
    lea rdx, [rax - 32000]
    mov rcx, qword ptr [rip + gMic+24]
    cmp rcx, rdx
    jg .LEncodeCapturedAudio_9
    mov rcx, rax
    sub rcx, r12
.LEncodeCapturedAudio_9:
    add rax, 1600
    cmp r13, rdx
    mov r8, r13
    cmovl r8, rcx
    cmp r13, rax
    cmovg r8, rcx
    test r13, r13
    cmovle r8, rcx
    mov rcx, qword ptr [rsp + 56]
    mov edx, r12d
    call Microphone_Store
    test byte ptr [rsp + 83], 1
    jne .LEncodeCapturedAudio_2
    mov esi, dword ptr [rsp + 44]
    jmp .LEncodeCapturedAudio_13
.LEncodeCapturedAudio_11:
    test eax, eax
    mov esi, dword ptr [rsp + 44]
    jns .LEncodeCapturedAudio_13
    call Microphone_Stop
    lea rcx, [rip + textTheMicrophoneStoppedSendingAudio]
    lea rdx, [rip + textUniversalRecorder]
    mov r8d, 2
    call ShowNotification
.LEncodeCapturedAudio_13:
    mov r8, qword ptr [rip + gEncoder+24]
    test r8, r8
    je .LEncodeCapturedAudio_38
    mov r9, qword ptr [rsp + 48]
    test esi, esi
    je .LEncodeCapturedAudio_16
    xor ecx, ecx
    jmp .LEncodeCapturedAudio_17
.LEncodeCapturedAudio_16:
    mov rax, qword ptr [rip + gTickFreq]
    mov rcx, -8
    cqo
    idiv rcx
    mov rcx, rax
.LEncodeCapturedAudio_17:
    add rcx, r9
    sub rcx, r8
    jle .LEncodeCapturedAudio_38
    mov r8, qword ptr [rip + gTickFreq]
    mov edx, dword ptr [rip + gEncoder+660]
    xor r9d, r9d
    call MFllMulDiv
    mov rsi, rax
.LEncodeCapturedAudio_19:
    cmp dword ptr [rip + gHasPlayback], 0
    je .LEncodeCapturedAudio_37
    mov r13, qword ptr [rsp + 48]
    mov r15d, dword ptr [rip + gAudio+84]
    mov eax, dword ptr [rip + gAudio+88]
    sub eax, r15d
    cmp eax, 20
    jb .LEncodeCapturedAudio_37
    mov r12, qword ptr [rip + gAudio+72]
    mov ecx, dword ptr [rip + gAudio+80]
    dec ecx
    and r15d, ecx
    mov edi, dword ptr [r12 + r15]
    mov rcx, qword ptr [rip + gAudio+16]
    movzx ecx, word ptr [rcx + 12]
    imul ecx, edi
    add ecx, 20
    cmp eax, ecx
    jb .LEncodeCapturedAudio_37
    mov rbx, qword ptr [r12 + r15 + 4]
    mov r14, qword ptr [r12 + r15 + 12]
    cmp byte ptr [rip + gAudio+49], 1
    jne .LEncodeCapturedAudio_28
    test r13, r13
    je .LEncodeCapturedAudio_27
    mov rdx, qword ptr [rip + gAudio+40]
    imul rbp, rdx, 500
    mov r8d, 10000000
    mov rcx, r14
    xor r9d, r9d
    call MFllMulDiv
    mov rcx, r13
    sub rcx, rax
    imul rax, rcx, 1000
    mov rcx, rbp
    neg rcx
    cmp rax, rcx
    setge cl
    cmp rax, rbp
    setle al
    test cl, al
    jne .LEncodeCapturedAudio_26
    mov byte ptr [rip + gAudio+48], 0
    mov rax, qword ptr [rip + gAudio+16]
    mov r8d, dword ptr [rax + 4]
    mov rdx, qword ptr [rip + gAudio+40]
    mov rcx, rdi
    xor r9d, r9d
    call MFllMulDiv
    sub r13, rax
    mov qword ptr [rip + gAudio+24], r13
.LEncodeCapturedAudio_26:
    mov qword ptr [rip + gAudio+32], rbx
.LEncodeCapturedAudio_27:
    mov byte ptr [rip + gAudio+49], 0
.LEncodeCapturedAudio_28:
    cmp byte ptr [rip + gAudio+48], 1
    jne .LEncodeCapturedAudio_30
    mov rdx, qword ptr [rip + gAudio+40]
    mov r8d, 10000000
    mov rcx, r14
    xor r9d, r9d
    call MFllMulDiv
    jmp .LEncodeCapturedAudio_31
.LEncodeCapturedAudio_30:
    mov r14, qword ptr [rip + gAudio+24]
    mov rax, qword ptr [rip + gAudio+16]
    mov r8d, dword ptr [rax + 4]
    mov rdx, qword ptr [rip + gAudio+40]
    sub rbx, qword ptr [rip + gAudio+32]
    mov rcx, rbx
    xor r9d, r9d
    call MFllMulDiv
    add rax, r14
.LEncodeCapturedAudio_31:
    mov r8, qword ptr [rip + gTickFreq]
    mov edx, dword ptr [rip + gEncoder+660]
    sub rax, qword ptr [rip + gEncoder+24]
    mov rcx, rax
    xor r9d, r9d
    call MFllMulDiv
    cmp rax, rsi
    jge .LEncodeCapturedAudio_37
    mov rbx, rax
    mov rcx, rax
    call EncodeSilenceUntil
    mov rax, qword ptr [rip + gNextAudioFrame]
    mov r14, rax
    sub r14, rbx
    mov rcx, rdi
    sub rcx, r14
    jle .LEncodeCapturedAudio_36
    mov rbx, rsi
    sub rbx, rax
    cmp rcx, rbx
    cmovl rbx, rcx
    test ebx, ebx
    je .LEncodeCapturedAudio_35
    lea rax, [r12 + r15]
    add rax, 20
    mov ecx, dword ptr [rip + gEncoder+656]
    imul rcx, r14
    add rcx, rax
    mov edx, ebx
    call EncodeAudioFrames
.LEncodeCapturedAudio_35:
    mov eax, ebx
    add rax, r14
    cmp rax, rdi
    jl .LEncodeCapturedAudio_37
.LEncodeCapturedAudio_36:
    mov rax, qword ptr [rip + gAudio+16]
    movzx eax, word ptr [rax + 12]
    imul eax, edi
    add eax, 20
    mov ecx, dword ptr [rip + gAudio+88]
    mov ecx, dword ptr [rip + gAudio+84]
    lock  add dword ptr [rip + gAudio+84], eax
    jmp .LEncodeCapturedAudio_19
.LEncodeCapturedAudio_37:
    mov rcx, rsi
    call EncodeSilenceUntil
.LEncodeCapturedAudio_38:
    mov rcx, qword ptr [rsp + 104]
    xor rcx, rsp
    call __security_check_cookie
    movaps xmm6, xmmword ptr [rsp + 112]
    add rsp, 136
    pop rbx
    pop rbp
    pop rdi
    pop rsi
    pop r12
    pop r13
    pop r14
    pop r15
    ret
    .seh_endproc

AudioCapture_Stop:
    .seh_proc AudioCapture_Stop
    push rsi
    .seh_pushreg rsi
    sub rsp, 32
    .seh_stackalloc 32
    .seh_endprologue
    mov byte ptr [rip + gAudio+50], 1
    mov rcx, qword ptr [rip + gAudio+56]
    call qword ptr [rip + __imp_SetEvent]
    mov rcx, qword ptr [rip + gAudio+64]
    mov edx, -1
    call qword ptr [rip + __imp_WaitForSingleObject]
    mov rcx, qword ptr [rip + gAudio+64]
    mov rsi, qword ptr [rip + __imp_CloseHandle]
    call rsi
    mov rcx, qword ptr [rip + gAudio+56]
    call rsi
    mov rcx, qword ptr [rip + gAudio+72]
    mov rsi, qword ptr [rip + __imp_UnmapViewOfFileEx]
    xor edx, edx
    call rsi
    mov ecx, dword ptr [rip + gAudio+80]
    add rcx, qword ptr [rip + gAudio+72]
    xor edx, edx
    call rsi
    mov rcx, qword ptr [rip + gAudio+16]
    call qword ptr [rip + __imp_CoTaskMemFree]
    mov rcx, qword ptr [rip + gAudio+8]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # IAudioCaptureClient_Release
    mov rcx, qword ptr [rip + gAudio]
    mov rax, qword ptr [rcx]
    add rsp, 32
    pop rsi
    rex64 jmp qword ptr [rax + 16]
    .seh_endproc

Microphone_Stop:
    .seh_proc Microphone_Stop
    push rdi
    .seh_pushreg rdi
    sub rsp, 32
    .seh_stackalloc 32
    .seh_endprologue
    mov rcx, qword ptr [rip + gMic]
    test rcx, rcx
    je .LMicrophone_Stop_2
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 152]  # IMediaObject_FreeStreamingResources
    mov rcx, qword ptr [rip + gMic]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # IMediaObject_Release
    and qword ptr [rip + gMic], 0
.LMicrophone_Stop_2:
    mov rcx, qword ptr [rip + gMic+8]
    test rcx, rcx
    je .LMicrophone_Stop_4
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # IMediaBuffer_Release
    and qword ptr [rip + gMic+8], 0
.LMicrophone_Stop_4:
    xorps xmm0, xmm0
    movups xmmword ptr [rip + gMic+16], xmm0
    lea rdi, [rip + gMic+32]
    mov ecx, 16384
    xor eax, eax
    rep stosd es:[rdi], eax
    add rsp, 32
    pop rdi
    ret
    .seh_endproc

Microphone_Mix:
    .seh_proc Microphone_Mix
    push r15
    .seh_pushreg r15
    push r14
    .seh_pushreg r14
    push r13
    .seh_pushreg r13
    push r12
    .seh_pushreg r12
    push rsi
    .seh_pushreg rsi
    push rdi
    .seh_pushreg rdi
    push rbp
    .seh_pushreg rbp
    push rbx
    .seh_pushreg rbx
    sub rsp, 72
    .seh_stackalloc 72
    .seh_endprologue
    mov rax, qword ptr [rip + __security_cookie]
    xor rax, rsp
    mov qword ptr [rsp + 64], rax
    mov rax, qword ptr [rip + gMic+16]
    cmp rax, qword ptr [rip + gMic+24]
    jge .LMicrophone_Mix_8
    mov esi, r9d
    mov ebx, r8d
    mov rdi, rdx
    mov r14, rcx
    mov rax, qword ptr [rcx]
    lea rdx, [rsp + 56]
    call qword ptr [rax + 280]  # IMFSample_GetSampleTime
    test eax, eax
    js .LMicrophone_Mix_8
    mov rax, qword ptr [r14]
    lea r8, [rsp + 48]
    mov rcx, r14
    xor edx, edx
    call qword ptr [rax + 320]  # IMFSample_GetBufferByIndex
    test eax, eax
    js .LMicrophone_Mix_8
    mov rcx, qword ptr [rsp + 48]
    mov rax, qword ptr [rcx]
    xor r14d, r14d
    lea rdx, [rsp + 40]
    lea r9, [rsp + 36]
    xor r8d, r8d
    call qword ptr [rax + 24]  # IMFMediaBuffer_Lock
    test eax, eax
    js .LMicrophone_Mix_7
    mov r15, qword ptr [rsp + 40]
    mov eax, dword ptr [rsp + 36]
    mov r12d, esi
    lea r13, [r12 + r12]
    xor edx, edx
    div r13
    mov rsi, rax
    mov ebx, ebx
    imul rdx, rbx, 16000
    add rdi, qword ptr [rsp + 56]
    mov r8d, 10000000
    mov rcx, rdi
    xor r9d, r9d
    call MFllMulDiv
    mov rcx, rax
    mov ebp, -32768
    mov r11d, 32767
.LMicrophone_Mix_5:
    cmp r14d, esi
    jae .LMicrophone_Mix_6
    mov rax, rcx
    cqo
    idiv rbx
    cmp rax, qword ptr [rip + gMic+16]
    jl .LMicrophone_Mix_14
    mov r9, rax
    mov r10, qword ptr [rip + gMic+24]
    cmp rax, r10
    jge .LMicrophone_Mix_14
    mov r8, rdx
    mov rax, r9
    cqo
    mov edi, 32768
    idiv rdi
    lea rax, [rip + gMic]
    movsx rdi, word ptr [rax + 2*rdx + 32]
    inc r9
    dec r10
    cmp r9, r10
    cmovl r10, r9
    mov rax, r10
    cqo
    mov r9d, 32768
    idiv r9
    lea rax, [rip + gMic]
    movsx rax, word ptr [rax + 2*rdx + 32]
    sub rax, rdi
    imul r8, rax
    mov rax, r8
    cqo
    idiv rbx
    add eax, edi
    xor edx, edx
.LMicrophone_Mix_12:
    cmp r12, rdx
    je .LMicrophone_Mix_14
    movsx r8d, word ptr [r15 + 2*rdx]
    add r8d, eax
    cmp r8d, -32767
    cmovl r8d, ebp
    cmp r8d, r11d
    cmovge r8d, r11d
    mov word ptr [r15 + 2*rdx], r8w
    inc rdx
    jmp .LMicrophone_Mix_12
.LMicrophone_Mix_14:
    inc r14d
    add rcx, 16000
    add r15, r13
    jmp .LMicrophone_Mix_5
.LMicrophone_Mix_6:
    mov rcx, qword ptr [rsp + 48]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 32]  # IMFMediaBuffer_Unlock
.LMicrophone_Mix_7:
    mov rcx, qword ptr [rsp + 48]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # IMFMediaBuffer_Release
.LMicrophone_Mix_8:
    mov rcx, qword ptr [rsp + 64]
    xor rcx, rsp
    call __security_check_cookie
    nop
    add rsp, 72
    pop rbx
    pop rbp
    pop rdi
    pop rsi
    pop r12
    pop r13
    pop r14
    pop r15
    ret
    .seh_endproc

EncodeSilenceUntil:
    .seh_proc EncodeSilenceUntil
    push rsi
    .seh_pushreg rsi
    push rdi
    .seh_pushreg rdi
    push rbx
    .seh_pushreg rbx
    mov eax, 4144
    call __chkstk
    sub rsp, rax
    .seh_stackalloc 4144
    .seh_endprologue
    mov rax, qword ptr [rip + __security_cookie]
    xor rax, rsp
    mov qword ptr [rsp + 4136], rax
    mov rdx, qword ptr [rip + gNextAudioFrame]
    cmp rcx, rdx
    jle .LEncodeSilenceUntil_7
    mov rsi, rcx
    cmp dword ptr [rip + gHasPlayback], 0
    je .LEncodeSilenceUntil_2
    mov rax, qword ptr [rip + gAudio+16]
    cmp word ptr [rax + 14], 8
    sete al
    shl al, 7
    jmp .LEncodeSilenceUntil_4
.LEncodeSilenceUntil_2:
    xor eax, eax
.LEncodeSilenceUntil_4:
    lea rbx, [rsp + 32]
    mov ecx, 4096
    mov rdi, rbx
    rep stosb es:[rdi], al
.LEncodeSilenceUntil_5:
    mov r8, rsi
    sub r8, rdx
    jle .LEncodeSilenceUntil_7
    mov eax, 4096
    xor edx, edx
    div dword ptr [rip + gEncoder+656]
    cmp r8, rax
    cmovge r8, rax
    mov rcx, rbx
    mov edx, r8d
    call EncodeAudioFrames
    mov rdx, qword ptr [rip + gNextAudioFrame]
    jmp .LEncodeSilenceUntil_5
.LEncodeSilenceUntil_7:
    mov rcx, qword ptr [rsp + 4136]
    xor rcx, rsp
    call __security_check_cookie
    nop
    add rsp, 4144
    pop rbx
    pop rdi
    pop rsi
    ret
    .seh_endproc

EncodeAudioFrames:
    .seh_proc EncodeAudioFrames
    push rsi
    .seh_pushreg rsi
    push rdi
    .seh_pushreg rdi
    push rbx
    .seh_pushreg rbx
    sub rsp, 32
    .seh_stackalloc 32
    .seh_endprologue
    mov esi, edx
    mov rdi, rcx
    mov rbx, qword ptr [rip + gEncoder+24]
    mov r8d, dword ptr [rip + gEncoder+660]
    mov rdx, qword ptr [rip + gTickFreq]
    mov rcx, qword ptr [rip + gNextAudioFrame]
    xor r9d, r9d
    call MFllMulDiv
    add rbx, rax
    mov r9, qword ptr [rip + gTickFreq]
    mov rcx, rdi
    mov edx, esi
    mov r8, rbx
    call Encoder_NewSamples
    mov eax, esi
    add qword ptr [rip + gNextAudioFrame], rax
    add rsp, 32
    pop rbx
    pop rdi
    pop rsi
    ret
    .seh_endproc

Microphone_Store:
    .seh_proc Microphone_Store
    push rsi
    .seh_pushreg rsi
    .seh_endprologue
    mov r9d, edx
    mov rax, qword ptr [rip + gMic+24]
    test rax, rax
    sete dl
    cmp r8, qword ptr [rip + gMic+16]
    setl r10b
    or r10b, dl
    mov rdx, r8
    sub rdx, rax
    cmp rdx, 32768
    setge dl
    or dl, r10b
    cmp dl, 1
    jne .LMicrophone_Store_2
    mov qword ptr [rip + gMic+24], r8
    mov qword ptr [rip + gMic+16], r8
    mov rax, r8
.LMicrophone_Store_2:
    lea rdx, [rax - 2]
    lea r10, [rax + 2]
    cmp r8, r10
    mov r10, rax
    cmovg r10, r8
    cmp r8, rdx
    cmovl r10, r8
    lea r8, [rip + gMic]
    mov r11d, 32768
.LMicrophone_Store_3:
    mov rdx, rax
    sub rdx, r10
    jge .LMicrophone_Store_5
    lea rdx, [rax + 1]
    mov qword ptr [rip + gMic+24], rdx
    cqo
    idiv r11
    and word ptr [r8 + 2*rdx + 32], 0
    mov rax, qword ptr [rip + gMic+24]
    jmp .LMicrophone_Store_3
.LMicrophone_Store_5:
    mov r9d, r9d
    cmp rdx, r9
    cmovge rdx, r9
    mov r10d, edx
    mov r11d, 32768
.LMicrophone_Store_6:
    cmp r10, r9
    jae .LMicrophone_Store_7
    movzx esi, word ptr [rcx + 2*r10]
    mov rax, qword ptr [rip + gMic+24]
    lea rdx, [rax + 1]
    mov qword ptr [rip + gMic+24], rdx
    cqo
    idiv r11
    mov word ptr [r8 + 2*rdx + 32], si
    inc r10
    jmp .LMicrophone_Store_6
.LMicrophone_Store_7:
    mov rax, qword ptr [rip + gMic+16]
    mov rcx, -32768
    add rcx, qword ptr [rip + gMic+24]
    cmp rax, rcx
    cmovg rcx, rax
    mov qword ptr [rip + gMic+16], rcx
    pop rsi
    ret
    .seh_endproc

Microphone_Start:
    .seh_proc Microphone_Start
    push rsi
    .seh_pushreg rsi
    push rdi
    .seh_pushreg rdi
    sub rsp, 264
    .seh_stackalloc 264
    .seh_endprologue
    mov rax, qword ptr [rip + __security_cookie]
    xor rax, rsp
    mov qword ptr [rsp + 256], rax
    and qword ptr [rsp + 152], 0
    and qword ptr [rsp + 144], 0
    lea rax, [rip + gMic]
    mov qword ptr [rsp + 32], rax
    lea rcx, [rip + CLSID_CWMAudioAEC]
    lea r9, [rip + IID_IMediaObject]
    xor edi, edi
    xor edx, edx
    mov r8d, 1
    call qword ptr [rip + __imp_CoCreateInstance]
    test eax, eax
    js .LMicrophone_Start_1
    mov rcx, qword ptr [rip + gMic]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + IID_IPropertyStore]
    lea rdi, [rsp + 152]
    mov r8, rdi
    call qword ptr [rax]  # IMediaObject_QueryInterface
    mov esi, eax
    mov rdi, qword ptr [rdi]
    jmp .LMicrophone_Start_3
.LMicrophone_Start_1:
    mov esi, eax
.LMicrophone_Start_3:
    and qword ptr [rsp + 128], 0
    movups xmm0, xmmword ptr [rip + .L__const.Microphone_Start.mode]
    movaps xmmword ptr [rsp + 112], xmm0
    movups xmm0, xmmword ptr [rip + .L__const.Microphone_Start.enabled]
    movaps xmmword ptr [rsp + 80], xmm0
    and qword ptr [rsp + 96], 0
    test esi, esi
    js .LMicrophone_Start_7
    mov rax, qword ptr [rdi]
    lea rdx, [rip + MFPKEY_WMAAECMA_SYSTEM_MODE]
    lea r8, [rsp + 112]
    mov rcx, rdi
    call qword ptr [rax + 48]  # IPropertyStore_SetValue
    mov rdi, qword ptr [rsp + 152]
    test eax, eax
    js .LMicrophone_Start_5
    mov rax, qword ptr [rdi]
    lea rdx, [rip + MFPKEY_WMAAECMA_DMO_SOURCE_MODE]
    lea r8, [rsp + 80]
    mov rcx, rdi
    call qword ptr [rax + 48]  # IPropertyStore_SetValue
    mov esi, eax
    mov rdi, qword ptr [rsp + 152]
    jmp .LMicrophone_Start_7
.LMicrophone_Start_5:
    mov esi, eax
.LMicrophone_Start_7:
    test rdi, rdi
    je .LMicrophone_Start_9
    mov rax, qword ptr [rdi]
    mov rcx, rdi
    call qword ptr [rax + 16]  # IPropertyStore_Release
.LMicrophone_Start_9:
    lea rax, [rsp + 48]
    and word ptr [rax + 16], 0
    movups xmm0, xmmword ptr [rip + MFMediaType_Audio]
    movaps xmmword ptr [rsp + 160], xmm0
    movups xmm0, xmmword ptr [rip + MFAudioFormat_PCM]
    movaps xmmword ptr [rsp + 176], xmm0
    mov qword ptr [rsp + 192], 1
    and dword ptr [rsp + 200], 0
    movups xmm0, xmmword ptr [rip + FORMAT_WaveFormatEx]
    movups xmmword ptr [rsp + 204], xmm0
    and dword ptr [rsp + 220], 0
    movups xmm0, xmmword ptr [rip + .L__const.Microphone_Start.format]
    and qword ptr [rsp + 224], 0
    movaps xmmword ptr [rax], xmm0
    mov qword ptr [rsp + 232], 18
    mov qword ptr [rsp + 240], rax
    test esi, esi
    js .LMicrophone_Start_19
    mov rcx, qword ptr [rip + gMic]
    mov rax, qword ptr [rcx]
    lea r8, [rsp + 160]
    xor edx, edx
    xor r9d, r9d
    call qword ptr [rax + 72]  # IMediaObject_SetOutputType
    test eax, eax
    js .LMicrophone_Start_11
    lea rdi, [rsp + 144]
    mov ecx, 32000
    mov rdx, rdi
    call MFCreateMemoryBuffer
    mov rdx, qword ptr [rdi]
    test eax, eax
    js .LMicrophone_Start_13
    lea r9, [rip + gMic+8]
    xor ecx, ecx
    xor r8d, r8d
    call MFCreateLegacyMediaBufferOnMFMediaBuffer
    mov esi, eax
    mov rdx, qword ptr [rsp + 144]
    jmp .LMicrophone_Start_15
.LMicrophone_Start_11:
    mov esi, eax
    jmp .LMicrophone_Start_19
.LMicrophone_Start_13:
    mov esi, eax
.LMicrophone_Start_15:
    test rdx, rdx
    je .LMicrophone_Start_17
    mov rax, qword ptr [rdx]
    mov rcx, rdx
    call qword ptr [rax + 16]  # IMFMediaBuffer_Release
.LMicrophone_Start_17:
    test esi, esi
    js .LMicrophone_Start_19
    mov rcx, qword ptr [rip + gMic]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 144]  # IMediaObject_AllocateStreamingResources
    mov esi, eax
    test eax, eax
    jns .LMicrophone_Start_20
.LMicrophone_Start_19:
    call Microphone_Stop
.LMicrophone_Start_20:
    mov rcx, qword ptr [rsp + 256]
    xor rcx, rsp
    call __security_check_cookie
    mov eax, esi
    add rsp, 264
    pop rdi
    pop rsi
    ret
    .seh_endproc

AudioCapture__Thread:
    .seh_proc AudioCapture__Thread
    push r15
    .seh_pushreg r15
    push r14
    .seh_pushreg r14
    push r13
    .seh_pushreg r13
    push r12
    .seh_pushreg r12
    push rsi
    .seh_pushreg rsi
    push rdi
    .seh_pushreg rdi
    push rbp
    .seh_pushreg rbp
    push rbx
    .seh_pushreg rbx
    sub rsp, 120
    .seh_stackalloc 120
    .seh_endprologue
    mov rsi, rcx
    mov rax, qword ptr [rip + __security_cookie]
    xor rax, rsp
    mov qword ptr [rsp + 112], rax
    lea rdx, [rsp + 108]
    and dword ptr [rdx], 0
    lea rcx, [rip + textProAudio]
    call qword ptr [rip + __imp_AvSetMmThreadCharacteristicsW]
    mov qword ptr [rsp + 56], rax
    mov rbx, qword ptr [rsi + 8]
    mov rax, qword ptr [rsi + 16]
    movzx ebp, word ptr [rax + 12]
    mov edi, dword ptr [rsi + 80]
    mov rax, qword ptr [rsi + 56]
    mov qword ptr [rsp + 64], rax
    lea eax, [rdi - 1]
    mov dword ptr [rsp + 52], eax
    lea r12, [rsp + 88]
    lea r13, [rsp + 92]
    xor r14d, r14d
.LAudioCapture__Thread_1:
    mov rcx, qword ptr [rsp + 64]
    mov edx, -1
    call qword ptr [rip + __imp_WaitForSingleObject]
    test eax, eax
    jne .LAudioCapture__Thread_12
    cmp byte ptr [rsi + 50], 0
    jne .LAudioCapture__Thread_12
    and qword ptr [rsp + 96], 0
    and dword ptr [rsp + 92], 0
.LAudioCapture__Thread_4:
    and dword ptr [rsp + 88], 0
    and qword ptr [rsp + 80], 0
    and qword ptr [rsp + 72], 0
    mov rax, qword ptr [rbx]
    lea rcx, [rsp + 72]
    mov qword ptr [rsp + 40], rcx
    lea rcx, [rsp + 80]
    mov qword ptr [rsp + 32], rcx
    mov rcx, rbx
    lea rdx, [rsp + 96]
    mov r8, r12
    mov r9, r13
    call qword ptr [rax + 24]  # IAudioCaptureClient_GetBuffer
    test eax, eax
    js .LAudioCapture__Thread_1
    mov edx, dword ptr [rsp + 88]
    test edx, edx
    je .LAudioCapture__Thread_1
    mov eax, dword ptr [rsi + 84]
    mov ecx, edi
    sub ecx, r14d
    add ecx, eax
    mov r15d, edx
    imul r15d, ebp
    add r15d, 20
    cmp r15d, ecx
    ja .LAudioCapture__Thread_11
    mov rax, qword ptr [rsi + 72]
    mov ecx, r14d
    and ecx, dword ptr [rsp + 52]
    add rcx, rax
    add rcx, 20
    mov dword ptr [rcx - 20], edx
    mov rax, qword ptr [rsp + 80]
    mov qword ptr [rcx - 16], rax
    mov rax, qword ptr [rsp + 72]
    mov qword ptr [rcx - 8], rax
    test byte ptr [rsp + 92], 2
    jne .LAudioCapture__Thread_8
    mov rdx, qword ptr [rsp + 96]
    mov r8d, dword ptr [rsp + 88]
    imul r8d, ebp
    call memcpy
    jmp .LAudioCapture__Thread_10
.LAudioCapture__Thread_8:
    mov r8d, dword ptr [rsp + 88]
    imul r8d, ebp
    xor edx, edx
    call memset
.LAudioCapture__Thread_10:
    add r14d, r15d
    mov dword ptr [rsi + 88], r14d
    mov edx, dword ptr [rsp + 88]
.LAudioCapture__Thread_11:
    mov rax, qword ptr [rbx]
    mov rcx, rbx
    call qword ptr [rax + 32]  # IAudioCaptureClient_ReleaseBuffer
    and qword ptr [rsp + 96], 0
    jmp .LAudioCapture__Thread_4
.LAudioCapture__Thread_12:
    mov rcx, qword ptr [rsp + 56]
    call qword ptr [rip + __imp_AvRevertMmThreadCharacteristics]
    mov rcx, qword ptr [rsp + 112]
    xor rcx, rsp
    call __security_check_cookie
    xor eax, eax
    add rsp, 120
    pop rbx
    pop rbp
    pop rdi
    pop rsi
    pop r12
    pop r13
    pop r14
    pop r15
    ret
    .seh_endproc
