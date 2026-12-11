; Media Foundation sink writer. Video and audio share a clock in 100 ns units.
.data?
align 8
writer dq ?
outputStream dq ?
mediaType dq ?
mfBuffer dq ?
mfSample dq ?
lockedBytes dq ?
videoTrack dd ?
audioTrack dd ?
fileOwned db ?
sinkStarted db ?
align 8
frameW dq ?
frameH dq ?
frameRate dq ?
frameBytes dq ?
videoDuration dq ?

.code
releaseSlot PROC
    mov rax,[rcx]
    test rax,rax
    jz emptySlot
    xor edx,edx
    mov [rcx],rdx
    mov rcx,rax
    mov rax,[rcx]
    jmp qword ptr [rax+16]
emptySlot:
    ret
releaseSlot ENDP

setAttribute MACRO slot,key,value
    args ,OFFSET key,value
    call putAttribute&slot
    failed mediaReturn
ENDM

FOR index,<21,22,24>
putAttribute&index PROC
    mov rcx,mediaType
    mov rax,[rcx]
    jmp qword ptr [rax+8*index]
putAttribute&index ENDP
ENDM

addOutputStream PROC
    ; R8 points to the destination stream index.
    mov rdx,mediaType
    mov rcx,writer
    mov rax,[rcx]
    jmp qword ptr [rax+3*8]
addOutputStream ENDP

setInputType PROC
    ; EDX is the stream index returned by AddStream.
    xor r9d,r9d
    mov r8,mediaType
    mov rcx,writer
    mov rax,[rcx]
    jmp qword ptr [rax+4*8]
setInputType ENDP

routine videoType,32,rbx
    ; ECX is nonzero for H.264 output, zero for RGB32 input.
    mov ebx,ecx
    win MFCreateMediaType,OFFSET mediaType
    failed mediaReturn
    setAttribute 24,MF_MT_MAJOR_TYPE,OFFSET MFMediaType_Video
    test ebx,ebx
    jz rgbType
    setAttribute 24,MF_MT_SUBTYPE,OFFSET MFVideoFormat_H264
    mov rax,frameBytes
    imul rax,frameRate
    shr rax,5
    mov edx,800000
    cmp rax,rdx
    cmovb rax,rdx
    mov edx,50000000
    cmp rax,rdx
    cmova rax,rdx
    setAttribute 21,MF_MT_AVG_BITRATE,rax
    jmp videoGeometry
rgbType:
    setAttribute 24,MF_MT_SUBTYPE,OFFSET MFVideoFormat_RGB32
    mov eax,dword ptr frameW
    shl eax,2
    neg eax                         ; bottom-up DIB
    setAttribute 21,MF_MT_DEFAULT_STRIDE,rax
videoGeometry:
    setAttribute 21,MF_MT_INTERLACE_MODE,2
    mov rax,frameW
    shl rax,32
    or rax,frameH
    setAttribute 22,MF_MT_FRAME_SIZE,rax
    mov rax,frameRate
    shl rax,32
    or rax,1
    setAttribute 22,MF_MT_FRAME_RATE,rax
    setAttribute 22,MF_MT_PIXEL_ASPECT_RATIO,100000001h
    test ebx,ebx
    jz addVideoInput
    lea r8,videoTrack
    call addOutputStream
    jmp mediaReturn
addVideoInput:
    mov edx,videoTrack
    call setInputType
mediaReturn:
    mov ebx,eax
    release mediaType
    mov eax,ebx
finish videoType

routine audioType,32,rbx
    mov ebx,ecx
    win MFCreateMediaType,OFFSET mediaType
    failed mediaReturn
    setAttribute 24,MF_MT_MAJOR_TYPE,OFFSET MFMediaType_Audio
    setAttribute 21,MF_MT_AUDIO_NUM_CHANNELS,2
    setAttribute 21,MF_MT_AUDIO_SAMPLES_PER_SECOND,48000
    setAttribute 21,MF_MT_AUDIO_BITS_PER_SAMPLE,16
    test ebx,ebx
    jz pcmInput
    setAttribute 24,MF_MT_SUBTYPE,OFFSET MFAudioFormat_AAC
    setAttribute 21,MF_MT_AUDIO_AVG_BYTES_PER_SECOND,16000
    lea r8,audioTrack
    call addOutputStream
    jmp mediaReturn
pcmInput:
    setAttribute 24,MF_MT_SUBTYPE,OFFSET MFAudioFormat_PCM
    setAttribute 21,MF_MT_AUDIO_AVG_BYTES_PER_SECOND,192000
    setAttribute 21,MF_MT_AUDIO_BLOCK_ALIGNMENT,4
    mov edx,audioTrack
    call setInputType
mediaReturn:
    mov ebx,eax
    release mediaType
    mov eax,ebx
finish audioType

routine openWriter,40
    win MFCreateFile,3,1,0,OFFSET outputPath,OFFSET outputStream
    failed writerReturn
    mov fileOwned,1
    win MFCreateSinkWriterFromURL,OFFSET outputPath,outputStream,0,OFFSET writer
    failed writerReturn
    win videoType,1
    failed writerReturn
    win videoType,0
    failed writerReturn
    cmp sourceMask,0
    je startSink
    win audioType,1
    failed writerReturn
    win audioType,0
    failed writerReturn
startSink:
    method 5,writer
    failed writerReturn
    mov sinkStarted,1
writerReturn:
finish openWriter

routine writeSample,112,rbx,rsi,rdi
    ; RCX data, EDX bytes, R8 timestamp, R9 duration, fifth argument stream index.
    mov rsi,rcx
    mov ebx,edx
    mov [rsp+96],r8
    mov [rsp+104],r9
    win MFCreateMemoryBuffer,rbx,OFFSET mfBuffer
    failed sampleReturn
    method 3,mfBuffer,OFFSET lockedBytes,0,0
    failed sampleReturn
    mov rdi,lockedBytes
    mov ecx,ebx
    rep movsb
    method 4,mfBuffer
    failed sampleReturn
    method 6,mfBuffer,rbx
    failed sampleReturn
    win MFCreateSample,OFFSET mfSample
    failed sampleReturn
    method 42,mfSample,mfBuffer
    failed sampleReturn
    method 36,mfSample,qword ptr [rsp+96]
    failed sampleReturn
    method 38,mfSample,qword ptr [rsp+104]
    failed sampleReturn
    ; Entry RSP is 136 bytes above current RSP. Stack argument 5 is at entry + 40.
    method 6,writer,qword ptr [rsp+176],mfSample
sampleReturn:
    mov ebx,eax
    release mfSample
    release mfBuffer
    mov eax,ebx
finish writeSample
