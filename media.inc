# Media Foundation samples, H.264/AAC encoding and Direct3D conversion.

.text
Encoder_Init:
    .seh_proc Encoder_Init
    sub rsp, 40
    .seh_stackalloc 40
    .seh_endprologue
    mov ecx, 131184
    mov edx, 1
    call MFStartup
    lea rax, [rip + Encoder__VideoSampleCallbackVtbl]
    mov qword ptr [rip + gEncoder+32], rax
    lea rax, [rip + Encoder__AudioSampleCallbackVtbl]
    mov qword ptr [rip + gEncoder+40], rax
    add rsp, 40
    ret
    .seh_endproc

Encoder_Stop:
    .seh_proc Encoder_Stop
    push r14
    .seh_pushreg r14
    push rsi
    .seh_pushreg rsi
    push rdi
    .seh_pushreg rdi
    push rbx
    .seh_pushreg rbx
    sub rsp, 40
    .seh_stackalloc 40
    .seh_endprologue
    cmp dword ptr [rip + gEncoder+76], 0
    js .LEncoder_Stop_2
    mov rcx, qword ptr [rip + gEncoder+504]
    mov rax, qword ptr [rcx]
    mov edx, 1
    xor r8d, r8d
    call qword ptr [rax + 184]  # IMFTransform_ProcessMessage
    call Encoder__OutputAudioSamples
    mov rcx, qword ptr [rip + gEncoder+504]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # IMFTransform_Release
.LEncoder_Stop_2:
    mov rcx, qword ptr [rip + gEncoder+64]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 88]  # IMFSinkWriter_Finalize
    mov esi, eax
    mov rcx, qword ptr [rip + gEncoder+64]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # IMFSinkWriter_Release
    cmp dword ptr [rip + gEncoder+76], 0
    lea rdi, [rip + gEncoder]
    js .LEncoder_Stop_6
    xor ebx, ebx
.LEncoder_Stop_4:
    cmp rbx, 16
    je .LEncoder_Stop_5
    mov rcx, qword ptr [rdi + 8*rbx + 512]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # IMFSample_Release
    inc rbx
    jmp .LEncoder_Stop_4
.LEncoder_Stop_5:
    mov rcx, qword ptr [rip + gEncoder+648]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # IMFSample_Release
.LEncoder_Stop_6:
    lea rbx, [rip + gEncoder+240]
    xor r14d, r14d
.LEncoder_Stop_7:
    cmp r14, 8
    je .LEncoder_Stop_8
    mov rcx, qword ptr [rbx - 16]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # ID3D11Texture2D_Release
    mov rcx, qword ptr [rbx - 8]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # ID3D11UnorderedAccessView_Release
    mov rcx, qword ptr [rbx]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # ID3D11UnorderedAccessView_Release
    mov rcx, qword ptr [rdi + 8*r14 + 416]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # IMFSample_Release
    inc r14
    add rbx, 24
    jmp .LEncoder_Stop_7
.LEncoder_Stop_8:
    mov rcx, qword ptr [rip + gEncoder+176]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # ID3D11ShaderResourceView_Release
    mov rcx, qword ptr [rip + gEncoder+208]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # ID3D11Buffer_Release
    mov rcx, qword ptr [rip + gEncoder+184]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # ID3D11ComputeShader_Release
    mov rcx, qword ptr [rip + gEncoder+88]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # ID3D11Texture2D_Release
    cmp qword ptr [rip + gEncoder+104], 0
    je .LEncoder_Stop_10
    mov rcx, qword ptr [rip + gEncoder+136]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # ID3D11Buffer_Release
    mov rcx, qword ptr [rip + gEncoder+104]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # ID3D11ShaderResourceView_Release
    mov rcx, qword ptr [rip + gEncoder+112]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # ID3D11UnorderedAccessView_Release
    mov rcx, qword ptr [rip + gEncoder+120]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # ID3D11ShaderResourceView_Release
    mov rcx, qword ptr [rip + gEncoder+128]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # ID3D11UnorderedAccessView_Release
    mov rcx, qword ptr [rip + gEncoder+96]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # ID3D11Texture2D_Release
    mov rcx, qword ptr [rip + gEncoder+144]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # ID3D11ComputeShader_Release
    mov rcx, qword ptr [rip + gEncoder+152]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # ID3D11ComputeShader_Release
.LEncoder_Stop_10:
    mov rcx, qword ptr [rip + gEncoder+80]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # ID3D11RenderTargetView_Release
    mov rcx, qword ptr [rip + gEncoder+56]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # ID3D11Multithread_Release
    mov rcx, qword ptr [rip + gEncoder+48]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # ID3D11DeviceContext_Release
    mov eax, esi
    add rsp, 40
    pop rbx
    pop rdi
    pop rsi
    pop r14
    ret
    .seh_endproc

Encoder__OutputAudioSamples:
    .seh_proc Encoder__OutputAudioSamples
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
    movaps xmmword ptr [rsp + 96], xmm6
    .seh_savexmm xmm6, 96
    .seh_endprologue
    mov rax, qword ptr [rip + __security_cookie]
    xor rax, rsp
    mov qword ptr [rsp + 88], rax
    lea rsi, [rip + gEncoder+640]
    lea rdi, [rsp + 48]
    xorps xmm6, xmm6
    lea rbp, [rsp + 84]
    lea rbx, [rip + IID_IMFTrackedSample]
    lea r14, [rsp + 40]
    lea r15, [rip + gEncoder+40]
.LEncoder__OutputAudioSamples_1:
    mov rax, qword ptr [rip + gEncoder+640]
    test rax, rax
    jne .LEncoder__OutputAudioSamples_3
    and qword ptr [rsp + 48], 0
    mov r8d, 8
    mov rcx, rsi
    mov rdx, rdi
    mov r9d, -1
    call WaitOnAddress
    jmp .LEncoder__OutputAudioSamples_1
.LEncoder__OutputAudioSamples_3:
    bsf r13, rax
    lea rax, [rip + gEncoder]
    mov r12, qword ptr [rax + 8*r13 + 512]
    movaps xmmword ptr [rsp + 48], xmm6
    movaps xmmword ptr [rsp + 64], xmm6
    mov qword ptr [rsp + 56], r12
    mov rcx, qword ptr [rip + gEncoder+504]
    mov rax, qword ptr [rcx]
    mov qword ptr [rsp + 32], rbp
    xor edx, edx
    mov r8d, 1
    mov r9, rdi
    call qword ptr [rax + 200]  # IMFTransform_ProcessOutput
    test eax, eax
    js .LEncoder__OutputAudioSamples_5
    mov r9d, dword ptr [rip + gEncoder+668]
    mov r8d, dword ptr [rip + gEncoder+664]
    mov rdx, qword ptr [rip + gEncoder+672]
    mov rcx, r12
    call Microphone_Mix
    mov rax, -2
    mov ecx, r13d
    rol rax, cl
    lock  and qword ptr [rip + gEncoder+640], rax
    mov rax, qword ptr [r12]
    mov rcx, r12
    mov rdx, rbx
    mov r8, r14
    call qword ptr [rax]  # IMFSample_QueryInterface
    mov rcx, qword ptr [rsp + 40]
    mov rax, qword ptr [rcx]
    mov rdx, r15
    mov r8, rcx
    call qword ptr [rax + 24]  # IMFTrackedSample_SetAllocator
    mov rcx, qword ptr [rip + gEncoder+64]
    mov rax, qword ptr [rcx]
    mov edx, dword ptr [rip + gEncoder+76]
    mov r8, r12
    call qword ptr [rax + 48]  # IMFSinkWriter_WriteSample
    mov rax, qword ptr [r12]
    mov rcx, r12
    call qword ptr [rax + 16]  # IMFSample_Release
    mov rcx, qword ptr [rsp + 40]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # IMFTrackedSample_Release
    jmp .LEncoder__OutputAudioSamples_1
.LEncoder__OutputAudioSamples_5:
    mov rcx, qword ptr [rsp + 88]
    xor rcx, rsp
    call __security_check_cookie
    movaps xmm6, xmmword ptr [rsp + 96]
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

Encoder_NewSamples:
    .seh_proc Encoder_NewSamples
    push r14
    .seh_pushreg r14
    push rsi
    .seh_pushreg rsi
    push rdi
    .seh_pushreg rdi
    push rbp
    .seh_pushreg rbp
    push rbx
    .seh_pushreg rbx
    sub rsp, 64
    .seh_stackalloc 64
    .seh_endprologue
    mov rsi, r9
    mov rdi, r8
    mov ebp, edx
    mov rbx, rcx
    mov rax, qword ptr [rip + __security_cookie]
    xor rax, rsp
    mov qword ptr [rsp + 56], rax
    mov rcx, qword ptr [rip + gEncoder+24]
    mov edx, 10000000
    mov r8, r9
    xor r9d, r9d
    call MFllMulDiv
    mov qword ptr [rip + gEncoder+672], rax
    lea rax, [rip + EncoderAudioBufferVtbl]
    lea rdx, [rsp + 32]
    mov qword ptr [rdx], rax
    mov qword ptr [rdx + 8], rbx
    mov eax, dword ptr [rip + gEncoder+656]
    imul eax, ebp
    mov dword ptr [rdx + 16], eax
    and dword ptr [rdx + 20], 0
    mov rbx, qword ptr [rip + gEncoder+648]
    mov rax, qword ptr [rbx]
    mov rcx, rbx
    call qword ptr [rax + 336]  # IMFSample_AddBuffer
    mov rax, qword ptr [rbx]
    mov r14, qword ptr [rax + 304]
    mov r8d, dword ptr [rip + gEncoder+660]
    mov ecx, ebp
    mov edx, 10000000
    xor r9d, r9d
    call MFllMulDiv
    mov rcx, rbx
    mov rdx, rax
    call r14  # IMFSample_SetSampleDuration
    mov rax, qword ptr [rbx]
    mov r14, qword ptr [rax + 288]
    sub rdi, qword ptr [rip + gEncoder+24]
    mov edx, 10000000
    mov rcx, rdi
    mov r8, rsi
    xor r9d, r9d
    call MFllMulDiv
    mov rcx, rbx
    mov rdx, rax
    call r14  # IMFSample_SetSampleTime
    mov rcx, qword ptr [rip + gEncoder+504]
    mov rax, qword ptr [rcx]
    xor edx, edx
    mov r8, rbx
    xor r9d, r9d
    call qword ptr [rax + 192]  # IMFTransform_ProcessInput
    call Encoder__OutputAudioSamples
    mov rax, qword ptr [rbx]
    mov rcx, rbx
    call qword ptr [rax + 352]  # IMFSample_RemoveAllBuffers
    mov rcx, qword ptr [rsp + 56]
    xor rcx, rsp
    call __security_check_cookie
    nop
    add rsp, 64
    pop rbx
    pop rbp
    pop rdi
    pop rsi
    pop r14
    ret
    .seh_endproc

EncoderAudioBuffer__QueryInterface:
    test r8, r8
    je .LEncoderAudioBuffer__QueryInterface_1
    movdqu xmm0, xmmword ptr [rdx]
    movdqu xmm1, xmmword ptr [rip + IID_IMFMediaBuffer]
    pcmpeqb xmm1, xmm0
    pmovmskb eax, xmm1
    cmp eax, 65535
    je .LEncoderAudioBuffer__QueryInterface_4
    movdqu xmm0, xmmword ptr [rdx]
    movdqu xmm1, xmmword ptr [rip + IID_IUnknown]
    pcmpeqb xmm1, xmm0
    pmovmskb edx, xmm1
    mov eax, -2147467262
    cmp edx, 65535
    je .LEncoderAudioBuffer__QueryInterface_4
    ret
.LEncoderAudioBuffer__QueryInterface_4:
    mov qword ptr [r8], rcx
    xor eax, eax
    ret
.LEncoderAudioBuffer__QueryInterface_1:
    mov eax, -2147467261
    ret

EncoderAudioBuffer__AddRef:
    mov eax, dword ptr [rcx + 20]
    inc eax
    mov dword ptr [rcx + 20], eax
    ret

EncoderAudioBuffer__Release:
    mov eax, dword ptr [rcx + 20]
    dec eax
    mov dword ptr [rcx + 20], eax
    ret

EncoderAudioBuffer__Lock:
    mov rax, qword ptr [rcx + 8]
    mov qword ptr [rdx], rax
    test r8, r8
    je .LEncoderAudioBuffer__Lock_2
    mov eax, dword ptr [rcx + 16]
    mov dword ptr [r8], eax
.LEncoderAudioBuffer__Lock_2:
    test r9, r9
    je .LEncoderAudioBuffer__Lock_4
    mov eax, dword ptr [rcx + 16]
    mov dword ptr [r9], eax
.LEncoderAudioBuffer__Lock_4:
    xor eax, eax
    ret

EncoderAudioBuffer__Unlock:
    xor eax, eax
    ret

EncoderAudioBuffer__GetCurrentLength:
    mov eax, dword ptr [rcx + 16]
    mov dword ptr [rdx], eax
    xor eax, eax
    ret

EncoderAudioBuffer__SetCurrentLength:
    mov eax, -2147467263
    ret

EncoderAudioBuffer__GetMaxLength:
    mov eax, dword ptr [rcx + 16]
    mov dword ptr [rdx], eax
    xor eax, eax
    ret

Encoder_VideoType:
    .seh_proc Encoder_VideoType
    push r15
    .seh_pushreg r15
    push r14
    .seh_pushreg r14
    push rsi
    .seh_pushreg rsi
    push rdi
    .seh_pushreg rdi
    push rbp
    .seh_pushreg rbp
    push rbx
    .seh_pushreg rbx
    sub rsp, 56
    .seh_stackalloc 56
    .seh_endprologue
    mov rbx, r9
    mov esi, r8d
    mov edi, edx
    mov ebp, ecx
    mov rax, qword ptr [rip + __security_cookie]
    xor rax, rsp
    mov qword ptr [rsp + 48], rax
    lea rcx, [rsp + 40]
    call MFCreateMediaType
    test eax, eax
    js .LEncoder_VideoType_1
    mov r15, rbx
    shr r15, 32
    mov rcx, qword ptr [rsp + 40]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + MF_MT_MAJOR_TYPE]
    lea r8, [rip + MFMediaType_Video]
    call qword ptr [rax + 192]  # IMFMediaType_SetGUID
    mov rcx, qword ptr [rsp + 40]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + MF_MT_SUBTYPE]
    lea r8, [rip + MFVideoFormat_H264]
    call qword ptr [rax + 192]  # IMFMediaType_SetGUID
    mov rcx, qword ptr [rsp + 40]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + MF_MT_MPEG2_PROFILE]
    mov r8d, 100
    call qword ptr [rax + 168]  # IMFMediaType_SetUINT32
    mov rcx, qword ptr [rsp + 40]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + MF_MT_VIDEO_CHROMA_SITING]
    mov r8d, 5
    call qword ptr [rax + 168]  # IMFMediaType_SetUINT32
    mov rcx, qword ptr [rsp + 40]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + MF_MT_VIDEO_NOMINAL_RANGE]
    mov r8d, 2
    call qword ptr [rax + 168]  # IMFMediaType_SetUINT32
    mov rcx, qword ptr [rsp + 40]
    mov rax, qword ptr [rcx]
    xor r14d, r14d
    test ebp, ebp
    sete r14b
    lea r8d, [r14 + 2*r14]
    add r8d, 2
    lea rdx, [rip + MF_MT_VIDEO_PRIMARIES]
    call qword ptr [rax + 168]  # IMFMediaType_SetUINT32
    mov rcx, qword ptr [rsp + 40]
    mov rax, qword ptr [rcx]
    inc r14d
    lea rdx, [rip + MF_MT_YUV_MATRIX]
    mov r8d, r14d
    call qword ptr [rax + 168]  # IMFMediaType_SetUINT32
    mov rcx, qword ptr [rsp + 40]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + MF_MT_TRANSFER_FUNCTION]
    mov r8d, 7
    call qword ptr [rax + 168]  # IMFMediaType_SetUINT32
    mov rcx, qword ptr [rsp + 40]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + MF_MT_INTERLACE_MODE]
    mov r8d, 2
    call qword ptr [rax + 168]  # IMFMediaType_SetUINT32
    mov rcx, qword ptr [rsp + 40]
    mov rax, qword ptr [rcx]
    mov r14d, ebx
    rol rbx, 32
    lea rdx, [rip + MF_MT_FRAME_RATE]
    mov r8, rbx
    call qword ptr [rax + 176]  # IMFMediaType_SetUINT64
    mov rcx, qword ptr [rsp + 40]
    mov rax, qword ptr [rcx]
    mov edi, edi
    mov r8, rdi
    shl r8, 32
    mov esi, esi
    or r8, rsi
    lea rdx, [rip + MF_MT_FRAME_SIZE]
    call qword ptr [rax + 176]  # IMFMediaType_SetUINT64
    lea r8, [r15 + 2*r15]
    imul rsi, rdi
    mov rcx, rsi
    mov rdx, r14
    xor r9d, r9d
    call MFllMulDiv
    mov rcx, qword ptr [rsp + 40]
    mov r9, qword ptr [rcx]
    cmp rax, 1000001
    mov r8d, 1000000
    cmovge r8, rax
    mov eax, 240000000
    cmp r8, rax
    cmovge r8, rax
    lea rdx, [rip + MF_MT_AVG_BITRATE]
    call qword ptr [r9 + 168]  # IMFMediaType_SetUINT32
    mov rsi, qword ptr [rsp + 40]
    jmp .LEncoder_VideoType_3
.LEncoder_VideoType_1:
    xor esi, esi
.LEncoder_VideoType_3:
    mov rcx, qword ptr [rsp + 48]
    xor rcx, rsp
    call __security_check_cookie
    mov rax, rsi
    add rsp, 56
    pop rbx
    pop rbp
    pop rdi
    pop rsi
    pop r14
    pop r15
    ret
    .seh_endproc

Encoder_InputType:
    .seh_proc Encoder_InputType
    push rsi
    .seh_pushreg rsi
    push rdi
    .seh_pushreg rdi
    push rbx
    .seh_pushreg rbx
    sub rsp, 48
    .seh_stackalloc 48
    .seh_endprologue
    mov rbx, r8
    mov edi, edx
    mov esi, ecx
    mov rax, qword ptr [rip + __security_cookie]
    xor rax, rsp
    mov qword ptr [rsp + 40], rax
    lea rcx, [rsp + 32]
    call MFCreateMediaType
    test eax, eax
    js .LEncoder_InputType_1
    mov rcx, qword ptr [rsp + 32]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + MF_MT_MAJOR_TYPE]
    lea r8, [rip + MFMediaType_Video]
    call qword ptr [rax + 192]  # IMFMediaType_SetGUID
    mov rcx, qword ptr [rsp + 32]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + MF_MT_SUBTYPE]
    lea r8, [rip + MFVideoFormat_NV12]
    call qword ptr [rax + 192]  # IMFMediaType_SetGUID
    mov rcx, qword ptr [rsp + 32]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + MF_MT_INTERLACE_MODE]
    mov r8d, 2
    call qword ptr [rax + 168]  # IMFMediaType_SetUINT32
    mov rcx, qword ptr [rsp + 32]
    mov rax, qword ptr [rcx]
    rol rbx, 32
    lea rdx, [rip + MF_MT_FRAME_RATE]
    mov r8, rbx
    call qword ptr [rax + 176]  # IMFMediaType_SetUINT64
    mov rcx, qword ptr [rsp + 32]
    mov rax, qword ptr [rcx]
    shl rsi, 32
    mov r8d, edi
    or r8, rsi
    lea rdx, [rip + MF_MT_FRAME_SIZE]
    call qword ptr [rax + 176]  # IMFMediaType_SetUINT64
    mov rsi, qword ptr [rsp + 32]
    jmp .LEncoder_InputType_3
.LEncoder_InputType_1:
    xor esi, esi
.LEncoder_InputType_3:
    mov rcx, qword ptr [rsp + 40]
    xor rcx, rsp
    call __security_check_cookie
    mov rax, rsi
    add rsp, 48
    pop rbx
    pop rdi
    pop rsi
    ret
    .seh_endproc

    .section .rdata,"dr"
    .p2align 4, 0x0
__xmm@0000000000000000fffffffefffffffe:
    .long 4294967294
    .long 4294967294
    .zero 4
    .zero 4
    .p2align 4, 0x0
__xmm@000000010000005a0000000100000001:
    .long 1
    .long 1
    .long 90
    .long 1
    .p2align 4, 0x0
__xmm@00000000000000280000000000000000:
    .long 0
    .long 0
    .long 40
    .long 0
    .p2align 4, 0x0
__xmm@ffffffff000000000000000400000057:
    .long 87
    .long 4
    .long 0
    .long 4294967295
    .p2align 4, 0x0
__xmm@00000000000000880000000000000000:
    .long 0
    .long 0
    .long 136
    .long 0
    .p2align 4, 0x0
__xmm@00000001000000670000000100000001:
    .long 1
    .long 1
    .long 103
    .long 1
    .text
Encoder_Start:
    .seh_proc Encoder_Start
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
    sub rsp, 520
    .seh_stackalloc 520
    movaps xmmword ptr [rsp + 496], xmm8
    .seh_savexmm xmm8, 496
    movaps xmmword ptr [rsp + 480], xmm7
    .seh_savexmm xmm7, 480
    movaps xmmword ptr [rsp + 464], xmm6
    .seh_savexmm xmm6, 464
    .seh_endprologue
    mov rsi, rdx
    mov rdi, rcx
    mov rax, qword ptr [rip + __security_cookie]
    xor rax, rsp
    mov qword ptr [rsp + 456], rax
    mov rax, qword ptr [rcx]
    lea rbx, [rsp + 128]
    mov rdx, rbx
    call qword ptr [rax + 320]  # ID3D11Device_GetImmediateContext
    mov rcx, qword ptr [rbx]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + IID_ID3D11Multithread]
    lea rbx, [rsp + 120]
    mov r8, rbx
    call qword ptr [rax]  # ID3D11DeviceContext_QueryInterface
    mov rcx, qword ptr [rbx]
    mov rax, qword ptr [rcx]
    mov edx, 1
    call qword ptr [rax + 40]  # ID3D11Multithread_SetMultithreadProtected
    mov rax, qword ptr [rsi + 24]
    mov ebx, dword ptr [rax + 1032]
    mov ecx, dword ptr [rax + 1036]
    cmp rbx, 1280
    setae r13b
    movq xmm6, qword ptr [rsi]
    and qword ptr [rsp + 112], 0
    and qword ptr [rsp + 104], 0
    or qword ptr [rip + gEncoder+72], -1
    mov rax, qword ptr [rsi + 24]
    mov dword ptr [rsp + 68], ecx
    cmp ecx, 577
    setae r12b
    mov ebp, dword ptr [rax + 1048]
    lea rcx, [rsp + 304]
    mov edx, 4
    call MFCreateAttributes
    test ebp, ebp
    je .LEncoder_Start_2
    mov rcx, qword ptr [rsp + 304]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + MF_READWRITE_ENABLE_HARDWARE_TRANSFORMS]
    mov r8d, 1
    call qword ptr [rax + 168]  # IMFAttributes_SetUINT32
    lea r14, [rsp + 144]
    lea r15, [rsp + 384]
    mov rcx, r14
    mov rdx, r15
    call MFCreateDXGIDeviceManager
    mov rcx, qword ptr [r15]
    mov rax, qword ptr [rcx]
    mov r8d, dword ptr [r14]
    mov rdx, rdi
    call qword ptr [rax + 56]  # IMFDXGIDeviceManager_ResetDevice
    mov rcx, qword ptr [rsp + 304]
    mov rax, qword ptr [rcx]
    mov r8, qword ptr [r15]
    lea rdx, [rip + MF_SINK_WRITER_D3D_MANAGER]
    call qword ptr [rax + 216]  # IMFAttributes_SetUnknown
    mov rcx, qword ptr [r15]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # IMFDXGIDeviceManager_Release
.LEncoder_Start_2:
    mov rcx, qword ptr [rsp + 304]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + MF_SINK_WRITER_DISABLE_THROTTLING]
    mov r8d, 1
    call qword ptr [rax + 168]  # IMFAttributes_SetUINT32
    mov rcx, qword ptr [rsp + 304]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + MF_TRANSCODE_CONTAINERTYPE]
    lea r8, [rip + MFTranscodeContainerType_MPEG4]
    call qword ptr [rax + 192]  # IMFAttributes_SetGUID
    lea rax, [rsp + 384]
    mov qword ptr [rsp + 32], rax
    lea r9, [rip + gRecordingPath]
    mov ecx, 2
    mov edx, 1
    xor r8d, r8d
    call MFCreateFile
    test eax, eax
    js .LEncoder_Start_5
    mov r8, qword ptr [rsp + 304]
    mov rdx, qword ptr [rsp + 384]
    lea rcx, [rip + gRecordingPath]
    lea r9, [rsp + 112]
    call MFCreateSinkWriterFromURL
    mov r14d, eax
    mov rcx, qword ptr [rsp + 384]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # IMFByteStream_Release
    test r14d, r14d
    js .LEncoder_Start_4
    or r13b, r12b
    mov rcx, qword ptr [rsp + 304]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # IMFAttributes_Release
    mov r9, qword ptr [rsi + 8]
    movzx ecx, r13b
    mov edx, ebx
    mov ebp, dword ptr [rsp + 68]
    mov r8d, ebp
    call Encoder_VideoType
    test rax, rax
    je .LEncoder_Start_15
    mov r14, rax
    mov rax, qword ptr [rax]
    lea rdx, [rip + MF_MT_AVG_BITRATE]
    lea r8, [rsp + 100]
    mov rcx, r14
    call qword ptr [rax + 56]  # IMFMediaType_GetUINT32
    test eax, eax
    js .LEncoder_Start_12
    mov rcx, qword ptr [rsp + 112]
    mov rax, qword ptr [rcx]
    lea r8, [rip + gEncoder+72]
    mov rdx, r14
    call qword ptr [rax + 24]  # IMFSinkWriter_AddStream
    mov r15d, eax
    mov rax, qword ptr [r14]
    mov rcx, r14
    call qword ptr [rax + 16]  # IMFMediaType_Release
    test r15d, r15d
    js .LEncoder_Start_13
    mov r8, qword ptr [rsi + 8]
    mov ecx, ebx
    mov edx, ebp
    call Encoder_InputType
    test rax, rax
    je .LEncoder_Start_15
    mov r14, rax
    mov rcx, qword ptr [rsp + 112]
    mov rax, qword ptr [rcx]
    mov edx, dword ptr [rip + gEncoder+72]
    mov r8, r14
    xor r9d, r9d
    call qword ptr [rax + 32]  # IMFSinkWriter_SetInputMediaType
    mov r15d, eax
    mov rax, qword ptr [r14]
    mov rcx, r14
    call qword ptr [rax + 16]  # IMFMediaType_Release
    test r15d, r15d
    js .LEncoder_Start_11
    mov rcx, qword ptr [rsp + 112]
    mov rax, qword ptr [rcx]
    mov edx, dword ptr [rip + gEncoder+72]
    lea r8, [rsp + 88]
    mov qword ptr [rsp + 32], r8
    lea r8, [rip + GUID_NULL]
    lea r9, [rip + IID_ICodecAPI]
    call qword ptr [rax + 96]  # IMFSinkWriter_GetServiceForStream
    test eax, eax
    js .LEncoder_Start_24
    movups xmm0, xmmword ptr [rip + .L__const.Encoder_Start.mode]
    lea r8, [rsp + 304]
    and qword ptr [r8 + 16], 0
    movaps xmmword ptr [r8], xmm0
    and qword ptr [rsp + 400], 0
    movups xmm0, xmmword ptr [rip + .L__const.Encoder_Start.quality]
    movaps xmmword ptr [rsp + 384], xmm0
    mov rcx, qword ptr [rsp + 88]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + CODECAPI_AVEncCommonRateControlMode]
    call qword ptr [rax + 72]  # ICodecAPI_SetValue
    test eax, eax
    js .LEncoder_Start_22
    mov rcx, qword ptr [rsp + 88]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + CODECAPI_AVEncCommonQuality]
    lea r8, [rsp + 384]
    call qword ptr [rax + 72]  # ICodecAPI_SetValue
    test eax, eax
    jns .LEncoder_Start_23
.LEncoder_Start_22:
    lea r8, [rsp + 304]
    mov dword ptr [r8 + 8], 2
    mov rcx, qword ptr [rsp + 88]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + CODECAPI_AVEncCommonRateControlMode]
    call qword ptr [rax + 72]  # ICodecAPI_SetValue
    xorps xmm0, xmm0
    lea r8, [rsp + 144]
    movaps xmmword ptr [r8], xmm0
    and qword ptr [r8 + 16], 0
    mov word ptr [r8], 19
    mov eax, dword ptr [rsp + 100]
    mov dword ptr [r8 + 8], eax
    mov rcx, qword ptr [rsp + 88]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + CODECAPI_AVEncCommonMeanBitRate]
    call qword ptr [rax + 72]  # ICodecAPI_SetValue
.LEncoder_Start_23:
    xorps xmm0, xmm0
    lea r8, [rsp + 144]
    movaps xmmword ptr [r8], xmm0
    and qword ptr [r8 + 16], 0
    mov word ptr [r8], 19
    mov eax, dword ptr [rsi + 8]
    lea eax, [4*rax - 1]
    xor edx, edx
    div dword ptr [rsi + 12]
    inc eax
    mov dword ptr [r8 + 8], eax
    mov rcx, qword ptr [rsp + 88]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + CODECAPI_AVEncMPVGOPSize]
    call qword ptr [rax + 72]  # ICodecAPI_SetValue
    lea r8, [rsp + 272]
    and qword ptr [r8 + 16], 0
    movups xmm0, xmmword ptr [rip + .L__const.Encoder_Start.LowLatency]
    movaps xmmword ptr [r8], xmm0
    mov rcx, qword ptr [rsp + 88]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + CODECAPI_AVLowLatencyMode]
    call qword ptr [rax + 72]  # ICodecAPI_SetValue
    lea r8, [rsp + 224]
    and qword ptr [r8 + 16], 0
    movdqu xmm0, xmmword ptr [rip + .L__const.Encoder_Start.Bframes]
    movdqa xmmword ptr [r8], xmm0
    mov rcx, qword ptr [rsp + 88]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + CODECAPI_AVEncMPVDefaultBPictureCount]
    call qword ptr [rax + 72]  # ICodecAPI_SetValue
    mov rcx, qword ptr [rsp + 88]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # ICodecAPI_Release
.LEncoder_Start_24:
    cmp qword ptr [rsi + 16], 0
    je .LEncoder_Start_29
    lea r15, [rsp + 104]
    mov qword ptr [rsp + 32], r15
    lea rcx, [rip + CLSID_CResamplerMediaObject]
    lea r9, [rip + IID_IMFTransform]
    xor edx, edx
    mov r8d, 1
    call qword ptr [rip + __imp_CoCreateInstance]
    lea r14, [rsp + 304]
    mov rcx, r14
    call MFCreateMediaType
    mov rdx, qword ptr [rsi + 16]
    movzx r8d, word ptr [rdx + 16]
    add r8d, 18
    mov rcx, qword ptr [r14]
    call MFInitMediaTypeFromWaveFormatEx
    mov rcx, qword ptr [r15]
    mov rax, qword ptr [rcx]
    mov r8, qword ptr [r14]
    xor edx, edx
    xor r9d, r9d
    call qword ptr [rax + 120]  # IMFTransform_SetInputType
    mov rcx, qword ptr [r14]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # IMFMediaType_Release
    and word ptr [r14 + 16], 0
    movups xmm0, xmmword ptr [rip + .L__const.Encoder_Start.Format]
    movaps xmmword ptr [r14], xmm0
    mov word ptr [r14 + 12], 4
    mov dword ptr [r14 + 8], 192000
    lea r14, [rsp + 384]
    mov rcx, r14
    call MFCreateMediaType
    mov rcx, qword ptr [r14]
    lea rdx, [rsp + 304]
    mov r8d, 18
    call MFInitMediaTypeFromWaveFormatEx
    mov rcx, qword ptr [r15]
    mov rax, qword ptr [rcx]
    mov r8, qword ptr [r14]
    xor edx, edx
    xor r9d, r9d
    call qword ptr [rax + 128]  # IMFTransform_SetOutputType
    mov rcx, qword ptr [r14]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # IMFMediaType_Release
    mov rcx, qword ptr [r15]
    mov rax, qword ptr [rcx]
    mov edx, 268435456
    xor r8d, r8d
    call qword ptr [rax + 184]  # IMFTransform_ProcessMessage
    movups xmm0, xmmword ptr [rip + .Lconstinit]
    lea r15, [rsp + 352]
    movaps xmmword ptr [r15], xmm0
    movdqu xmm0, xmmword ptr [rip + .Lconstinit+16]
    movdqa xmmword ptr [r15 + 16], xmm0
    lea r14, [rsp + 304]
    mov rcx, r14
    call MFCreateMediaType
    mov rcx, qword ptr [r14]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + MF_MT_MAJOR_TYPE]
    lea r8, [rip + MFMediaType_Audio]
    call qword ptr [rax + 192]  # IMFMediaType_SetGUID
    mov rcx, qword ptr [r14]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + MF_MT_SUBTYPE]
    mov r8, r15
    call qword ptr [rax + 192]  # IMFMediaType_SetGUID
    mov rcx, qword ptr [r14]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + MF_MT_AUDIO_BITS_PER_SAMPLE]
    mov r8d, 16
    call qword ptr [rax + 168]  # IMFMediaType_SetUINT32
    mov rcx, qword ptr [r14]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + MF_MT_AUDIO_SAMPLES_PER_SECOND]
    mov r8d, 48000
    call qword ptr [rax + 168]  # IMFMediaType_SetUINT32
    mov rcx, qword ptr [r14]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + MF_MT_AUDIO_NUM_CHANNELS]
    mov r8d, 2
    call qword ptr [rax + 168]  # IMFMediaType_SetUINT32
    mov rcx, qword ptr [r14]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + MF_MT_AUDIO_AVG_BYTES_PER_SECOND]
    mov r8d, 12000
    call qword ptr [rax + 168]  # IMFMediaType_SetUINT32
    mov rcx, qword ptr [rsp + 112]
    mov rax, qword ptr [rcx]
    mov rdx, qword ptr [r14]
    lea r8, [rip + gEncoder+76]
    call qword ptr [rax + 24]  # IMFSinkWriter_AddStream
    mov r15d, eax
    mov rcx, qword ptr [r14]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # IMFMediaType_Release
    test r15d, r15d
    js .LEncoder_Start_26
    lea r14, [rsp + 304]
    mov rcx, r14
    call MFCreateMediaType
    mov rcx, qword ptr [r14]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + MF_MT_MAJOR_TYPE]
    lea r8, [rip + MFMediaType_Audio]
    call qword ptr [rax + 192]  # IMFMediaType_SetGUID
    mov rcx, qword ptr [r14]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + MF_MT_SUBTYPE]
    lea r8, [rip + MFAudioFormat_PCM]
    call qword ptr [rax + 192]  # IMFMediaType_SetGUID
    mov rcx, qword ptr [r14]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + MF_MT_AUDIO_BITS_PER_SAMPLE]
    mov r8d, 16
    call qword ptr [rax + 168]  # IMFMediaType_SetUINT32
    mov rcx, qword ptr [r14]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + MF_MT_AUDIO_SAMPLES_PER_SECOND]
    mov r8d, 48000
    call qword ptr [rax + 168]  # IMFMediaType_SetUINT32
    mov rcx, qword ptr [r14]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + MF_MT_AUDIO_NUM_CHANNELS]
    mov r8d, 2
    call qword ptr [rax + 168]  # IMFMediaType_SetUINT32
    mov rcx, qword ptr [rsp + 112]
    mov rax, qword ptr [rcx]
    mov r8, qword ptr [r14]
    mov edx, dword ptr [rip + gEncoder+76]
    xor r9d, r9d
    call qword ptr [rax + 32]  # IMFSinkWriter_SetInputMediaType
    mov r15d, eax
    mov rcx, qword ptr [r14]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # IMFMediaType_Release
    test r15d, r15d
    js .LEncoder_Start_28
.LEncoder_Start_29:
    mov rcx, qword ptr [rsp + 112]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 40]  # IMFSinkWriter_BeginWriting
    test eax, eax
    js .LEncoder_Start_30
    pcmpeqd xmm0, xmm0
    psubd xmm6, xmm0
    pand xmm6, xmmword ptr [rip + __xmm@0000000000000000fffffffefffffffe]
    pshufd xmm0, xmm6, 85
    movd r15d, xmm0
    lea rdx, [rsp + 304]
    movq qword ptr [rdx], xmm6
    movaps xmm7, xmmword ptr [rip + __xmm@000000010000005a0000000100000001]
    movups xmmword ptr [rdx + 8], xmm7
    movaps xmm0, xmmword ptr [rip + __xmm@00000000000000280000000000000000]
    movups xmmword ptr [rdx + 24], xmm0
    and dword ptr [rdx + 40], 0
    mov rax, qword ptr [rdi]
    lea r9, [rip + gEncoder+88]
    mov rcx, rdi
    xor r8d, r8d
    call qword ptr [rax + 40]  # ID3D11Device_CreateTexture2D
    movd r14d, xmm6
    mov eax, r14d
    xor eax, ebx
    mov ecx, r15d
    xor ecx, ebp
    or ecx, eax
    mov qword ptr [rsp + 80], rsi
    jne .LEncoder_Start_33
    and qword ptr [rip + gEncoder+104], 0
    mov rdx, qword ptr [rip + gEncoder+88]
    mov qword ptr [rip + gEncoder+96], rdx
    jmp .LEncoder_Start_43
.LEncoder_Start_4:
    lea rcx, [rip + gRecordingPath]
    call qword ptr [rip + __imp_DeleteFileW]
.LEncoder_Start_5:
    mov rcx, qword ptr [rsp + 304]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # IMFAttributes_Release
    lea rdx, [rip + textCannotCreateOutputMp4File]
.LEncoder_Start_14:
    lea r8, [rip + textUniversalRecorder]
    xor ecx, ecx
    mov r9d, 16
    call qword ptr [rip + __imp_MessageBoxW]
.LEncoder_Start_15:
    mov rcx, qword ptr [rsp + 104]
    test rcx, rcx
    je .LEncoder_Start_17
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # IMFTransform_Release
.LEncoder_Start_17:
    mov rcx, qword ptr [rsp + 112]
    xor esi, esi
    test rcx, rcx
    je .LEncoder_Start_50
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # IMFSinkWriter_Release
    lea rcx, [rip + gRecordingPath]
    call qword ptr [rip + __imp_DeleteFileW]
.LEncoder_Start_50:
    mov rcx, qword ptr [rsp + 120]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # ID3D11Multithread_Release
    mov rcx, qword ptr [rsp + 128]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # ID3D11DeviceContext_Release
    mov rcx, qword ptr [rsp + 456]
    xor rcx, rsp
    call __security_check_cookie
    mov eax, esi
    movaps xmm6, xmmword ptr [rsp + 464]
    movaps xmm7, xmmword ptr [rsp + 480]
    movaps xmm8, xmmword ptr [rsp + 496]
    add rsp, 520
    pop rbx
    pop rbp
    pop rdi
    pop rsi
    pop r12
    pop r13
    pop r14
    pop r15
    ret
.LEncoder_Start_12:
    mov rax, qword ptr [r14]
    mov rcx, r14
    call qword ptr [rax + 16]  # IMFMediaType_Release
.LEncoder_Start_13:
    lea rdx, [rip + textCannotConfigureVideoEncoder]
    jmp .LEncoder_Start_14
.LEncoder_Start_11:
    lea rdx, [rip + textCannotConfigureVideoEncoderInput]
    jmp .LEncoder_Start_14
.LEncoder_Start_26:
    lea rdx, [rip + textCannotConfigureAudioEncoderOutput]
    jmp .LEncoder_Start_14
.LEncoder_Start_30:
    lea rdx, [rip + textCannotStartWritingToMp4File]
    jmp .LEncoder_Start_14
.LEncoder_Start_33:
    mov eax, ebp
    mov dword ptr [rsp + 432], ebx
    mov dword ptr [rsp + 436], ebp
    and qword ptr [rsp + 440], 0
    mov ecx, r15d
    imul rcx, rbx
    mov edx, r14d
    imul rdx, rax
    cmp rcx, rdx
    jae .LEncoder_Start_38
    mov ecx, r15d
    mov edx, ebx
    mov r8d, r14d
    call qword ptr [rip + __imp_MulDiv]
    test eax, eax
    jle .LEncoder_Start_35
    mov ecx, r15d
    mov edx, ebx
    mov r8d, r14d
    call qword ptr [rip + __imp_MulDiv]
    jmp .LEncoder_Start_37
.LEncoder_Start_28:
    lea rdx, [rip + textCannotConfigureAudioEncoderInput]
    jmp .LEncoder_Start_14
.LEncoder_Start_38:
    mov ecx, r14d
    mov edx, ebp
    mov r8d, r15d
    call qword ptr [rip + __imp_MulDiv]
    test eax, eax
    jle .LEncoder_Start_39
    mov ecx, r14d
    mov edx, ebp
    mov r8d, r15d
    call qword ptr [rip + __imp_MulDiv]
    jmp .LEncoder_Start_41
.LEncoder_Start_35:
    mov eax, 1
.LEncoder_Start_37:
    mov dword ptr [rsp + 436], eax
    jmp .LEncoder_Start_42
.LEncoder_Start_39:
    mov eax, 1
.LEncoder_Start_41:
    mov dword ptr [rsp + 432], eax
.LEncoder_Start_42:
    movups xmm0, xmmword ptr [rip + .L__const.TexResize_Create.desc]
    lea rdx, [rsp + 272]
    and qword ptr [rdx + 16], 0
    movaps xmmword ptr [rdx], xmm0
    lea rax, [rsp + 432]
    lea r8, [rsp + 256]
    mov qword ptr [r8], rax
    and qword ptr [r8 + 8], 0
    mov rax, qword ptr [rdi]
    lea r9, [rip + gEncoder+136]
    mov rcx, rdi
    call qword ptr [rax + 24]  # ID3D11Device_CreateBuffer
    lea r12, [rsp + 248]
    and qword ptr [rsp + 56], 0
    mov qword ptr [rsp + 48], r12
    and dword ptr [rsp + 40], 0
    and qword ptr [rsp + 32], 0
    lea rcx, [rip + ResizePassHShaderBytes]
    mov edx, offset ResizePassHLength
    mov r8d, 1
    xor r9d, r9d
    call D3DDecompressShaders
    mov rax, qword ptr [rdi]
    mov rbp, qword ptr [rax + 144]
    mov rcx, qword ptr [r12]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 32]  # ID3D10Blob_GetBufferSize
    mov r14, rax
    mov rcx, qword ptr [r12]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 24]  # ID3D10Blob_GetBufferPointer
    lea rcx, [rip + gEncoder+144]
    mov qword ptr [rsp + 32], rcx
    mov rcx, rdi
    mov rdx, rax
    mov r8, r14
    xor r9d, r9d
    call rbp  # ID3D11Device_CreateComputeShader
    mov rcx, qword ptr [r12]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # ID3D10Blob_Release
    and qword ptr [rsp + 56], 0
    mov qword ptr [rsp + 48], r12
    and dword ptr [rsp + 40], 0
    and qword ptr [rsp + 32], 0
    lea rcx, [rip + ResizePassVShaderBytes]
    mov edx, offset ResizePassVLength
    mov r8d, 1
    xor r9d, r9d
    call D3DDecompressShaders
    mov rax, qword ptr [rdi]
    mov rbp, qword ptr [rax + 144]
    mov rcx, qword ptr [r12]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 32]  # ID3D10Blob_GetBufferSize
    mov r14, rax
    mov rcx, qword ptr [r12]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 24]  # ID3D10Blob_GetBufferPointer
    lea rcx, [rip + gEncoder+152]
    mov qword ptr [rsp + 32], rcx
    mov rcx, rdi
    mov rdx, rax
    mov r8, r14
    xor r9d, r9d
    call rbp  # ID3D11Device_CreateComputeShader
    mov rcx, qword ptr [r12]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # ID3D10Blob_Release
    movaps xmm0, xmmword ptr [rip + __xmm@ffffffff000000000000000400000057]
    lea r14, [rsp + 224]
    movaps xmmword ptr [r14], xmm0
    and qword ptr [r14 + 16], 0
    mov rax, qword ptr [rdi]
    mov rdx, qword ptr [rip + gEncoder+88]
    lea r9, [rip + gEncoder+104]
    mov rcx, rdi
    mov r8, r14
    call qword ptr [rax + 56]  # ID3D11Device_CreateShaderResourceView
    lea rdx, [rsp + 384]
    mov dword ptr [rdx], ebx
    mov ebp, dword ptr [rsp + 68]
    mov dword ptr [rdx + 4], ebp
    movups xmmword ptr [rdx + 8], xmm7
    movaps xmm8, xmmword ptr [rip + __xmm@00000000000000880000000000000000]
    movups xmmword ptr [rdx + 24], xmm8
    and dword ptr [rdx + 40], 0
    mov rax, qword ptr [rdi]
    lea r9, [rip + gEncoder+96]
    mov rcx, rdi
    xor r8d, r8d
    call qword ptr [rax + 40]  # ID3D11Device_CreateTexture2D
    lea r12, [rsp + 192]
    and dword ptr [r12 + 16], 0
    movups xmm0, xmmword ptr [rip + .L__const.TexResize_Create.ViewOutDesc]
    movaps xmmword ptr [r12], xmm0
    mov rax, qword ptr [rdi]
    mov rdx, qword ptr [rip + gEncoder+96]
    lea r9, [rip + gEncoder+112]
    mov rcx, rdi
    mov r8, r12
    call qword ptr [rax + 64]  # ID3D11Device_CreateUnorderedAccessView
    lea rdx, [rsp + 144]
    mov dword ptr [rdx], ebx
    mov dword ptr [rdx + 4], r15d
    movups xmmword ptr [rdx + 8], xmm7
    movups xmmword ptr [rdx + 24], xmm8
    and dword ptr [rdx + 40], 0
    mov rax, qword ptr [rdi]
    lea r15, [rsp + 136]
    mov rcx, rdi
    xor r8d, r8d
    mov r9, r15
    call qword ptr [rax + 40]  # ID3D11Device_CreateTexture2D
    mov rax, qword ptr [rdi]
    mov rdx, qword ptr [r15]
    lea r9, [rip + gEncoder+120]
    mov rcx, rdi
    mov r8, r14
    call qword ptr [rax + 56]  # ID3D11Device_CreateShaderResourceView
    mov rax, qword ptr [rdi]
    mov rdx, qword ptr [r15]
    lea r9, [rip + gEncoder+128]
    mov rcx, rdi
    mov r8, r12
    call qword ptr [rax + 64]  # ID3D11Device_CreateUnorderedAccessView
    mov rcx, qword ptr [r15]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # ID3D11Texture2D_Release
    mov rdx, qword ptr [rip + gEncoder+88]
.LEncoder_Start_43:
    movq qword ptr [rip + gEncoder+160], xmm6
    mov dword ptr [rip + gEncoder+168], ebx
    mov dword ptr [rip + gEncoder+172], ebp
    movups xmm0, xmmword ptr [rip + .L__const.Encoder_Start.InputViewDesc]
    lea rsi, [rsp + 304]
    movaps xmmword ptr [rsi], xmm0
    and dword ptr [rsi + 16], 0
    mov rax, qword ptr [rdi]
    lea r9, [rip + gEncoder+80]
    mov rcx, rdi
    mov r8, rsi
    call qword ptr [rax + 72]  # ID3D11Device_CreateRenderTargetView
    xorps xmm0, xmm0
    lea r14, [rsp + 384]
    movaps xmmword ptr [r14], xmm0
    mov rcx, qword ptr [rsp + 128]
    mov rax, qword ptr [rcx]
    mov rdx, qword ptr [rip + gEncoder+80]
    lea r8, [rsp + 384]
    call qword ptr [rax + 400]  # ID3D11DeviceContext_ClearRenderTargetView
    mov rdx, qword ptr [rip + gEncoder+96]
    movups xmm0, xmmword ptr [rip + .L__const.YuvConvert_Create.InputViewDesc]
    movaps xmmword ptr [rsi], xmm0
    and qword ptr [rsi + 16], 0
    mov rax, qword ptr [rdi]
    lea r9, [rip + gEncoder+176]
    lea r8, [rsp + 304]
    mov rcx, rdi
    call qword ptr [rax + 56]  # ID3D11Device_CreateShaderResourceView
    lea rax, [rip + YuvConvert_Create.BT709]
    lea rcx, [rip + YuvConvert_Create.BT601]
    test r13b, r13b
    cmovne rcx, rax
    and qword ptr [r14 + 16], 0
    movdqu xmm0, xmmword ptr [rip + .L__const.YuvConvert_Create.ConstantBufferDesc]
    movdqa xmmword ptr [r14], xmm0
    lea r13, [rsp + 144]
    mov qword ptr [r13], rcx
    and qword ptr [r13 + 8], 0
    mov rax, qword ptr [rdi]
    lea r9, [rip + gEncoder+208]
    mov rcx, rdi
    mov rdx, r14
    mov r8, r13
    call qword ptr [rax + 24]  # ID3D11Device_CreateBuffer
    and qword ptr [rsp + 56], 0
    and dword ptr [rsp + 40], 0
    and qword ptr [rsp + 32], 0
    lea r15, [rsp + 272]
    mov qword ptr [rsp + 48], r15
    lea rcx, [rip + ConvertSinglePassShaderBytes]
    xor r12d, r12d
    mov edx, offset ConvertSinglePassLength
    mov r8d, 1
    xor r9d, r9d
    call D3DDecompressShaders
    mov rax, qword ptr [rdi]
    mov esi, ebp
    mov rbp, qword ptr [rax + 144]
    mov rcx, qword ptr [r15]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 32]  # ID3D10Blob_GetBufferSize
    mov r14, rax
    mov rcx, qword ptr [r15]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 24]  # ID3D10Blob_GetBufferPointer
    lea rcx, [rip + gEncoder+184]
    mov qword ptr [rsp + 32], rcx
    mov rcx, rdi
    mov rdx, rax
    mov r8, r14
    xor r9d, r9d
    call rbp  # ID3D11Device_CreateComputeShader
    mov rcx, qword ptr [r15]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # ID3D10Blob_Release
    mov qword ptr [rsp + 72], rbx
    mov dword ptr [rip + gEncoder+216], ebx
    mov dword ptr [rip + gEncoder+220], esi
    mov ebp, 416
    lea r15, [rip + gEncoder]
    movdqa xmm6, xmmword ptr [rip + __xmm@00000001000000670000000100000001]
    movaps xmm7, xmmword ptr [rip + __xmm@00000000000000880000000000000000]
.LEncoder_Start_44:
    cmp r12, 192
    je .LEncoder_Start_45
    mov rax, qword ptr [rsp + 72]
    mov dword ptr [rsp + 304], eax
    mov eax, dword ptr [rsp + 68]
    mov dword ptr [rsp + 308], eax
    movdqu xmmword ptr [rsp + 312], xmm6
    movups xmmword ptr [rsp + 328], xmm7
    and dword ptr [rsp + 344], 0
    movabs rax, 17179869245
    mov qword ptr [rsp + 384], rax
    lea rax, [rsp + 384]
    and dword ptr [rax + 16], 0
    lea r9, [r12 + r15]
    add r9, 224
    and qword ptr [rax + 8], 0
    movabs rax, 17179869233
    mov qword ptr [rsp + 144], rax
    and dword ptr [r13 + 16], 0
    and qword ptr [r13 + 8], 0
    mov rax, qword ptr [rdi]
    mov rcx, rdi
    lea rsi, [rsp + 304]
    mov rdx, rsi
    xor r8d, r8d
    call qword ptr [rax + 40]  # ID3D11Device_CreateTexture2D
    mov rax, qword ptr [rdi]
    lea r9, [r12 + r15]
    add r9, 240
    mov rdx, qword ptr [r9 - 16]
    mov rcx, rdi
    lea rbx, [rsp + 384]
    mov r8, rbx
    call qword ptr [rax + 64]  # ID3D11Device_CreateUnorderedAccessView
    mov rax, qword ptr [rdi]
    lea r14, [r12 + r15]
    add r14, 232
    mov rdx, qword ptr [r14 - 8]
    mov rcx, rdi
    mov r8, r13
    mov r9, r14
    call qword ptr [rax + 64]  # ID3D11Device_CreateUnorderedAccessView
    mov r14, qword ptr [r14 - 8]
    xor ecx, ecx
    mov rdx, rsi
    call MFCreateVideoSampleFromSurface
    mov qword ptr [rsp + 32], rbx
    lea rcx, [rip + IID_ID3D11Texture2D]
    mov rdx, r14
    xor r8d, r8d
    xor r9d, r9d
    call MFCreateDXGISurfaceBuffer
    mov rcx, qword ptr [rsp + 384]
    mov rax, qword ptr [rcx]
    mov rdx, r13
    call qword ptr [rax + 56]  # IMFMediaBuffer_GetMaxLength
    mov rcx, qword ptr [rsp + 384]
    mov rax, qword ptr [rcx]
    mov edx, dword ptr [rsp + 144]
    call qword ptr [rax + 48]  # IMFMediaBuffer_SetCurrentLength
    mov rcx, qword ptr [rsp + 304]
    mov rax, qword ptr [rcx]
    mov rdx, qword ptr [rsp + 384]
    call qword ptr [rax + 336]  # IMFSample_AddBuffer
    mov rcx, qword ptr [rsp + 384]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # IMFMediaBuffer_Release
    mov rax, qword ptr [rsp + 304]
    mov qword ptr [rbp + r15], rax
    add r12, 24
    add rbp, 8
    jmp .LEncoder_Start_44
.LEncoder_Start_45:
    mov rsi, qword ptr [rsp + 80]
    mov rax, qword ptr [rsi]
    mov qword ptr [rip + gEncoder], rax
    mov rax, qword ptr [rsp + 72]
    mov dword ptr [rip + gEncoder+8], eax
    mov eax, dword ptr [rsp + 68]
    mov dword ptr [rip + gEncoder+12], eax
    mov eax, dword ptr [rsi + 8]
    mov dword ptr [rip + gEncoder+16], eax
    mov eax, dword ptr [rsi + 12]
    mov dword ptr [rip + gEncoder+20], eax
    and dword ptr [rip + gEncoder+488], 0
    movabs rax, -9223372036854775808
    mov qword ptr [rip + gEncoder+496], rax
    mov qword ptr [rip + gEncoder+480], 255
    cmp dword ptr [rip + gEncoder+76], 0
    js .LEncoder_Start_49
    lea rcx, [rip + gEncoder+648]
    call MFCreateSample
    xor r13d, r13d
    lea rdi, [rsp + 144]
    lea rbx, [rip + IID_IMFSample]
    lea r14, [rsp + 304]
    lea r12, [rsp + 384]
.LEncoder_Start_47:
    cmp r13, 16
    je .LEncoder_Start_48
    mov rcx, rdi
    call MFCreateTrackedSample
    mov rcx, qword ptr [rsp + 144]
    mov rax, qword ptr [rcx]
    mov rdx, rbx
    mov r8, r14
    call qword ptr [rax]  # IMFTrackedSample_QueryInterface
    mov ecx, 192000
    mov rdx, r12
    call MFCreateMemoryBuffer
    mov rcx, qword ptr [rsp + 304]
    mov rax, qword ptr [rcx]
    mov rdx, qword ptr [rsp + 384]
    call qword ptr [rax + 336]  # IMFSample_AddBuffer
    mov rcx, qword ptr [rsp + 384]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # IMFMediaBuffer_Release
    mov rcx, qword ptr [rsp + 144]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # IMFTrackedSample_Release
    mov rax, qword ptr [rsp + 304]
    mov qword ptr [r15 + 8*r13 + 512], rax
    inc r13
    jmp .LEncoder_Start_47
.LEncoder_Start_48:
    mov rax, qword ptr [rsi + 16]
    movzx eax, word ptr [rax + 12]
    mov dword ptr [rip + gEncoder+656], eax
    mov rax, qword ptr [rsi + 16]
    mov eax, dword ptr [rax + 4]
    mov dword ptr [rip + gEncoder+660], eax
    movabs rax, 8589982592
    mov qword ptr [rip + gEncoder+664], rax
    mov rax, qword ptr [rsp + 104]
    mov qword ptr [rip + gEncoder+504], rax
    mov qword ptr [rip + gEncoder+640], 65535
.LEncoder_Start_49:
    mov rcx, qword ptr [rsp + 128]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 8]  # ID3D11DeviceContext_AddRef
    mov rcx, qword ptr [rsp + 120]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 8]  # ID3D11Multithread_AddRef
    mov rax, qword ptr [rsp + 128]
    mov qword ptr [rip + gEncoder+48], rax
    mov rax, qword ptr [rsp + 120]
    mov qword ptr [rip + gEncoder+56], rax
    and qword ptr [rip + gEncoder+24], 0
    mov rax, qword ptr [rsp + 112]
    mov qword ptr [rip + gEncoder+64], rax
    and qword ptr [rsp + 112], 0
    and qword ptr [rsp + 104], 0
    mov esi, 1
    jmp .LEncoder_Start_50
    .seh_endproc

Encoder_NewFrame:
    .seh_proc Encoder_NewFrame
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
    .seh_endprologue
    mov rdi, r8
    mov rax, qword ptr [rip + __security_cookie]
    xor rax, rsp
    mov qword ptr [rsp + 128], rax
    mov qword ptr [rip + gEncoder+496], r8
    mov rax, qword ptr [rip + gEncoder+480]
    test rax, rax
    je .LEncoder_NewFrame_1
    mov r12, rdx
    mov r15, rcx
    mov qword ptr [rsp + 72], r9
    bsf rbx, rax
    mov rax, -2
    mov ecx, ebx
    rol rax, cl
    lock  and qword ptr [rip + gEncoder+480], rax
    mov r14, qword ptr [rip + gEncoder+48]
    mov rcx, qword ptr [rip + gEncoder+56]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 24]  # ID3D11Multithread_Enter
    mov r13d, dword ptr [r12]
    mov dword ptr [rsp + 96], r13d
    mov ebp, dword ptr [r12 + 4]
    mov dword ptr [rsp + 100], ebp
    and dword ptr [rsp + 104], 0
    mov esi, dword ptr [r12 + 8]
    mov dword ptr [rsp + 108], esi
    mov r12d, dword ptr [r12 + 12]
    mov dword ptr [rsp + 112], r12d
    mov dword ptr [rsp + 116], 1
    mov eax, esi
    sub eax, r13d
    cmp eax, dword ptr [rip + gEncoder]
    jb .LEncoder_NewFrame_4
    mov eax, r12d
    sub eax, ebp
    cmp eax, dword ptr [rip + gEncoder+4]
    jae .LEncoder_NewFrame_5
.LEncoder_NewFrame_4:
    xorps xmm0, xmm0
    lea r8, [rsp + 80]
    movaps xmmword ptr [r8], xmm0
    mov rax, qword ptr [r14]
    mov rdx, qword ptr [rip + gEncoder+80]
    mov rcx, r14
    call qword ptr [rax + 400]  # ID3D11DeviceContext_ClearRenderTargetView
    mov eax, dword ptr [rip + gEncoder]
    cmp eax, esi
    cmovb esi, eax
    add esi, r13d
    mov dword ptr [rsp + 108], esi
    mov eax, dword ptr [rip + gEncoder+4]
    cmp eax, r12d
    cmovb r12d, eax
    add r12d, ebp
    mov dword ptr [rsp + 112], r12d
.LEncoder_NewFrame_5:
    mov rax, qword ptr [r14]
    mov rdx, qword ptr [rip + gEncoder+88]
    lea rcx, [rsp + 96]
    and dword ptr [rsp + 56], 0
    mov qword ptr [rsp + 64], rcx
    and dword ptr [rsp + 40], 0
    mov qword ptr [rsp + 48], r15
    and dword ptr [rsp + 32], 0
    mov rcx, r14
    xor r8d, r8d
    xor r9d, r9d
    call qword ptr [rax + 368]  # ID3D11DeviceContext_CopySubresourceRegion
    cmp qword ptr [rip + gEncoder+104], 0
    je .LEncoder_NewFrame_7
    mov rax, qword ptr [r14]
    mov rcx, r14
    call qword ptr [rax + 880]  # ID3D11DeviceContext_ClearState
    mov rax, qword ptr [r14]
    lea r15, [rip + gEncoder+136]
    mov rcx, r14
    mov edx, 1
    mov r8d, 1
    mov r9, r15
    call qword ptr [rax + 568]  # ID3D11DeviceContext_CSSetConstantBuffers
    mov rax, qword ptr [r14]
    mov rdx, qword ptr [rip + gEncoder+144]
    mov rcx, r14
    xor r8d, r8d
    xor r9d, r9d
    call qword ptr [rax + 552]  # ID3D11DeviceContext_CSSetShader
    mov rax, qword ptr [r14]
    lea r9, [rip + gEncoder+104]
    mov rcx, r14
    xor edx, edx
    mov r8d, 1
    call qword ptr [rax + 536]  # ID3D11DeviceContext_CSSetShaderResources
    mov rax, qword ptr [r14]
    and qword ptr [rsp + 32], 0
    lea r9, [rip + gEncoder+128]
    mov rcx, r14
    xor edx, edx
    mov r8d, 1
    call qword ptr [rax + 544]  # ID3D11DeviceContext_CSSetUnorderedAccessViews
    mov rax, qword ptr [r14]
    mov r8d, dword ptr [rip + gEncoder+164]
    add r8d, 15
    shr r8d, 4
    mov edx, dword ptr [rip + gEncoder+168]
    add edx, 15
    shr edx, 4
    mov rcx, r14
    mov r9d, 1
    call qword ptr [rax + 328]  # ID3D11DeviceContext_Dispatch
    mov rax, qword ptr [r14]
    mov rcx, r14
    call qword ptr [rax + 880]  # ID3D11DeviceContext_ClearState
    mov rax, qword ptr [r14]
    mov rcx, r14
    mov edx, 1
    mov r8d, 1
    mov r9, r15
    call qword ptr [rax + 568]  # ID3D11DeviceContext_CSSetConstantBuffers
    mov rax, qword ptr [r14]
    mov rdx, qword ptr [rip + gEncoder+152]
    mov rcx, r14
    xor r8d, r8d
    xor r9d, r9d
    call qword ptr [rax + 552]  # ID3D11DeviceContext_CSSetShader
    mov rax, qword ptr [r14]
    lea r9, [rip + gEncoder+120]
    mov rcx, r14
    xor edx, edx
    mov r8d, 1
    call qword ptr [rax + 536]  # ID3D11DeviceContext_CSSetShaderResources
    mov rax, qword ptr [r14]
    and qword ptr [rsp + 32], 0
    lea r9, [rip + gEncoder+112]
    mov rcx, r14
    xor edx, edx
    mov r8d, 1
    call qword ptr [rax + 544]  # ID3D11DeviceContext_CSSetUnorderedAccessViews
    mov rax, qword ptr [r14]
    mov r8d, dword ptr [rip + gEncoder+172]
    add r8d, 15
    shr r8d, 4
    mov edx, dword ptr [rip + gEncoder+168]
    add edx, 15
    shr edx, 4
    mov rcx, r14
    mov r9d, 1
    call qword ptr [rax + 328]  # ID3D11DeviceContext_Dispatch
.LEncoder_NewFrame_7:
    imul rax, rbx, 24
    lea r12, [rip + gEncoder]
    movdqu xmm0, xmmword ptr [rax + r12 + 232]
    pshufd xmm0, xmm0, 78
    lea r15, [rsp + 96]
    movdqa xmmword ptr [r15], xmm0
    mov rax, qword ptr [r14]
    mov rcx, r14
    call qword ptr [rax + 880]  # ID3D11DeviceContext_ClearState
    mov rax, qword ptr [r14]
    mov rdx, qword ptr [rip + gEncoder+184]
    mov rcx, r14
    xor r8d, r8d
    xor r9d, r9d
    call qword ptr [rax + 552]  # ID3D11DeviceContext_CSSetShader
    mov rax, qword ptr [r14]
    lea r9, [rip + gEncoder+208]
    mov rcx, r14
    xor edx, edx
    mov r8d, 1
    call qword ptr [rax + 568]  # ID3D11DeviceContext_CSSetConstantBuffers
    mov rax, qword ptr [r14]
    lea r9, [rip + gEncoder+176]
    mov rcx, r14
    xor edx, edx
    mov r8d, 1
    call qword ptr [rax + 536]  # ID3D11DeviceContext_CSSetShaderResources
    mov rax, qword ptr [r14]
    and qword ptr [rsp + 32], 0
    mov rcx, r14
    xor edx, edx
    mov r8d, 2
    mov r9, r15
    call qword ptr [rax + 544]  # ID3D11DeviceContext_CSSetUnorderedAccessViews
    mov rax, qword ptr [r14]
    mov r8d, dword ptr [rip + gEncoder+220]
    shr r8d
    add r8d, 15
    shr r8d, 4
    mov edx, dword ptr [rip + gEncoder+216]
    shr edx
    add edx, 15
    shr edx, 4
    mov rcx, r14
    mov r9d, 1
    call qword ptr [rax + 328]  # ID3D11DeviceContext_Dispatch
    mov rax, qword ptr [r14]
    mov rcx, r14
    call qword ptr [rax + 888]  # ID3D11DeviceContext_Flush
    mov rcx, qword ptr [rip + gEncoder+56]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 32]  # ID3D11Multithread_Leave
    cmp qword ptr [rip + gEncoder+24], 0
    jne .LEncoder_NewFrame_9
    mov qword ptr [rip + gEncoder+24], rdi
.LEncoder_NewFrame_9:
    mov rbx, qword ptr [r12 + 8*rbx + 416]
    mov rax, qword ptr [rbx]
    mov rsi, qword ptr [rax + 304]
    mov r8d, dword ptr [rip + gEncoder+16]
    mov ecx, dword ptr [rip + gEncoder+20]
    mov edx, 10000000
    xor r9d, r9d
    call MFllMulDiv
    mov rcx, rbx
    mov rdx, rax
    call rsi  # IMFSample_SetSampleDuration
    mov rax, qword ptr [rbx]
    mov rsi, qword ptr [rax + 288]
    sub rdi, qword ptr [rip + gEncoder+24]
    mov edx, 10000000
    mov rcx, rdi
    mov r8, qword ptr [rsp + 72]
    xor r9d, r9d
    call MFllMulDiv
    mov rcx, rbx
    mov rdx, rax
    call rsi  # IMFSample_SetSampleTime
    cmp dword ptr [rip + gEncoder+488], 0
    mov rax, qword ptr [rbx]
    lea rdx, [rip + MFSampleExtension_Discontinuity]
    mov rcx, rbx
    je .LEncoder_NewFrame_11
    mov r8d, 1
    call qword ptr [rax + 168]  # IMFSample_SetUINT32
    and dword ptr [rip + gEncoder+488], 0
    jmp .LEncoder_NewFrame_12
.LEncoder_NewFrame_1:
    sub rdi, qword ptr [rip + gEncoder+24]
    mov edx, 10000000
    mov rcx, rdi
    mov r8, r9
    xor r9d, r9d
    call MFllMulDiv
    mov rcx, qword ptr [rip + gEncoder+64]
    mov r9, qword ptr [rcx]
    mov edx, dword ptr [rip + gEncoder+72]
    mov r8, rax
    call qword ptr [r9 + 56]  # IMFSinkWriter_SendStreamTick
    mov dword ptr [rip + gEncoder+488], 1
    jmp .LEncoder_NewFrame_13
.LEncoder_NewFrame_11:
    call qword ptr [rax + 152]  # IMFSample_DeleteItem
.LEncoder_NewFrame_12:
    mov rax, qword ptr [rbx]
    lea rdx, [rip + IID_IMFTrackedSample]
    lea rsi, [rsp + 96]
    mov rcx, rbx
    mov r8, rsi
    call qword ptr [rax]  # IMFSample_QueryInterface
    mov rcx, qword ptr [rsi]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + gEncoder+32]
    xor r8d, r8d
    call qword ptr [rax + 24]  # IMFTrackedSample_SetAllocator
    mov rcx, qword ptr [rsi]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # IMFTrackedSample_Release
    mov rcx, qword ptr [rip + gEncoder+64]
    mov rax, qword ptr [rcx]
    mov edx, dword ptr [rip + gEncoder+72]
    mov r8, rbx
    call qword ptr [rax + 48]  # IMFSinkWriter_WriteSample
    mov rax, qword ptr [rbx]
    mov rcx, rbx
    call qword ptr [rax + 16]  # IMFSample_Release
.LEncoder_NewFrame_13:
    mov rcx, qword ptr [rsp + 128]
    xor rcx, rsp
    call __security_check_cookie
    nop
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

Encoder__QueryInterface:
    test r8, r8
    je .LEncoder__QueryInterface_1
    movdqu xmm0, xmmword ptr [rdx]
    movdqu xmm1, xmmword ptr [rip + IID_IUnknown]
    pcmpeqb xmm1, xmm0
    pmovmskb eax, xmm1
    cmp eax, 65535
    je .LEncoder__QueryInterface_4
    movdqu xmm0, xmmword ptr [rdx]
    movdqu xmm1, xmmword ptr [rip + IID_IMFAsyncCallback]
    pcmpeqb xmm1, xmm0
    pmovmskb edx, xmm1
    mov eax, -2147467262
    cmp edx, 65535
    je .LEncoder__QueryInterface_4
    ret
.LEncoder__QueryInterface_4:
    mov qword ptr [r8], rcx
    xor eax, eax
    ret
.LEncoder__QueryInterface_1:
    mov eax, -2147467261
    ret

Encoder__GetParameters:
    and dword ptr [rdx], 0
    mov dword ptr [r8], 5
    xor eax, eax
    ret

Encoder__VideoInvoke:
    .seh_proc Encoder__VideoInvoke
    push rsi
    .seh_pushreg rsi
    push rdi
    .seh_pushreg rdi
    push rbx
    .seh_pushreg rbx
    sub rsp, 64
    .seh_stackalloc 64
    .seh_endprologue
    mov rsi, rcx
    mov rax, qword ptr [rip + __security_cookie]
    xor rax, rsp
    mov qword ptr [rsp + 56], rax
    mov rax, qword ptr [rdx]
    lea rdi, [rsp + 48]
    mov rcx, rdx
    mov rdx, rdi
    call qword ptr [rax + 48]  # IMFAsyncResult_GetObject
    mov rcx, qword ptr [rdi]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + IID_IMFSample]
    lea rbx, [rsp + 40]
    mov r8, rbx
    call qword ptr [rax]  # IUnknown_QueryInterface
    mov rcx, qword ptr [rdi]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # IUnknown_Release
    xor ecx, ecx
    mov rax, qword ptr [rbx]
.LEncoder__VideoInvoke_1:
    cmp rcx, 8
    je .LEncoder__VideoInvoke_4
    cmp rax, qword ptr [rsi + 8*rcx + 384]
    je .LEncoder__VideoInvoke_3
    inc rcx
    jmp .LEncoder__VideoInvoke_1
.LEncoder__VideoInvoke_3:
    mov eax, 1
    shl rax, cl
    lock  or qword ptr [rsi + 448], rax
    add rsi, 448
    mov rcx, rsi
    call WakeByAddressSingle
.LEncoder__VideoInvoke_4:
    mov rcx, qword ptr [rsp + 56]
    xor rcx, rsp
    call __security_check_cookie
    xor eax, eax
    add rsp, 64
    pop rbx
    pop rdi
    pop rsi
    ret
    .seh_endproc

Encoder__AudioInvoke:
    .seh_proc Encoder__AudioInvoke
    push rsi
    .seh_pushreg rsi
    push rdi
    .seh_pushreg rdi
    push rbx
    .seh_pushreg rbx
    sub rsp, 64
    .seh_stackalloc 64
    .seh_endprologue
    mov rsi, rcx
    mov rax, qword ptr [rip + __security_cookie]
    xor rax, rsp
    mov qword ptr [rsp + 56], rax
    mov rax, qword ptr [rdx]
    lea rdi, [rsp + 48]
    mov rcx, rdx
    mov rdx, rdi
    call qword ptr [rax + 48]  # IMFAsyncResult_GetObject
    mov rcx, qword ptr [rdi]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + IID_IMFSample]
    lea rbx, [rsp + 40]
    mov r8, rbx
    call qword ptr [rax]  # IUnknown_QueryInterface
    mov rcx, qword ptr [rdi]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # IUnknown_Release
    xor ecx, ecx
    mov rax, qword ptr [rbx]
.LEncoder__AudioInvoke_1:
    cmp rcx, 16
    je .LEncoder__AudioInvoke_4
    cmp rax, qword ptr [rsi + 8*rcx + 472]
    je .LEncoder__AudioInvoke_3
    inc rcx
    jmp .LEncoder__AudioInvoke_1
.LEncoder__AudioInvoke_3:
    mov eax, 1
    shl rax, cl
    lock  or qword ptr [rsi + 600], rax
    add rsi, 600
    mov rcx, rsi
    call WakeByAddressSingle
.LEncoder__AudioInvoke_4:
    mov rcx, qword ptr [rsp + 56]
    xor rcx, rsp
    call __security_check_cookie
    xor eax, eax
    add rsp, 64
    pop rbx
    pop rdi
    pop rsi
    ret
    .seh_endproc
