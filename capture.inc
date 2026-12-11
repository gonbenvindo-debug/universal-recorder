# Windows Graphics Capture, D3D11 devices and frame callbacks.

.text
    .section .rdata,"dr"
    .p2align 4, 0x0
__xmm@00000000000000000000002c00000001:
    .long 1
    .long 44
    .long 0
    .long 0
    .p2align 4, 0x0
__xmm@00000000000000000000003300000001:
    .long 1
    .long 51
    .long 0
    .long 0
    .text
ScreenCapture_Create:
    .seh_proc ScreenCapture_Create
    push rsi
    .seh_pushreg rsi
    push rdi
    .seh_pushreg rdi
    sub rsp, 120
    .seh_stackalloc 120
    .seh_endprologue
    mov rax, qword ptr [rip + __security_cookie]
    xor rax, rsp
    mov qword ptr [rsp + 112], rax
    xor ecx, ecx
    call qword ptr [rip + __imp_RoInitialize]
    movsd xmm0, qword ptr [rip + __xmm@00000000000000000000002c00000001]
    lea rcx, [rsp + 80]
    movaps xmmword ptr [rcx], xmm0
    lea rax, [rip + RuntimeClass_Windows_Graphics_Capture_GraphicsCaptureItem]
    mov qword ptr [rcx + 16], rax
    movsd xmm0, qword ptr [rip + __xmm@00000000000000000000003300000001]
    lea rsi, [rsp + 48]
    movaps xmmword ptr [rsi], xmm0
    lea rax, [rip + RuntimeClass_Windows_Graphics_Capture_Direct3D11CaptureFramePool]
    mov qword ptr [rsi + 16], rax
    lea rdx, [rip + IID_IGraphicsCaptureItemInterop]
    lea r8, [rip + gCapture]
    mov rdi, qword ptr [rip + __imp_RoGetActivationFactory]
    call rdi
    lea rdx, [rip + IID_IDirect3D11CaptureFramePoolStatics]
    lea r8, [rip + gCapture+8]
    mov rcx, rsi
    call rdi
    and qword ptr [rip + gCapture+16], 0
    movabs rax, 8589934604
    lea rcx, [rsp + 32]
    mov qword ptr [rcx], rax
    and dword ptr [rcx + 8], 0
    lea rdx, [rip + gCapture+24]
    call qword ptr [rip + __imp_CreateDispatcherQueueController]
    lea rax, [rip + ScreenCapture__OnFrameHandlerVtbl]
    mov qword ptr [rip + gCapture+72], rax
    lea rax, [rip + ScreenCapture__OnCloseHandlerVtbl]
    mov qword ptr [rip + gCapture+80], rax
    lea rax, [rip + OnCaptureFrame]
    mov qword ptr [rip + gCapture+64], rax
    mov rcx, qword ptr [rsp + 112]
    xor rcx, rsp
    call __security_check_cookie
    nop
    add rsp, 120
    pop rdi
    pop rsi
    ret
    .seh_endproc

OnCaptureFrame:
    .seh_proc OnCaptureFrame
    sub rsp, 56
    .seh_stackalloc 56
    .seh_endprologue
    mov rax, qword ptr [rip + __security_cookie]
    xor rax, rsp
    mov qword ptr [rsp + 48], rax
    test rdx, rdx
    je .LOnCaptureFrame_1
    mov r10, rdx
    mov eax, dword ptr [rip + gRecordingLimitFramerate]
    mov r8, qword ptr [rdx + 8]
    test rax, rax
    je .LOnCaptureFrame_3
    imul rax, r8
    mov r9, qword ptr [rip + gRecordingNextEncode]
    mov cl, 1
    cmp rax, r9
    jb .LOnCaptureFrame_6
    test r9, r9
    cmove r9, rax
    sub rax, r9
    mov r11, qword ptr [rip + gTickFreq]
    xor ecx, ecx
    xor edx, edx
    div r11
    inc rax
    imul rax, r11
    add rax, r9
    mov qword ptr [rip + gRecordingNextEncode], rax
    jmp .LOnCaptureFrame_6
.LOnCaptureFrame_1:
    mov rcx, qword ptr [rip + gWindow]
    mov edx, 1026
    xor r8d, r8d
    xor r9d, r9d
    call qword ptr [rip + __imp_PostMessageW]
    jmp .LOnCaptureFrame_9
.LOnCaptureFrame_3:
    xor ecx, ecx
.LOnCaptureFrame_6:
    mov rax, qword ptr [rip + gRecordingLastFrame]
    mov qword ptr [rip + gRecordingLastFrame], r8
    test cl, cl
    jne .LOnCaptureFrame_9
    cmp r8, rax
    jbe .LOnCaptureFrame_9
    mov r9, qword ptr [rip + gTickFreq]
    mov rcx, qword ptr [r10]
    movups xmm0, xmmword ptr [r10 + 16]
    lea rdx, [rsp + 32]
    movaps xmmword ptr [rdx], xmm0
    call Encoder_NewFrame
.LOnCaptureFrame_9:
    mov rcx, qword ptr [rsp + 48]
    xor rcx, rsp
    call __security_check_cookie
    mov al, 1
    add rsp, 56
    ret
    .seh_endproc

ScreenCapture_Stop:
    .seh_proc ScreenCapture_Stop
    push rsi
    .seh_pushreg rsi
    push rdi
    .seh_pushreg rdi
    sub rsp, 56
    .seh_stackalloc 56
    .seh_endprologue
    mov rsi, rcx
    mov rax, qword ptr [rip + __security_cookie]
    xor rax, rsp
    mov qword ptr [rsp + 48], rax
    mov rdx, qword ptr [rcx + 88]
    test rdx, rdx
    je .LScreenCapture_Stop_2
    mov rcx, qword ptr [rsi + 48]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 72]
    and qword ptr [rsi + 88], 0
.LScreenCapture_Stop_2:
    mov rdx, qword ptr [rsi + 96]
    test rdx, rdx
    je .LScreenCapture_Stop_4
    mov rcx, qword ptr [rsi + 40]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 72]
    and qword ptr [rsi + 96], 0
.LScreenCapture_Stop_4:
    mov rcx, qword ptr [rsi + 56]
    test rcx, rcx
    je .LScreenCapture_Stop_6
    mov rax, qword ptr [rcx]
    lea rdx, [rip + IID_IClosable]
    lea rdi, [rsp + 40]
    mov r8, rdi
    call qword ptr [rax]
    mov rcx, qword ptr [rdi]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 48]
    mov rcx, qword ptr [rdi]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]
    mov rcx, qword ptr [rsi + 56]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]
    and qword ptr [rsi + 56], 0
.LScreenCapture_Stop_6:
    cmp qword ptr [rsi + 40], 0
    je .LScreenCapture_Stop_8
    mov rcx, qword ptr [rsi + 48]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + IID_IClosable]
    lea rdi, [rsp + 40]
    mov r8, rdi
    call qword ptr [rax]
    mov rcx, qword ptr [rdi]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 48]
    mov rcx, qword ptr [rdi]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]
    mov rcx, qword ptr [rsi + 48]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]
    mov rcx, qword ptr [rsi + 40]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]
    and qword ptr [rsi + 40], 0
.LScreenCapture_Stop_8:
    mov rcx, qword ptr [rsi + 32]
    test rcx, rcx
    je .LScreenCapture_Stop_10
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]
    and qword ptr [rsi + 32], 0
.LScreenCapture_Stop_10:
    mov rcx, qword ptr [rsp + 48]
    xor rcx, rsp
    call __security_check_cookie
    nop
    add rsp, 56
    pop rdi
    pop rsi
    ret
    .seh_endproc

CreateDevice:
    .seh_proc CreateDevice
    push rsi
    .seh_pushreg rsi
    sub rsp, 128
    .seh_stackalloc 128
    .seh_endprologue
    mov rax, qword ptr [rip + __security_cookie]
    xor rax, rsp
    mov qword ptr [rsp + 120], rax
    and qword ptr [rsp + 104], 0
    lea rcx, [rip + IID_IDXGIFactory]
    lea rsi, [rsp + 96]
    mov rdx, rsi
    call CreateDXGIFactory
    test eax, eax
    js .LCreateDevice_1
    mov rcx, qword ptr [rsp + 96]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + IID_IDXGIFactory6]
    lea r8, [rsp + 88]
    call qword ptr [rax]  # IDXGIFactory_QueryInterface
    test eax, eax
    js .LCreateDevice_6
    mov rcx, qword ptr [rsp + 88]
    mov rax, qword ptr [rcx]
    lea rdx, [rsp + 104]
    mov qword ptr [rsp + 32], rdx
    lea r9, [rip + IID_IDXGIAdapter]
    xor edx, edx
    mov r8d, 1
    call qword ptr [rax + 232]  # IDXGIFactory6_EnumAdapterByGpuPreference
    test eax, eax
    jns .LCreateDevice_5
    and qword ptr [rsp + 104], 0
.LCreateDevice_5:
    mov rcx, qword ptr [rsp + 88]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # IDXGIFactory6_Release
.LCreateDevice_6:
    mov rcx, qword ptr [rsp + 96]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # IDXGIFactory_Release
    mov rcx, qword ptr [rsp + 104]
    jmp .LCreateDevice_7
.LCreateDevice_1:
    xor ecx, ecx
.LCreateDevice_7:
    xor edx, edx
    test rcx, rcx
    sete dl
    lea rax, [rsp + 116]
    mov dword ptr [rax], 45056
    xorps xmm0, xmm0
    movups xmmword ptr [rsp + 64], xmm0
    mov qword ptr [rsp + 56], rsi
    mov qword ptr [rsp + 32], rax
    mov dword ptr [rsp + 48], 7
    mov dword ptr [rsp + 40], 1
    xor r8d, r8d
    xor r9d, r9d
    call D3D11CreateDevice
    test eax, eax
    jns .LCreateDevice_9
    lea rcx, [rip + textCouldNotCreateTheDirect3d11Device]
    lea rdx, [rip + textError]
    mov r8d, 3
    call ShowNotification
    and qword ptr [rsp + 96], 0
.LCreateDevice_9:
    mov rcx, qword ptr [rsp + 104]
    test rcx, rcx
    je .LCreateDevice_11
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # IDXGIAdapter_Release
.LCreateDevice_11:
    mov rsi, qword ptr [rsp + 96]
    mov rcx, qword ptr [rsp + 120]
    xor rcx, rsp
    call __security_check_cookie
    mov rax, rsi
    add rsp, 128
    pop rsi
    ret
    .seh_endproc

ScreenCapture_CreateForMonitor:
    .seh_proc ScreenCapture_CreateForMonitor
    push rsi
    .seh_pushreg rsi
    push rdi
    .seh_pushreg rdi
    sub rsp, 88
    .seh_stackalloc 88
    .seh_endprologue
    mov rsi, rdx
    mov rax, qword ptr [rip + __security_cookie]
    xor rax, rsp
    mov qword ptr [rsp + 80], rax
    mov rax, qword ptr [rcx]
    lea rdx, [rip + IID_IDXGIDevice]
    lea rdi, [rsp + 72]
    mov r8, rdi
    call qword ptr [rax]  # ID3D11Device_QueryInterface
    mov rcx, qword ptr [rdi]
    lea rdx, [rip + gCapture+32]
    call qword ptr [rip + __imp_CreateDirect3D11DeviceFromDXGIDevice]
    mov rcx, qword ptr [rdi]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # IDXGIDevice_Release
    mov rcx, qword ptr [rip + gCapture]
    mov rax, qword ptr [rcx]
    lea r8, [rip + IID_IGraphicsCaptureItem]
    lea r9, [rsp + 64]
    mov rdx, rsi
    call qword ptr [rax + 32]
    test eax, eax
    js .LScreenCapture_CreateForMonitor_4
    mov rcx, qword ptr [rsp + 64]
    mov rax, qword ptr [rcx]
    lea rsi, [rsp + 56]
    mov rdx, rsi
    call qword ptr [rax + 56]
    mov rax, qword ptr [rsi]
    mov rcx, qword ptr [rip + gCapture+8]
    mov r10, qword ptr [rcx]
    mov rdx, qword ptr [rip + gCapture+32]
    lea r8, [rsp + 48]
    mov qword ptr [rsp + 40], r8
    mov qword ptr [rsp + 32], rax
    mov r8d, 87
    mov r9d, 2
    call qword ptr [r10 + 48]
    mov rcx, qword ptr [rsp + 64]
    test eax, eax
    js .LScreenCapture_CreateForMonitor_3
    mov qword ptr [rip + gCapture+40], rcx
    mov rax, qword ptr [rsp + 48]
    mov qword ptr [rip + gCapture+48], rax
    and qword ptr [rip + gCapture+128], 0
    mov rax, qword ptr [rsp + 56]
    mov qword ptr [rip + gCapture+104], rax
    and qword ptr [rip + gCapture+112], 0
    mov qword ptr [rip + gCapture+120], rax
    mov byte ptr [rip + gCapture+137], 0
    mov sil, 1
    jmp .LScreenCapture_CreateForMonitor_5
.LScreenCapture_CreateForMonitor_3:
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]
.LScreenCapture_CreateForMonitor_4:
    mov rcx, qword ptr [rip + gCapture+32]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]
    xor esi, esi
.LScreenCapture_CreateForMonitor_5:
    mov rcx, qword ptr [rsp + 80]
    xor rcx, rsp
    call __security_check_cookie
    mov eax, esi
    add rsp, 88
    pop rdi
    pop rsi
    ret
    .seh_endproc

ScreenCapture_Start:
    .seh_proc ScreenCapture_Start
    push rsi
    .seh_pushreg rsi
    sub rsp, 80
    .seh_stackalloc 80
    .seh_endprologue
    mov rax, qword ptr [rip + __security_cookie]
    xor rax, rsp
    mov qword ptr [rsp + 72], rax
    mov rcx, qword ptr [rip + gCapture+48]
    mov rax, qword ptr [rcx]
    mov rdx, qword ptr [rip + gCapture+40]
    lea rsi, [rsp + 64]
    mov r8, rsi
    call qword ptr [rax + 80]
    mov rcx, qword ptr [rsi]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + IID_IGraphicsCaptureSession2]
    lea r8, [rsp + 56]
    call qword ptr [rax]
    test eax, eax
    js .LScreenCapture_Start_2
    mov rcx, qword ptr [rsp + 56]
    mov rax, qword ptr [rcx]
    mov dl, 1
    call qword ptr [rax + 56]
    mov rcx, qword ptr [rsp + 56]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]
.LScreenCapture_Start_2:
    mov rcx, qword ptr [rsp + 64]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + IID_IGraphicsCaptureSession3]
    lea r8, [rsp + 48]
    call qword ptr [rax]
    test eax, eax
    js .LScreenCapture_Start_4
    mov rcx, qword ptr [rsp + 48]
    mov rax, qword ptr [rcx]
    xor edx, edx
    call qword ptr [rax + 56]
    mov rcx, qword ptr [rsp + 48]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]
.LScreenCapture_Start_4:
    mov rcx, qword ptr [rsp + 64]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + IID_IGraphicsCaptureSession5]
    lea r8, [rsp + 40]
    call qword ptr [rax]
    test eax, eax
    js .LScreenCapture_Start_6
    mov rcx, qword ptr [rsp + 40]
    mov rax, qword ptr [rcx]
    mov edx, 10000
    call qword ptr [rax + 56]
    mov rcx, qword ptr [rsp + 40]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]
.LScreenCapture_Start_6:
    mov rcx, qword ptr [rsp + 64]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + IID_IGraphicsCaptureSession6]
    lea r8, [rsp + 32]
    call qword ptr [rax]
    test eax, eax
    js .LScreenCapture_Start_8
    mov rcx, qword ptr [rsp + 32]
    mov rax, qword ptr [rcx]
    xor edx, edx
    call qword ptr [rax + 56]
    mov rcx, qword ptr [rsp + 32]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]
.LScreenCapture_Start_8:
    cmp qword ptr [rip + gCapture+64], 0
    je .LScreenCapture_Start_10
    mov rcx, qword ptr [rip + gCapture+48]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + gCapture+72]
    lea r8, [rip + gCapture+88]
    call qword ptr [rax + 64]
    mov rcx, qword ptr [rip + gCapture+40]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + gCapture+80]
    lea r8, [rip + gCapture+96]
    call qword ptr [rax + 64]
.LScreenCapture_Start_10:
    mov rcx, qword ptr [rsp + 64]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 48]
    mov rax, qword ptr [rsp + 64]
    mov qword ptr [rip + gCapture+56], rax
    mov rcx, qword ptr [rsp + 72]
    xor rcx, rsp
    call __security_check_cookie
    nop
    add rsp, 80
    pop rsi
    ret
    .seh_endproc

    .section .rdata,"dr"
    .p2align 4, 0x0
__xmm@e8dfa6cf8912a5a35a3e79cf51a947f7:
    .byte 247
    .byte 71
    .byte 169
    .byte 81
    .byte 207
    .byte 121
    .byte 62
    .byte 90
    .byte 163
    .byte 165
    .byte 18
    .byte 137
    .byte 207
    .byte 166
    .byte 223
    .byte 232
    .text
ScreenCapture__FrameQueryInterface:
    test r8, r8
    je .LScreenCapture__FrameQueryInterface_1
    movdqu xmm0, xmmword ptr [rdx]
    pcmpeqb xmm0, xmmword ptr [rip + __xmm@e8dfa6cf8912a5a35a3e79cf51a947f7]
    pmovmskb eax, xmm0
    cmp eax, 65535
    je .LScreenCapture__FrameQueryInterface_5
    movdqu xmm0, xmmword ptr [rdx]
    movdqu xmm1, xmmword ptr [rip + IID_IAgileObject]
    pcmpeqb xmm1, xmm0
    pmovmskb eax, xmm1
    cmp eax, 65535
    je .LScreenCapture__FrameQueryInterface_5
    movdqu xmm0, xmmword ptr [rdx]
    movdqu xmm1, xmmword ptr [rip + IID_IUnknown]
    pcmpeqb xmm1, xmm0
    pmovmskb edx, xmm1
    mov eax, -2147467262
    cmp edx, 65535
    je .LScreenCapture__FrameQueryInterface_5
    ret
.LScreenCapture__FrameQueryInterface_5:
    mov qword ptr [r8], rcx
    xor eax, eax
    ret
.LScreenCapture__FrameQueryInterface_1:
    mov eax, -2147467261
    ret

StaticCallbackRefCount:
    mov eax, 1
    ret

ScreenCapture__FrameInvoke:
    .seh_proc ScreenCapture__FrameInvoke
    push rsi
    .seh_pushreg rsi
    push rdi
    .seh_pushreg rdi
    push rbx
    .seh_pushreg rbx
    sub rsp, 192
    .seh_stackalloc 192
    .seh_endprologue
    mov rsi, rcx
    mov rax, qword ptr [rip + __security_cookie]
    xor rax, rsp
    mov qword ptr [rsp + 184], rax
    mov rcx, qword ptr [rcx - 24]
    mov rax, qword ptr [rcx]
    lea rdi, [rsp + 176]
    mov rdx, rdi
    call qword ptr [rax + 56]
    test eax, eax
    setns al
    mov rcx, qword ptr [rdi]
    test rcx, rcx
    setne dl
    test al, dl
    je .LScreenCapture__FrameInvoke_5
    mov rax, qword ptr [rcx]
    lea rdx, [rsp + 168]
    call qword ptr [rax + 56]
    mov rcx, qword ptr [rsp + 176]
    mov rax, qword ptr [rcx]
    lea rdx, [rsp + 160]
    call qword ptr [rax + 64]
    mov rcx, qword ptr [rsp + 176]
    mov rax, qword ptr [rcx]
    lea rdi, [rsp + 152]
    mov rdx, rdi
    call qword ptr [rax + 48]
    mov rcx, qword ptr [rdi]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + IID_IDirect3DDxgiInterfaceAccess]
    lea rbx, [rsp + 144]
    mov r8, rbx
    call qword ptr [rax]
    mov rcx, qword ptr [rdi]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]
    mov rcx, qword ptr [rbx]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + IID_ID3D11Texture2D]
    lea rdi, [rsp + 136]
    mov r8, rdi
    call qword ptr [rax + 24]
    mov rcx, qword ptr [rbx]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]
    mov rcx, qword ptr [rdi]
    mov rax, qword ptr [rcx]
    lea rdx, [rsp + 92]
    call qword ptr [rax + 80]  # ID3D11Texture2D_GetDesc
    mov eax, dword ptr [rsi + 40]
    mov edx, dword ptr [rsi + 44]
    mov ecx, dword ptr [rsi + 48]
    mov r8d, dword ptr [rsi + 52]
    cmp ecx, eax
    setg r9b
    cmp r8d, edx
    setg r10b
    test r9b, r10b
    je .LScreenCapture__FrameInvoke_2
    lea rdi, [rsi - 72]
    mov r9, qword ptr [rsp + 136]
    mov r10, qword ptr [rsp + 168]
    mov r11, qword ptr [rsp + 176]
    lea rbx, [rsp + 40]
    mov qword ptr [rbx], r9
    mov qword ptr [rbx + 8], r10
    mov dword ptr [rbx + 16], eax
    mov dword ptr [rbx + 20], edx
    mov dword ptr [rbx + 24], ecx
    mov dword ptr [rbx + 28], r8d
    mov rax, qword ptr [rsp + 160]
    mov qword ptr [rbx + 32], rax
    mov qword ptr [rbx + 40], r11
    mov rcx, rdi
    mov rdx, rbx
    call qword ptr [rsi - 8]
    mov esi, eax
    mov rcx, rdi
    mov rdx, rbx
    call ScreenCapture_ReleaseFrame
    test sil, sil
    jne .LScreenCapture__FrameInvoke_5
    mov rcx, rdi
    call ScreenCapture_Stop
    jmp .LScreenCapture__FrameInvoke_5
.LScreenCapture__FrameInvoke_2:
    mov rcx, qword ptr [rsp + 176]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]
.LScreenCapture__FrameInvoke_5:
    mov rcx, qword ptr [rsp + 184]
    xor rcx, rsp
    call __security_check_cookie
    xor eax, eax
    add rsp, 192
    pop rbx
    pop rdi
    pop rsi
    ret
    .seh_endproc

ScreenCapture_ReleaseFrame:
    .seh_proc ScreenCapture_ReleaseFrame
    push rsi
    .seh_pushreg rsi
    push rdi
    .seh_pushreg rdi
    sub rsp, 40
    .seh_stackalloc 40
    .seh_endprologue
    mov rdi, rdx
    mov rsi, rcx
    mov rcx, qword ptr [rdx]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # ID3D11Texture2D_Release
    mov rcx, qword ptr [rdi + 40]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # IUnknown_Release
    mov eax, dword ptr [rdi + 32]
    cmp dword ptr [rsi + 104], eax
    jne .LScreenCapture_ReleaseFrame_1
    mov ecx, dword ptr [rdi + 36]
    cmp dword ptr [rsi + 108], ecx
    jne .LScreenCapture_ReleaseFrame_3
    jmp .LScreenCapture_ReleaseFrame_4
.LScreenCapture_ReleaseFrame_1:
    mov ecx, dword ptr [rdi + 36]
.LScreenCapture_ReleaseFrame_3:
    mov dword ptr [rsi + 104], eax
    mov dword ptr [rsi + 108], ecx
    mov rdx, qword ptr [rsi + 32]
    mov rcx, qword ptr [rsi + 48]
    mov rax, qword ptr [rcx]
    mov r8, qword ptr [rsi + 104]
    mov qword ptr [rsp + 32], r8
    mov r8d, 87
    mov r9d, 2
    call qword ptr [rax + 48]
    nop
.LScreenCapture_ReleaseFrame_4:
    add rsp, 40
    pop rdi
    pop rsi
    ret
    .seh_endproc

    .section .rdata,"dr"
    .p2align 4, 0x0
__xmm@e2ee6e34898521805bd9a68ce9c610c0:
    .byte 192
    .byte 16
    .byte 198
    .byte 233
    .byte 140
    .byte 166
    .byte 217
    .byte 91
    .byte 128
    .byte 33
    .byte 133
    .byte 137
    .byte 52
    .byte 110
    .byte 238
    .byte 226
    .text
ScreenCapture__CloseQueryInterface:
    test r8, r8
    je .LScreenCapture__CloseQueryInterface_1
    movdqu xmm0, xmmword ptr [rdx]
    pcmpeqb xmm0, xmmword ptr [rip + __xmm@e2ee6e34898521805bd9a68ce9c610c0]
    pmovmskb eax, xmm0
    cmp eax, 65535
    je .LScreenCapture__CloseQueryInterface_5
    movdqu xmm0, xmmword ptr [rdx]
    movdqu xmm1, xmmword ptr [rip + IID_IAgileObject]
    pcmpeqb xmm1, xmm0
    pmovmskb eax, xmm1
    cmp eax, 65535
    je .LScreenCapture__CloseQueryInterface_5
    movdqu xmm0, xmmword ptr [rdx]
    movdqu xmm1, xmmword ptr [rip + IID_IUnknown]
    pcmpeqb xmm1, xmm0
    pmovmskb edx, xmm1
    mov eax, -2147467262
    cmp edx, 65535
    je .LScreenCapture__CloseQueryInterface_5
    ret
.LScreenCapture__CloseQueryInterface_5:
    mov qword ptr [r8], rcx
    xor eax, eax
    ret
.LScreenCapture__CloseQueryInterface_1:
    mov eax, -2147467261
    ret

ScreenCapture__CloseInvoke:
    .seh_proc ScreenCapture__CloseInvoke
    sub rsp, 40
    .seh_stackalloc 40
    .seh_endprologue
    mov rax, rcx
    add rcx, -80
    xor edx, edx
    call qword ptr [rax - 16]
    xor eax, eax
    add rsp, 40
    ret
    .seh_endproc
