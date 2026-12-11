# Process startup, notification menu, preferences and recording lifecycle.

.text
    .section .rdata,"dr"
    .p2align 4, 0x0
__xmm@06000052000000180000043800000780:
    .long 1920
    .long 1080
    .long 24
    .long 100663378
    .text
WinMain:
    .seh_proc WinMain
    push r15
    .seh_pushreg r15
    push r14
    .seh_pushreg r14
    push rsi
    .seh_pushreg rsi
    push rdi
    .seh_pushreg rdi
    push rbx
    .seh_pushreg rbx
    sub rsp, 784
    .seh_stackalloc 784
    movaps xmmword ptr [rsp + 768], xmm6
    .seh_savexmm xmm6, 768
    .seh_endprologue
    lea rdx, [rip + textEnUs]
    mov ecx, 8
    xor r8d, r8d
    call qword ptr [rip + __imp_SetProcessPreferredUILanguages]
    mov qword ptr [rsp + 112], 80
    lea rax, [rip + WindowProc]
    mov qword ptr [rsp + 120], rax
    and qword ptr [rsp + 128], 0
    xor ecx, ecx
    call qword ptr [rip + __imp_GetModuleHandleW]
    mov rsi, rax
    mov qword ptr [rsp + 136], rax
    xorps xmm0, xmm0
    movups xmmword ptr [rsp + 144], xmm0
    movups xmmword ptr [rsp + 160], xmm0
    lea rcx, [rip + textUniversalrecordertray]
    mov qword ptr [rsp + 176], rcx
    and qword ptr [rsp + 184], 0
    xor edx, edx
    call qword ptr [rip + __imp_FindWindowW]
    test rax, rax
    jne .LWinMain_1
    lea rdx, [rsp + 244]
    mov ecx, 272
    xor eax, eax
    mov rdi, rdx
    rep stosb es:[rdi], al
    mov dword ptr [rdx - 4], 276
    lea rdi, [rsp + 240]
    mov rcx, rdi
    call qword ptr [rip + __imp_RtlGetVersion]
    mov eax, dword ptr [rdi + 4]
    cmp eax, 11
    jae .LWinMain_7
    cmp eax, 10
    jne .LWinMain_5
    cmp dword ptr [rsp + 252], 19040
    jbe .LWinMain_5
.LWinMain_7:
    lea rbx, [rip + gConfigPath]
    mov qword ptr [rsp + 32], rbx
    xor ecx, ecx
    mov edx, 28
    xor r8d, r8d
    xor r9d, r9d
    call qword ptr [rip + __imp_SHGetFolderPathW]
    lea rdx, [rip + textUniversalRecorderIni]
    mov rcx, rbx
    call qword ptr [rip + __imp_PathAppendW]
    xor ecx, ecx
    mov edx, 2
    call qword ptr [rip + __imp_CoInitializeEx]
    lea r14, [rip + gConfig]
    mov ecx, 1032
    xor eax, eax
    mov rdi, r14
    rep stosb es:[rdi], al
    movaps xmm0, xmmword ptr [rip + __xmm@06000052000000180000043800000780]
    movups xmmword ptr [rip + maxVideoWidth], xmm0
    mov dword ptr [rip + gConfig+1048], 1
    lea rcx, [rip + FOLDERID_Videos]
    lea rdi, [rsp + 240]
    xor edx, edx
    xor r8d, r8d
    mov r9, rdi
    call SHGetKnownFolderPath
    mov rdx, qword ptr [rdi]
    mov rcx, r14
    mov r8d, 260
    call qword ptr [rip + __imp_StrCpyNW]
    mov rcx, qword ptr [rdi]
    call qword ptr [rip + __imp_CoTaskMemFree]
    mov qword ptr [rsp + 40], rbx
    mov dword ptr [rsp + 32], 256
    lea rdi, [rip + textUniversalRecorder]
    lea rdx, [rip + textMonitor]
    lea r14, [rip + textEmpty]
    lea r9, [rip + monitorPath]
    mov r15, qword ptr [rip + __imp_GetPrivateProfileStringW]
    mov rcx, rdi
    mov r8, r14
    call r15
    mov qword ptr [rsp + 40], rbx
    mov dword ptr [rsp + 32], 260
    lea rdx, [rip + textOutputfolder]
    lea r9, [rsp + 240]
    mov rcx, rdi
    mov r8, r14
    call r15
    test eax, eax
    je .LWinMain_9
    lea rcx, [rip + gConfig]
    lea rdx, [rsp + 240]
    call qword ptr [rip + __imp_StrCpyW]
.LWinMain_9:
    movzx eax, word ptr [rip + maxVideoHeight]
    mov r8d, dword ptr [rip + maxVideoWidth]
    shl r8d, 16
    or r8d, eax
    lea rcx, [rip + textUniversalRecorder]
    lea rdx, [rip + textVideosize]
    lea r9, [rip + gConfigPath]
    call qword ptr [rip + __imp_GetPrivateProfileIntW]
    mov ecx, eax
    shr ecx, 16
    je .LWinMain_12
    and eax, 65535
    je .LWinMain_12
    mov dword ptr [rip + maxVideoWidth], ecx
    mov dword ptr [rip + maxVideoHeight], eax
.LWinMain_12:
    mov r8d, dword ptr [rip + maxVideoFPS]
    lea rdi, [rip + textUniversalRecorder]
    lea rdx, [rip + textVideofps]
    lea rbx, [rip + gConfigPath]
    mov r14, qword ptr [rip + __imp_GetPrivateProfileIntW]
    mov rcx, rdi
    mov r9, rbx
    call r14
    mov dword ptr [rip + maxVideoFPS], eax
    mov r8d, dword ptr [rip + recordingShortcut]
    lea rdx, [rip + textShortcutmonitor]
    mov rcx, rdi
    mov r9, rbx
    call r14
    mov dword ptr [rip + recordingShortcut], eax
    call ScreenCapture_Create
    call Encoder_Init
    lea rcx, [rip + gTickFreq]
    call qword ptr [rip + __imp_QueryPerformanceFrequency]
    lea rdi, [rsp + 240]
    and qword ptr [rdi], 0
    mov rax, qword ptr [rip + __imp_DefWindowProcW]
    mov qword ptr [rdi + 8], rax
    and qword ptr [rdi + 16], 0
    mov qword ptr [rdi + 24], rsi
    xorps xmm6, xmm6
    movups xmmword ptr [rdi + 32], xmm6
    mov ecx, 2892783
    call qword ptr [rip + __imp_CreateSolidBrush]
    mov qword ptr [rdi + 48], rax
    and qword ptr [rdi + 56], 0
    lea rax, [rip + textUniversalrecorderdot]
    mov qword ptr [rdi + 64], rax
    mov rcx, rdi
    call qword ptr [rip + __imp_RegisterClassW]
    mov rax, qword ptr [rdi + 24]
    mov rdx, qword ptr [rdi + 64]
    mov qword ptr [rsp + 80], rax
    movups xmmword ptr [rsp + 64], xmm6
    mov eax, 14
    and qword ptr [rsp + 88], 0
    mov dword ptr [rsp + 56], eax
    and dword ptr [rsp + 40], 0
    mov dword ptr [rsp + 48], eax
    and dword ptr [rsp + 32], 0
    mov ecx, 134217896
    xor r8d, r8d
    mov r9d, -2013265920
    call qword ptr [rip + __imp_CreateWindowExW]
    mov qword ptr [rip + gDot], rax
    test rax, rax
    je .LWinMain_15
    xor ecx, ecx
    xor edx, edx
    mov r8d, 14
    mov r9d, 14
    call qword ptr [rip + __imp_CreateEllipticRgn]
    mov rcx, qword ptr [rip + gDot]
    mov rdx, rax
    xor r8d, r8d
    call qword ptr [rip + __imp_SetWindowRgn]
    test eax, eax
    je .LWinMain_15
    mov rcx, qword ptr [rip + gDot]
    mov edx, 17
    call qword ptr [rip + __imp_SetWindowDisplayAffinity]
    test eax, eax
    jne .LWinMain_17
.LWinMain_15:
    lea rdx, [rip + textCouldNotHideTheRecordingIndicatorFrom]
    lea r8, [rip + textUniversalRecorder]
    xor ecx, ecx
    mov r9d, 16
    call qword ptr [rip + __imp_MessageBoxW]
.LWinMain_16:
    mov ecx, 1
    call qword ptr [rip + __imp_ExitProcess]
.LWinMain_1:
    mov rcx, rax
    mov edx, 1025
    xor r8d, r8d
    xor r9d, r9d
    call qword ptr [rip + __imp_PostMessageW]
.LWinMain_6:
    xor ecx, ecx
    call qword ptr [rip + __imp_ExitProcess]
.LWinMain_5:
    lea rdx, [rip + textUniversalRecorderRequiresWindows10Version2004]
    lea r8, [rip + textUniversalRecorder]
    xor ecx, ecx
    mov r9d, 48
    call qword ptr [rip + __imp_MessageBoxW]
    jmp .LWinMain_6
.LWinMain_17:
    movabs rax, 274877906952
    lea rcx, [rsp + 104]
    mov qword ptr [rcx], rax
    call qword ptr [rip + __imp_InitCommonControlsEx]
    mov rsi, qword ptr [rip + __imp_GetSystemMetrics]
    mov ecx, 11
    call rsi
    mov ecx, eax
    mov edx, 16763414
    call CreateCircleIcon
    mov qword ptr [rip + gIdleIcon], rax
    mov ecx, 11
    call rsi
    mov ecx, eax
    mov edx, 15672108
    call CreateCircleIcon
    mov qword ptr [rip + gActiveIcon], rax
    cmp qword ptr [rip + gIdleIcon], 0
    setne cl
    test rax, rax
    setne al
    test cl, al
    je .LWinMain_16
    lea rcx, [rip + textTaskbarcreated]
    call qword ptr [rip + __imp_RegisterWindowMessageW]
    mov dword ptr [rip + WM_TASKBARCREATED], eax
    lea rsi, [rsp + 112]
    mov rcx, rsi
    call qword ptr [rip + __imp_RegisterClassExW]
    mov rax, qword ptr [rsi + 24]
    mov rdx, qword ptr [rsi + 64]
    mov qword ptr [rsp + 80], rax
    xorps xmm0, xmm0
    movups xmmword ptr [rsp + 64], xmm0
    mov eax, -2147483648
    mov dword ptr [rsp + 56], eax
    mov dword ptr [rsp + 48], eax
    mov dword ptr [rsp + 40], eax
    mov dword ptr [rsp + 32], eax
    and qword ptr [rsp + 88], 0
    lea r8, [rip + textUniversalRecorder]
    xor ecx, ecx
    mov r9d, -2147483648
    call qword ptr [rip + __imp_CreateWindowExW]
    mov qword ptr [rip + gWindow], rax
    test rax, rax
    je .LWinMain_6
    mov ecx, dword ptr [rip + recordingShortcut]
    call RegisterShortcut
    test eax, eax
    jne .LWinMain_21
    lea rdx, [rip + textTheRecordingShortcutIsAlreadyInUse]
    lea r8, [rip + textUniversalRecorder]
    xor ecx, ecx
    mov r9d, 48
    call qword ptr [rip + __imp_MessageBoxW]
.LWinMain_21:
    lea rsi, [rsp + 192]
    mov rdi, qword ptr [rip + __imp_GetMessageW]
    mov rbx, qword ptr [rip + __imp_TranslateMessage]
    mov r14, qword ptr [rip + __imp_DispatchMessageW]
.LWinMain_22:
    mov rcx, rsi
    xor edx, edx
    xor r8d, r8d
    xor r9d, r9d
    call rdi
    test eax, eax
    je .LWinMain_6
    mov rcx, rsi
    call rbx
    mov rcx, rsi
    call r14
    jmp .LWinMain_22
    .seh_endproc

WindowProc:
    .seh_proc WindowProc
    push rsi
    .seh_pushreg rsi
    push rdi
    .seh_pushreg rdi
    push rbp
    .seh_pushreg rbp
    push rbx
    .seh_pushreg rbx
    sub rsp, 1048
    .seh_stackalloc 1048
    .seh_endprologue
    mov rsi, rcx
    mov rax, qword ptr [rip + __security_cookie]
    xor rax, rsp
    mov qword ptr [rsp + 1040], rax
    cmp edx, 1
    je .LWindowProc_80
    mov ebp, edx
    cmp edx, 2
    je .LWindowProc_15
    mov rdi, r8
    cmp ebp, 22
    je .LWindowProc_14
    cmp ebp, 123
    je .LWindowProc_30
    cmp ebp, 126
    je .LWindowProc_12
    mov rbx, r9
    cmp ebp, 273
    je .LWindowProc_41
    cmp ebp, 275
    je .LWindowProc_18
    cmp ebp, 1028
    je .LWindowProc_28
    cmp ebp, 786
    je .LWindowProc_39
    cmp ebp, 1026
    je .LWindowProc_26
    cmp ebp, 1027
    je .LWindowProc_78
    cmp ebp, 537
    jne .LWindowProc_76
.LWindowProc_12:
    and qword ptr [rip + videoMonitor], 0
    cmp qword ptr [rip + gMenu], 0
    je .LWindowProc_81
    call qword ptr [rip + __imp_EndMenu]
    jmp .LWindowProc_81
.LWindowProc_39:
    cmp rdi, 2
    jne .LWindowProc_81
    mov edi, 10
    xor ebx, ebx
.LWindowProc_41:
    cmp byte ptr [rip + gDialogOpen], 0
    jne .LWindowProc_81
    test byte ptr [rip + gRecordingStarted], 1
    jne .LWindowProc_81
    cmp rdi, 10
    jne .LWindowProc_50
    cmp qword ptr [rip + gMenu], 0
    je .LWindowProc_46
    call qword ptr [rip + __imp_EndMenu]
.LWindowProc_46:
    mov byte ptr [rip + gRecordingStarted], 1
    cmp byte ptr [rip + gRecording], 1
    jne .LWindowProc_48
    call StopRecording
    jmp .LWindowProc_49
.LWindowProc_18:
    cmp byte ptr [rip + gRecording], 1
    jne .LWindowProc_81
    cmp rdi, 2
    je .LWindowProc_22
    cmp rdi, 1
    jne .LWindowProc_81
    xor ecx, ecx
    call EncodeCapturedAudio
    jmp .LWindowProc_81
.LWindowProc_26:
    cmp byte ptr [rip + gRecording], 1
    jne .LWindowProc_81
    call StopRecording
    jmp .LWindowProc_81
.LWindowProc_80:
    mov rcx, rsi
    xor edx, edx
    call SetTrayIcon
    jmp .LWindowProc_81
.LWindowProc_28:
    cmp bx, 517
    je .LWindowProc_30
    movzx eax, bx
    cmp eax, 123
    jne .LWindowProc_81
.LWindowProc_30:
    cmp byte ptr [rip + gRecordingStarted], 0
    jne .LWindowProc_81
    test byte ptr [rip + gDialogOpen], 1
    jne .LWindowProc_81
    cmp qword ptr [rip + gMenu], 0
    jne .LWindowProc_81
    lea rdi, [rsp + 64]
    mov rcx, rdi
    call qword ptr [rip + __imp_GetCursorPos]
    mov rcx, qword ptr [rdi]
    mov edx, 2
    call qword ptr [rip + __imp_MonitorFromPoint]
    mov rdi, rax
    call qword ptr [rip + __imp_CreatePopupMenu]
    mov rcx, rax
    mov qword ptr [rip + gMenu], rax
    cmp qword ptr [rip + gStarted], 0
    je .LWindowProc_35
    lea r9, [rip + textEmpty]
    mov r8d, 14
    mov edx, 1
    call qword ptr [rip + __imp_AppendMenuW]
    call UpdateDuration
    mov rcx, qword ptr [rip + gMenu]
.LWindowProc_35:
    lea rax, [rip + textStopRecording]
    lea r9, [rip + textStartRecording]
    cmp byte ptr [rip + gRecording], 0
    cmovne r9, rax
    mov rbx, qword ptr [rip + __imp_AppendMenuW]
    mov r8d, 10
    xor edx, edx
    call rbx
    mov rcx, qword ptr [rip + gMenu]
    mov edx, 2048
    xor r8d, r8d
    xor r9d, r9d
    call rbx
    call RefreshMonitors
    mov rcx, qword ptr [rip + gMenu]
    call MonitorMenu
    cmp byte ptr [rip + gRecording], 0
    mov rcx, rdi
    je .LWindowProc_37
    mov rcx, qword ptr [rip + gRecordingMonitor]
.LWindowProc_37:
    call SelectedMonitor
    mov rcx, qword ptr [rip + gMenu]
    mov rdx, rax
    call VideoMenus
    mov rcx, qword ptr [rip + gMenu]
    lea r9, [rip + textChooseRecordingsFolder]
    mov r8d, 11
    xor edx, edx
    call rbx
    mov rcx, qword ptr [rip + gMenu]
    lea r9, [rip + textSetKeyboardShortcut]
    mov r8d, 12
    xor edx, edx
    call rbx
    mov rcx, qword ptr [rip + gMenu]
    lea r9, [rip + textExit]
    mov r8d, 13
    xor edx, edx
    call rbx
    mov rcx, rsi
    call qword ptr [rip + __imp_SetForegroundWindow]
    mov r8d, dword ptr [rsp + 64]
    mov r9d, dword ptr [rsp + 68]
    mov rcx, qword ptr [rip + gMenu]
    and qword ptr [rsp + 48], 0
    mov qword ptr [rsp + 40], rsi
    and dword ptr [rsp + 32], 0
    mov edx, 386
    call qword ptr [rip + __imp_TrackPopupMenu]
    mov ebx, eax
    mov rcx, qword ptr [rip + gMenu]
    call qword ptr [rip + __imp_DestroyMenu]
    and qword ptr [rip + gMenu], 0
    test ebx, ebx
    je .LWindowProc_81
    mov r8d, ebx
    mov rcx, rsi
    mov edx, 273
    mov r9, rdi
    call qword ptr [rip + __imp_SendMessageW]
    jmp .LWindowProc_81
.LWindowProc_14:
    test rdi, rdi
    je .LWindowProc_81
.LWindowProc_15:
    cmp byte ptr [rip + gRecording], 1
    jne .LWindowProc_17
    call StopRecording
.LWindowProc_17:
    lea rdx, [rsp + 64]
    mov ecx, 976
    xor eax, eax
    mov rdi, rdx
    rep stosb es:[rdi], al
    mov dword ptr [rdx], 976
    mov qword ptr [rdx + 8], rsi
    mov ecx, 2
    call qword ptr [rip + __imp_Shell_NotifyIconW]
    mov rcx, qword ptr [rip + gIdleIcon]
    mov rsi, qword ptr [rip + __imp_DestroyIcon]
    call rsi
    mov rcx, qword ptr [rip + gActiveIcon]
    call rsi
    xor ecx, ecx
    call qword ptr [rip + __imp_PostQuitMessage]
    jmp .LWindowProc_81
.LWindowProc_76:
    cmp ebp, dword ptr [rip + WM_TASKBARCREATED]
    jne .LWindowProc_79
    mov rcx, rsi
    xor edx, edx
    call SetTrayIcon
    cmp byte ptr [rip + gRecording], 1
    je .LWindowProc_78
    jmp .LWindowProc_81
.LWindowProc_79:
    mov rcx, qword ptr [rsp + 1040]
    xor rcx, rsp
    call __security_check_cookie
    mov rcx, rsi
    mov edx, ebp
    mov r8, rdi
    mov r9, rbx
    add rsp, 1048
    pop rbx
    pop rbp
    pop rdi
    pop rsi
    rex64 jmp qword ptr [rip + __imp_DefWindowProcW]
.LWindowProc_50:
    lea rax, [rdi - 11]
    cmp rax, 1
    ja .LWindowProc_55
    mov byte ptr [rip + gDialogOpen], 1
    cmp rdi, 11
    jne .LWindowProc_53
    mov rcx, rsi
    call ChooseFolder
    jmp .LWindowProc_54
.LWindowProc_48:
    mov rcx, rbx
    call CaptureMonitor
.LWindowProc_49:
    mov byte ptr [rip + gRecordingStarted], 0
    jmp .LWindowProc_81
.LWindowProc_55:
    cmp rdi, 13
    jne .LWindowProc_57
    mov rcx, rsi
    call qword ptr [rip + __imp_DestroyWindow]
    jmp .LWindowProc_81
.LWindowProc_22:
    lea rsi, [rsp + 64]
    mov rcx, rsi
    call qword ptr [rip + __imp_QueryPerformanceCounter]
    mov r8, qword ptr [rip + gTickFreq]
    mov rcx, qword ptr [rsi]
    mov rax, rcx
    sub rax, qword ptr [rip + gEncoder+496]
    cmp rax, r8
    jl .LWindowProc_24
    mov qword ptr [rip + gEncoder+496], rcx
    sub rcx, qword ptr [rip + gEncoder+24]
    mov edx, 10000000
    xor r9d, r9d
    call MFllMulDiv
    mov rcx, qword ptr [rip + gEncoder+64]
    mov r9, qword ptr [rcx]
    mov edx, dword ptr [rip + gEncoder+72]
    mov r8, rax
    call qword ptr [r9 + 56]  # IMFSinkWriter_SendStreamTick
    mov dword ptr [rip + gEncoder+488], 1
.LWindowProc_24:
    call qword ptr [rip + __imp_GetTickCount64]
    sub rax, qword ptr [rip + gStarted]
    mov ecx, 1000
    xor edx, edx
    div rcx
    cmp dword ptr [rip + gSeconds], eax
    je .LWindowProc_81
    mov dword ptr [rip + gSeconds], eax
.LWindowProc_78:
    call UpdateDuration
.LWindowProc_81:
    mov rcx, qword ptr [rsp + 1040]
    xor rcx, rsp
    call __security_check_cookie
    xor eax, eax
    add rsp, 1048
    pop rbx
    pop rbp
    pop rdi
    pop rsi
    ret
.LWindowProc_53:
    xor ecx, ecx
    call qword ptr [rip + __imp_GetModuleHandleW]
    and qword ptr [rsp + 32], 0
    lea r9, [rip + ShortcutProc]
    mov edx, 3
    mov rcx, rax
    mov r8, rsi
    call qword ptr [rip + __imp_DialogBoxParamW]
.LWindowProc_54:
    mov byte ptr [rip + gDialogOpen], 0
    jmp .LWindowProc_81
.LWindowProc_57:
    cmp rdi, 30000
    setb dl
    mov al, byte ptr [rip + gRecording]
    or dl, al
    mov rcx, qword ptr [rip + gMonitors]
    test rcx, rcx
    sete r8b
    or r8b, dl
    test r8b, 1
    jne .LWindowProc_65
    lea rdx, [rdi - 30000]
    mov r8d, dword ptr [rcx]
    cmp rdx, r8
    jbe .LWindowProc_59
.LWindowProc_65:
    cmp rdi, 100
    setb cl
    or cl, al
    test cl, 1
    jne .LWindowProc_81
    cmp qword ptr [rip + videoMonitor], 0
    je .LWindowProc_81
    lea rcx, [rsp + 64]
    and dword ptr [rcx], 0
    call SelectedVideoMode
    test rax, rax
    je .LWindowProc_81
    cmp rdi, 1000
    jb .LWindowProc_72
    add rdi, -1000
    mov rcx, qword ptr [rip + videoSizes]
    mov eax, dword ptr [rcx]
    cmp rdi, rax
    jae .LWindowProc_81
    mov edx, edi
    call qword ptr [rip + __imp_DSA_GetItemPtr]
    mov ecx, dword ptr [rax + 8]
    mov edx, dword ptr [rsp + 64]
    bt ecx, edx
    jae .LWindowProc_81
    mov ecx, dword ptr [rax]
    mov dword ptr [rip + maxVideoWidth], ecx
    mov ecx, dword ptr [rax + 4]
    mov dword ptr [rip + maxVideoHeight], ecx
    movzx ecx, cx
    mov edx, dword ptr [rax]
    shl edx, 16
    or edx, ecx
    lea rcx, [rip + textVideosize]
    jmp .LWindowProc_75
.LWindowProc_59:
    cmp rdi, 30000
    jne .LWindowProc_61
    xor eax, eax
    jmp .LWindowProc_62
.LWindowProc_61:
    add edi, -30001
    mov edx, edi
    call qword ptr [rip + __imp_DSA_GetItemPtr]
.LWindowProc_62:
    lea rcx, [rax + 8]
    test rax, rax
    lea rdx, [rip + textEmpty]
    cmovne rdx, rcx
    lea rsi, [rip + monitorPath]
    mov rcx, rsi
    call qword ptr [rip + __imp_StrCpyW]
    lea rcx, [rip + textUniversalRecorder]
    lea rdx, [rip + textMonitor]
    lea r9, [rip + gConfigPath]
    mov r8, rsi
    call qword ptr [rip + __imp_WritePrivateProfileStringW]
    jmp .LWindowProc_63
.LWindowProc_72:
    cmp rdi, 123
    ja .LWindowProc_81
    lea rcx, [rdi - 100]
    mov eax, dword ptr [rax + 8]
    bt eax, ecx
    jae .LWindowProc_81
    lea rax, [rip + gFps]
    mov edx, dword ptr [rax + 4*rdi - 400]
    mov dword ptr [rip + maxVideoFPS], edx
    lea rcx, [rip + textVideofps]
.LWindowProc_75:
    call Config__WriteInt
.LWindowProc_63:
    test eax, eax
    jne .LWindowProc_81
    lea rcx, [rip + textThisSettingCouldNotBeSavedIt]
    lea rdx, [rip + textUniversalRecorder]
    mov r8d, 2
    call ShowNotification
    jmp .LWindowProc_81
    .seh_endproc

    .section .rdata,"dr"
    .p2align 4, 0x0
__xmm@80000000000000008000000000000000:
    .quad 0x8000000000000000
    .quad 0x8000000000000000
    .p2align 3, 0x0
__real@3fdb333333333333:
    .quad 0x3fdb333333333333
    .p2align 3, 0x0
__real@3fe0000000000000:
    .quad 0x3fe0000000000000
    .p2align 4, 0x0
__xmm@00000000000000004530000043300000:
    .long 1127219200
    .long 1160773632
    .long 0
    .long 0
    .p2align 4, 0x0
__xmm@45300000000000004330000000000000:
    .quad 0x4330000000000000
    .quad 0x4530000000000000
    .p2align 3, 0x0
__real@3ff0000000000000:
    .quad 0x3ff0000000000000
    .p2align 3, 0x0
__real@406fe00000000000:
    .quad 0x406fe00000000000
    .text
CreateCircleIcon:
    .seh_proc CreateCircleIcon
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
    movapd xmmword ptr [rsp + 112], xmm9
    .seh_savexmm xmm9, 112
    movapd xmmword ptr [rsp + 96], xmm8
    .seh_savexmm xmm8, 96
    movapd xmmword ptr [rsp + 80], xmm7
    .seh_savexmm xmm7, 80
    movapd xmmword ptr [rsp + 64], xmm6
    .seh_savexmm xmm6, 64
    .seh_endprologue
    mov esi, ecx
    lea eax, [rsi - 257]
    cmp eax, -256
    jb .LCreateCircleIcon_10
    mov edi, edx
    lea r15d, [rsi + 15]
    shr r15d, 3
    and r15d, 126
    mov r14d, esi
    lea rdx, [r15 + 4*r14]
    mov rcx, r14
    call calloc
    test rax, rax
    je .LCreateCircleIcon_10
    mov rbx, rax
    mov eax, esi
    imul eax, eax
    lea r12, [rbx + 4*rax]
    cvtsi2sd xmm0, esi
    movapd xmm1, xmmword ptr [rip + __xmm@80000000000000008000000000000000]
    xorpd xmm1, xmm0
    mulsd xmm0, qword ptr [rip + __real@3fdb333333333333]
    addsd xmm0, qword ptr [rip + __real@3fe0000000000000]
    lea rax, [4*r14]
    xor edx, edx
    movq xmm2, qword ptr [rip + __xmm@00000000000000004530000043300000]
    movapd xmm3, xmmword ptr [rip + __xmm@45300000000000004330000000000000]
    movsd xmm4, qword ptr [rip + __real@3fe0000000000000]
    mulsd xmm1, xmm4
    movsd xmm5, qword ptr [rip + __real@3ff0000000000000]
    movsd xmm6, qword ptr [rip + __real@406fe00000000000]
    mov r8d, 255
    mov r9, rbx
.LCreateCircleIcon_3:
    cmp rdx, r14
    je .LCreateCircleIcon_12
    movq xmm8, rdx
    punpckldq xmm8, xmm2
    subpd xmm8, xmm3
    movapd xmm7, xmm8
    unpckhpd xmm7, xmm8
    addsd xmm7, xmm8
    addsd xmm7, xmm4
    addsd xmm7, xmm1
    mulsd xmm7, xmm7
    mov r10d, r15d
    imul r10d, edx
    xor r11d, r11d
.LCreateCircleIcon_5:
    cmp r14, r11
    je .LCreateCircleIcon_6
    cvtsi2sd xmm8, r11d
    addsd xmm8, xmm4
    addsd xmm8, xmm1
    mulsd xmm8, xmm8
    addsd xmm8, xmm7
    sqrtsd xmm8, xmm8
    movapd xmm9, xmm0
    subsd xmm9, xmm8
    xorpd xmm8, xmm8
    maxsd xmm8, xmm9
    ucomisd xmm8, xmm5
    mulsd xmm8, xmm6
    addsd xmm8, xmm4
    cvttsd2si r13, xmm8
    cmova r13d, r8d
    test r13d, r13d
    jne .LCreateCircleIcon_9
    mov ecx, r11d
    and cl, 7
    mov ebp, 128
    shr ebp, cl
    mov ecx, r11d
    shr ecx, 3
    add ecx, r10d
    or byte ptr [r12 + rcx], bpl
.LCreateCircleIcon_9:
    mov ecx, r13d
    shl ecx, 24
    or ecx, edi
    test r13d, r13d
    cmove ecx, r13d
    mov dword ptr [r9 + 4*r11], ecx
    inc r11
    jmp .LCreateCircleIcon_5
.LCreateCircleIcon_6:
    inc rdx
    add r9, rax
    jmp .LCreateCircleIcon_3
.LCreateCircleIcon_10:
    xor eax, eax
    jmp .LCreateCircleIcon_11
.LCreateCircleIcon_12:
    xor ecx, ecx
    call qword ptr [rip + __imp_GetModuleHandleW]
    mov qword ptr [rsp + 48], rbx
    mov qword ptr [rsp + 40], r12
    mov byte ptr [rsp + 32], 32
    mov rcx, rax
    mov edx, esi
    mov r8d, esi
    mov r9b, 1
    call qword ptr [rip + __imp_CreateIcon]
    mov rsi, rax
    mov rcx, rbx
    call free
    mov rax, rsi
.LCreateCircleIcon_11:
    movaps xmm6, xmmword ptr [rsp + 64]
    movaps xmm7, xmmword ptr [rsp + 80]
    movaps xmm8, xmmword ptr [rsp + 96]
    movaps xmm9, xmmword ptr [rsp + 112]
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

RegisterShortcut:
    mov r9d, ecx
    and r9d, 16777215
    shr ecx, 24
    lea r8d, [rcx + 16384]
    mov rcx, qword ptr [rip + gWindow]
    mov edx, 2
    rex64 jmp qword ptr [rip + __imp_RegisterHotKey]

    .globl UniversalRecorderEntry
UniversalRecorderEntry:
    .seh_proc UniversalRecorderEntry
    sub rsp, 40
    .seh_stackalloc 40
    .seh_endprologue
    call __security_init_cookie
    xor ecx, ecx
    call qword ptr [rip + __imp_GetModuleHandleW]
    call WinMain
    int3
    .seh_endproc

SetTrayIcon:
    .seh_proc SetTrayIcon
    push r14
    .seh_pushreg r14
    push rsi
    .seh_pushreg rsi
    push rdi
    .seh_pushreg rdi
    push rbx
    .seh_pushreg rbx
    sub rsp, 1016
    .seh_stackalloc 1016
    .seh_endprologue
    mov esi, edx
    mov r14, rcx
    mov rax, qword ptr [rip + __security_cookie]
    xor rax, rsp
    mov qword ptr [rsp + 1008], rax
    lea rbx, [rsp + 32]
    mov ecx, 976
    xor eax, eax
    mov rdi, rbx
    rep stosb es:[rdi], al
    mov dword ptr [rbx], 976
    mov qword ptr [rbx + 8], r14
    lea rax, [rip + gActiveIcon]
    cmp byte ptr [rip + gRecording], 0
    lea rcx, [rip + gIdleIcon]
    cmovne rcx, rax
    movabs rax, 4415226380295
    mov qword ptr [rbx + 20], rax
    mov rax, qword ptr [rcx]
    mov qword ptr [rbx + 32], rax
    lea rdi, [rsp + 72]
    lea rdx, [rip + textUniversalRecorder]
    mov rcx, rdi
    mov r8d, 128
    call qword ptr [rip + __imp_StrCpyNW]
    mov r9, qword ptr [rdi - 8]
    mov rcx, r14
    mov edx, 128
    xor r8d, r8d
    call qword ptr [rip + __imp_SendMessageW]
    mov ecx, esi
    mov rdx, rbx
    call qword ptr [rip + __imp_Shell_NotifyIconW]
    mov rcx, qword ptr [rsp + 1008]
    xor rcx, rsp
    call __security_check_cookie
    nop
    add rsp, 1016
    pop rbx
    pop rdi
    pop rsi
    pop r14
    ret
    .seh_endproc

StopRecording:
    .seh_proc StopRecording
    sub rsp, 40
    .seh_stackalloc 40
    .seh_endprologue
    mov byte ptr [rip + gRecording], 0
    mov rcx, qword ptr [rip + gWindow]
    mov edx, 1
    call SetTrayIcon
    mov rcx, qword ptr [rip + gDot]
    xor edx, edx
    call qword ptr [rip + __imp_ShowWindow]
    call qword ptr [rip + __imp_GetTickCount64]
    sub rax, qword ptr [rip + gStarted]
    mov ecx, 1000
    xor edx, edx
    div rcx
    mov dword ptr [rip + gSeconds], eax
    mov ecx, dword ptr [rip + gRecordingState]
    call qword ptr [rip + __imp_SetThreadExecutionState]
    mov rcx, qword ptr [rip + gWindow]
    mov edx, 1
    call qword ptr [rip + __imp_KillTimer]
    cmp dword ptr [rip + gHasPlayback], 0
    je .LStopRecording_2
    mov rcx, qword ptr [rip + gAudio]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 88]  # IAudioClient_Stop
.LStopRecording_2:
    mov ecx, 1
    call EncodeCapturedAudio
    cmp dword ptr [rip + gHasPlayback], 0
    je .LStopRecording_4
    call AudioCapture_Stop
.LStopRecording_4:
    mov rcx, qword ptr [rip + gWindow]
    mov edx, 2
    call qword ptr [rip + __imp_KillTimer]
    lea rcx, [rip + gCapture]
    call ScreenCapture_Stop
    call Encoder_Stop
    test eax, eax
    jns .LStopRecording_6
    lea rcx, [rip + textWindowsCouldNotFinishWritingTheMp4]
    lea rdx, [rip + textUniversalRecorder]
    mov r8d, 3
    call ShowNotification
.LStopRecording_6:
    call Microphone_Stop
    lea rcx, [rip + textUniversalRecorder]
    add rsp, 40
    jmp UpdateTrayTitle
    .seh_endproc

UpdateDuration:
    .seh_proc UpdateDuration
    push rsi
    .seh_pushreg rsi
    sub rsp, 272
    .seh_stackalloc 272
    .seh_endprologue
    mov rax, qword ptr [rip + __security_cookie]
    xor rax, rsp
    mov qword ptr [rsp + 264], rax
    cmp byte ptr [rip + gRecording], 1
    jne .LUpdateDuration_2
    call qword ptr [rip + __imp_GetTickCount64]
    sub rax, qword ptr [rip + gStarted]
    mov ecx, 1000
    xor edx, edx
    div rcx
    mov rcx, rax
    lea rax, [rip + textRecording]
    cmp byte ptr [rip + gRecording], 0
    lea r9, [rip + textLastRecording]
    cmovne r9, rax
    jmp .LUpdateDuration_3
.LUpdateDuration_2:
    lea r9, [rip + textLastRecording]
    mov ecx, dword ptr [rip + gSeconds]
.LUpdateDuration_3:
    mov r10d, 60
    mov eax, ecx
    xor edx, edx
    div r10d
    mov r8d, edx
    xor edx, edx
    div r10d
    mov r10d, edx
    mov r11d, 3600
    mov eax, ecx
    xor edx, edx
    div r11d
    mov dword ptr [rsp + 48], r8d
    mov dword ptr [rsp + 40], r10d
    mov dword ptr [rsp + 32], eax
    lea r8, [rip + textLs02u02u02u]
    lea rsi, [rsp + 64]
    mov edx, 96
    mov rcx, rsi
    call _snwprintf
    mov rcx, qword ptr [rip + gMenu]
    test rcx, rcx
    je .LUpdateDuration_5
    mov qword ptr [rsp + 32], rsi
    mov r9d, 14
    mov edx, 14
    mov r8d, 1
    call qword ptr [rip + __imp_ModifyMenuW]
.LUpdateDuration_5:
    lea rcx, [rsp + 64]
    call UpdateTrayTitle
    mov rcx, qword ptr [rsp + 264]
    xor rcx, rsp
    call __security_check_cookie
    nop
    add rsp, 272
    pop rsi
    ret
    .seh_endproc

CaptureMonitor:
    .seh_proc CaptureMonitor
    push rsi
    .seh_pushreg rsi
    push rdi
    .seh_pushreg rdi
    push rbx
    .seh_pushreg rbx
    sub rsp, 112
    .seh_stackalloc 112
    .seh_endprologue
    mov rsi, rcx
    mov rax, qword ptr [rip + __security_cookie]
    xor rax, rsp
    mov qword ptr [rsp + 104], rax
    test rcx, rcx
    jne .LCaptureMonitor_2
    lea rsi, [rsp + 56]
    mov rcx, rsi
    call qword ptr [rip + __imp_GetCursorPos]
    mov rcx, qword ptr [rsi]
    mov edx, 2
    call qword ptr [rip + __imp_MonitorFromPoint]
    mov rsi, rax
.LCaptureMonitor_2:
    and dword ptr [rsp + 100], 0
    call RefreshMonitors
    mov rcx, rsi
    call SelectedMonitor
    mov rdi, rax
    mov rcx, rax
    call LoadVideoModes
    test eax, eax
    je .LCaptureMonitor_4
    lea rcx, [rsp + 100]
    call SelectedVideoMode
    test rax, rax
    je .LCaptureMonitor_4
    mov rsi, rax
    mov rdi, qword ptr [rdi]
    xorps xmm0, xmm0
    lea rdx, [rsp + 56]
    movups xmmword ptr [rdx + 20], xmm0
    movups xmmword ptr [rdx + 4], xmm0
    and dword ptr [rdx + 36], 0
    mov dword ptr [rdx], 40
    mov rcx, rdi
    call qword ptr [rip + __imp_GetMonitorInfoW]
    test eax, eax
    je .LCaptureMonitor_11
    mov r8d, dword ptr [rsp + 68]
    mov eax, 14
    mov r9d, dword ptr [rsp + 64]
    add r9d, eax
    add r8d, -28
    mov rcx, qword ptr [rip + gDot]
    mov dword ptr [rsp + 40], eax
    mov dword ptr [rsp + 32], eax
    mov dword ptr [rsp + 48], 16
    mov rdx, -1
    call qword ptr [rip + __imp_SetWindowPos]
    call CreateDevice
    test rax, rax
    je .LCaptureMonitor_11
    mov rbx, rax
    mov rcx, rax
    mov rdx, rdi
    call ScreenCapture_CreateForMonitor
    test al, al
    je .LCaptureMonitor_9
    mov qword ptr [rip + gRecordingMonitor], rdi
    mov r8d, dword ptr [rsp + 100]
    mov rcx, rbx
    mov rdx, rsi
    call StartRecording
    jmp .LCaptureMonitor_11
.LCaptureMonitor_4:
    lea rcx, [rip + textNoSupportedH264FormatIsAvailable]
    lea rdx, [rip + textUniversalRecorder]
.LCaptureMonitor_5:
    mov r8d, 2
    call ShowNotification
.LCaptureMonitor_11:
    mov rcx, qword ptr [rsp + 104]
    xor rcx, rsp
    call __security_check_cookie
    nop
    add rsp, 112
    pop rbx
    pop rdi
    pop rsi
    ret
.LCaptureMonitor_9:
    mov rax, qword ptr [rbx]
    mov rcx, rbx
    call qword ptr [rax + 16]  # ID3D11Device_Release
    lea rcx, [rip + textCouldNotRecordTheSelectedMonitor]
    lea rdx, [rip + textError]
    jmp .LCaptureMonitor_5
    .seh_endproc

ChooseFolder:
    .seh_proc ChooseFolder
    push rsi
    .seh_pushreg rsi
    sub rsp, 80
    .seh_stackalloc 80
    .seh_endprologue
    mov rsi, rcx
    mov rax, qword ptr [rip + __security_cookie]
    xor rax, rsp
    mov qword ptr [rsp + 72], rax
    lea rax, [rsp + 64]
    mov qword ptr [rsp + 32], rax
    lea rcx, [rip + CLSID_FileOpenDialog]
    lea r9, [rip + IID_IFileDialog]
    xor edx, edx
    mov r8d, 1
    call qword ptr [rip + __imp_CoCreateInstance]
    test eax, eax
    js .LChooseFolder_13
    mov rcx, qword ptr [rsp + 64]
    mov rax, qword ptr [rcx]
    mov edx, 2144
    call qword ptr [rax + 72]  # IFileDialog_SetOptions
    mov rcx, qword ptr [rsp + 64]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + textRecordingsFolder]
    call qword ptr [rax + 136]  # IFileDialog_SetTitle
    lea rcx, [rip + gConfig]
    lea r8, [rip + IID_IShellItem]
    lea r9, [rsp + 56]
    xor edx, edx
    call qword ptr [rip + __imp_SHCreateItemFromParsingName]
    test eax, eax
    js .LChooseFolder_3
    mov rcx, qword ptr [rsp + 64]
    mov rax, qword ptr [rcx]
    mov rdx, qword ptr [rsp + 56]
    call qword ptr [rax + 96]  # IFileDialog_SetFolder
    mov rcx, qword ptr [rsp + 56]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # IShellItem_Release
.LChooseFolder_3:
    mov rcx, qword ptr [rsp + 64]
    mov rax, qword ptr [rcx]
    mov rdx, rsi
    call qword ptr [rax + 24]  # IFileDialog_Show
    test eax, eax
    js .LChooseFolder_12
    mov rcx, qword ptr [rsp + 64]
    mov rax, qword ptr [rcx]
    lea rdx, [rsp + 56]
    call qword ptr [rax + 160]  # IFileDialog_GetResult
    test eax, eax
    js .LChooseFolder_12
    mov rcx, qword ptr [rsp + 56]
    mov rax, qword ptr [rcx]
    lea r8, [rsp + 48]
    mov edx, -2147123200
    call qword ptr [rax + 40]  # IShellItem_GetDisplayName
    test eax, eax
    js .LChooseFolder_11
    mov rcx, qword ptr [rsp + 48]
    call qword ptr [rip + __imp_lstrlenW]
    cmp eax, 227
    jg .LChooseFolder_9
    mov r8, qword ptr [rsp + 48]
    lea rcx, [rip + textUniversalRecorder]
    lea rdx, [rip + textOutputfolder]
    lea r9, [rip + gConfigPath]
    call qword ptr [rip + __imp_WritePrivateProfileStringW]
    test eax, eax
    je .LChooseFolder_9
    mov rdx, qword ptr [rsp + 48]
    lea rcx, [rip + gConfig]
    call qword ptr [rip + __imp_StrCpyW]
    jmp .LChooseFolder_10
.LChooseFolder_9:
    lea rdx, [rip + textCouldNotSaveTheSelectedFolder]
    lea r8, [rip + textUniversalRecorder]
    mov rcx, rsi
    mov r9d, 48
    call qword ptr [rip + __imp_MessageBoxW]
.LChooseFolder_10:
    mov rcx, qword ptr [rsp + 48]
    call qword ptr [rip + __imp_CoTaskMemFree]
.LChooseFolder_11:
    mov rcx, qword ptr [rsp + 56]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # IShellItem_Release
.LChooseFolder_12:
    mov rcx, qword ptr [rsp + 64]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # IFileDialog_Release
.LChooseFolder_13:
    mov rcx, qword ptr [rsp + 72]
    xor rcx, rsp
    call __security_check_cookie
    nop
    add rsp, 80
    pop rsi
    ret
    .seh_endproc

ShortcutProc:
    .seh_proc ShortcutProc
    push rsi
    .seh_pushreg rsi
    push rdi
    .seh_pushreg rdi
    push rbx
    .seh_pushreg rbx
    sub rsp, 48
    .seh_stackalloc 48
    .seh_endprologue
    mov rsi, rcx
    cmp edx, 273
    je .LShortcutProc_3
    cmp edx, 272
    jne .LShortcutProc_7
    mov eax, dword ptr [rip + recordingShortcut]
    mov ecx, eax
    mov r9d, eax
    movzx edx, al
    shr eax, 24
    and eax, 2
    shr ecx, 26
    and ecx, 1
    or ecx, eax
    shr r9d, 22
    and r9d, 4
    or r9d, ecx
    shl r9d, 8
    or r9d, edx
    and qword ptr [rsp + 32], 0
    mov rcx, rsi
    mov edx, 101
    mov r8d, 1025
    call qword ptr [rip + __imp_SendDlgItemMessageW]
    jmp .LShortcutProc_6
.LShortcutProc_3:
    cmp r8w, 1
    je .LShortcutProc_9
    movzx eax, r8w
    cmp eax, 2
    jne .LShortcutProc_7
    mov edx, 2
    mov rcx, rsi
    call qword ptr [rip + __imp_EndDialog]
.LShortcutProc_6:
    mov edi, 1
    jmp .LShortcutProc_8
.LShortcutProc_7:
    xor edi, edi
.LShortcutProc_8:
    mov rax, rdi
    add rsp, 48
    pop rbx
    pop rdi
    pop rsi
    ret
.LShortcutProc_9:
    and qword ptr [rsp + 32], 0
    mov rcx, rsi
    mov edx, 101
    mov r8d, 1026
    xor r9d, r9d
    call qword ptr [rip + __imp_SendDlgItemMessageW]
    mov edi, 1
    test al, al
    je .LShortcutProc_8
    mov ecx, eax
    shr ecx, 8
    and ecx, 2
    mov edx, eax
    shr edx, 6
    and edx, 4
    or edx, ecx
    mov ebx, eax
    shr ebx, 10
    and ebx, 1
    or ebx, edx
    movzx eax, al
    shl ebx, 24
    or ebx, eax
    mov rcx, qword ptr [rip + gWindow]
    mov edx, 2
    call qword ptr [rip + __imp_UnregisterHotKey]
    mov ecx, ebx
    call RegisterShortcut
    test eax, eax
    je .LShortcutProc_14
    mov dword ptr [rip + recordingShortcut], ebx
    lea rcx, [rip + textShortcutmonitor]
    mov edx, ebx
    call Config__WriteInt
    test eax, eax
    jne .LShortcutProc_13
    lea rdx, [rip + textThisShortcutCouldNotBeSavedIt]
    lea r8, [rip + textUniversalRecorder]
    mov rcx, rsi
    mov r9d, 48
    call qword ptr [rip + __imp_MessageBoxW]
.LShortcutProc_13:
    mov edi, 1
    mov edx, 1
    mov rcx, rsi
    call qword ptr [rip + __imp_EndDialog]
    jmp .LShortcutProc_8
.LShortcutProc_14:
    mov ecx, dword ptr [rip + recordingShortcut]
    call RegisterShortcut
    lea rdx, [rip + textThatShortcutIsAlreadyInUseChoose]
    lea r8, [rip + textUniversalRecorder]
    mov rcx, rsi
    mov r9d, 48
    call qword ptr [rip + __imp_MessageBoxW]
    jmp .LShortcutProc_8
    .seh_endproc

ShowNotification:
    .seh_proc ShowNotification
    push r15
    .seh_pushreg r15
    push r14
    .seh_pushreg r14
    push rsi
    .seh_pushreg rsi
    push rdi
    .seh_pushreg rdi
    push rbx
    .seh_pushreg rbx
    sub rsp, 1024
    .seh_stackalloc 1024
    .seh_endprologue
    mov rsi, rdx
    mov r14, rcx
    mov rax, qword ptr [rip + __security_cookie]
    xor rax, rsp
    mov qword ptr [rsp + 1016], rax
    lea rbx, [rsp + 40]
    mov ecx, 976
    xor eax, eax
    mov rdi, rbx
    rep stosb es:[rdi], al
    mov dword ptr [rbx], 976
    mov rax, qword ptr [rip + gWindow]
    mov qword ptr [rbx + 8], rax
    mov dword ptr [rbx + 20], 20
    mov dword ptr [rbx + 948], r8d
    lea rcx, [rsp + 80]
    lea rdi, [rip + textUniversalRecorder]
    mov r15, qword ptr [rip + __imp_StrCpyNW]
    mov rdx, rdi
    mov r8d, 128
    call r15
    lea rcx, [rsp + 344]
    mov rdx, r14
    mov r8d, 256
    call r15
    test rsi, rsi
    cmove rsi, rdi
    lea rcx, [rsp + 860]
    mov rdx, rsi
    mov r8d, 64
    call r15
    mov ecx, 1
    mov rdx, rbx
    call qword ptr [rip + __imp_Shell_NotifyIconW]
    mov rcx, qword ptr [rsp + 1016]
    xor rcx, rsp
    call __security_check_cookie
    nop
    add rsp, 1024
    pop rbx
    pop rdi
    pop rsi
    pop r14
    pop r15
    ret
    .seh_endproc

Config__WriteInt:
    .seh_proc Config__WriteInt
    push rsi
    .seh_pushreg rsi
    push rdi
    .seh_pushreg rdi
    sub rsp, 168
    .seh_stackalloc 168
    .seh_endprologue
    mov r9d, edx
    mov rsi, rcx
    mov rax, qword ptr [rip + __security_cookie]
    xor rax, rsp
    mov qword ptr [rsp + 160], rax
    lea r8, [rip + textU]
    lea rdi, [rsp + 32]
    mov edx, 64
    mov rcx, rdi
    call _snwprintf
    lea rcx, [rip + textUniversalRecorder]
    lea r9, [rip + gConfigPath]
    mov rdx, rsi
    mov r8, rdi
    call qword ptr [rip + __imp_WritePrivateProfileStringW]
    mov esi, eax
    mov rcx, qword ptr [rsp + 160]
    xor rcx, rsp
    call __security_check_cookie
    mov eax, esi
    add rsp, 168
    pop rdi
    pop rsi
    ret
    .seh_endproc

UpdateTrayTitle:
    .seh_proc UpdateTrayTitle
    push rsi
    .seh_pushreg rsi
    push rdi
    .seh_pushreg rdi
    sub rsp, 1016
    .seh_stackalloc 1016
    .seh_endprologue
    mov rdx, rcx
    mov rax, qword ptr [rip + __security_cookie]
    xor rax, rsp
    mov qword ptr [rsp + 1008], rax
    lea rsi, [rsp + 32]
    mov ecx, 976
    xor eax, eax
    mov rdi, rsi
    rep stosb es:[rdi], al
    mov dword ptr [rsi], 976
    mov rax, qword ptr [rip + gWindow]
    mov qword ptr [rsi + 8], rax
    mov dword ptr [rsi + 20], 4
    lea rcx, [rsp + 72]
    mov r8d, 128
    call qword ptr [rip + __imp_StrCpyNW]
    mov ecx, 1
    mov rdx, rsi
    call qword ptr [rip + __imp_Shell_NotifyIconW]
    mov rcx, qword ptr [rsp + 1008]
    xor rcx, rsp
    call __security_check_cookie
    nop
    add rsp, 1016
    pop rdi
    pop rsi
    ret
    .seh_endproc

_snwprintf:
    .seh_proc _snwprintf
    sub rsp, 72
    .seh_stackalloc 72
    .seh_endprologue
    mov rax, r8
    mov r8, rdx
    mov rdx, rcx
    lea rcx, [rsp + 104]
    mov qword ptr [rcx], r9
    mov r9, qword ptr [rip + __security_cookie]
    xor r9, rsp
    mov qword ptr [rsp + 64], r9
    mov qword ptr [rsp + 56], rcx
    mov qword ptr [rsp + 40], rcx
    and qword ptr [rsp + 32], 0
    mov ecx, 1
    mov r9, rax
    call __stdio_common_vswprintf
    mov rcx, qword ptr [rsp + 64]
    xor rcx, rsp
    call __security_check_cookie
    nop
    add rsp, 72
    ret
    .seh_endproc

StartRecording:
    .seh_proc StartRecording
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
    sub rsp, 1768
    .seh_stackalloc 1768
    .seh_endprologue
    mov ebp, r8d
    mov r14, rdx
    mov rbx, rcx
    mov rax, qword ptr [rip + __security_cookie]
    xor rax, rsp
    mov qword ptr [rsp + 1760], rax
    lea rcx, [rsp + 144]
    call qword ptr [rip + __imp_GetLocalTime]
    lea rdx, [rip + gConfig]
    xor ecx, ecx
    xor r8d, r8d
    call qword ptr [rip + __imp_SHCreateDirectoryExW]
    test eax, eax
    je .LStartRecording_3
    cmp eax, 80
    je .LStartRecording_3
    cmp eax, 183
    jne .LStartRecording_6
.LStartRecording_3:
    movzx eax, word ptr [rsp + 158]
    movzx ecx, word ptr [rsp + 156]
    movzx edx, word ptr [rsp + 154]
    movzx r8d, word ptr [rsp + 152]
    movzx r10d, word ptr [rsp + 150]
    movzx r11d, word ptr [rsp + 146]
    movzx r9d, word ptr [rsp + 144]
    mov dword ptr [rsp + 72], eax
    mov dword ptr [rsp + 64], ecx
    mov dword ptr [rsp + 56], edx
    mov dword ptr [rsp + 48], r8d
    mov dword ptr [rsp + 40], r10d
    mov dword ptr [rsp + 32], r11d
    lea r8, [rip + text04u02u02u02u02u02u03u]
    lea rsi, [rsp + 1248]
    mov edx, 256
    mov rcx, rsi
    call _snwprintf
    lea rdi, [rip + gRecordingPath]
    lea rdx, [rip + gConfig]
    mov rcx, rdi
    call qword ptr [rip + __imp_StrCpyW]
    mov rcx, rdi
    mov rdx, rsi
    call qword ptr [rip + __imp_PathAppendW]
    test eax, eax
    je .LStartRecording_5
    lea rcx, [rip + gRecordingPath]
    call qword ptr [rip + __imp_PathFileExistsW]
    test eax, eax
    je .LStartRecording_7
.LStartRecording_5:
    lea rcx, [rip + textChooseADifferentFolderToSaveThe]
    lea rdx, [rip + textUniversalRecorder]
    mov r8d, 3
    jmp .LStartRecording_36
.LStartRecording_6:
    lea rcx, [rip + textCouldNotCreateTheRecordingsFolder]
    lea rdx, [rip + textCouldNotStartRecording]
    jmp .LStartRecording_35
.LStartRecording_7:
    mov ecx, ebp
    call VideoRate
    mov ecx, ebp
    lea rdx, [rip + gFps]
    mov ecx, dword ptr [rdx + 4*rcx]
    mov dword ptr [rip + gRecordingLimitFramerate], ecx
    lea rsi, [rip + gConfig]
    lea rdx, [rsp + 196]
    mov ecx, 1048
    mov rdi, rdx
    rep movsb es:[rdi], [rsi]
    mov rcx, qword ptr [r14]
    mov qword ptr [rdx + 1032], rcx
    mov ecx, dword ptr [r14 + 12]
    xor r8d, r8d
    bt ecx, ebp
    setb r8b
    movq xmm0, qword ptr [rip + gCapture+120]
    movq xmm1, qword ptr [rip + gCapture+112]
    psubd xmm0, xmm1
    movq qword ptr [rsp + 112], xmm0
    mov qword ptr [rsp + 120], rax
    and qword ptr [rsp + 128], 0
    mov dword ptr [rdx + 1048], r8d
    and word ptr [rsp + 96], 0
    lea rax, [rsp + 184]
    and qword ptr [rax], 0
    mov qword ptr [rsp + 136], rdx
    and qword ptr [rsp + 176], 0
    movups xmm0, xmmword ptr [rip + .L__const.Microphone_Start.format]
    and qword ptr [rsp + 168], 0
    movaps xmmword ptr [rsp + 80], xmm0
    and qword ptr [rsp + 160], 0
    mov qword ptr [rsp + 32], rax
    lea rcx, [rip + CLSID_MMDeviceEnumerator]
    lea r9, [rip + IID_IMMDeviceEnumerator]
    xor esi, esi
    xor edx, edx
    mov r8d, 23
    call qword ptr [rip + __imp_CoCreateInstance]
    test eax, eax
    js .LStartRecording_9
    mov rcx, qword ptr [rsp + 184]
    mov rax, qword ptr [rcx]
    lea r9, [rsp + 176]
    xor edx, edx
    xor r8d, r8d
    call qword ptr [rax + 32]  # IMMDeviceEnumerator_GetDefaultAudioEndpoint
    test eax, eax
    setns sil
.LStartRecording_9:
    mov rcx, qword ptr [rsp + 184]
    test rcx, rcx
    je .LStartRecording_11
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # IMMDeviceEnumerator_Release
.LStartRecording_11:
    mov rcx, qword ptr [rsp + 176]
    test sil, sil
    je .LStartRecording_13
    mov rax, qword ptr [rcx]
    lea rdx, [rsp + 168]
    mov qword ptr [rsp + 32], rdx
    lea rdx, [rip + IID_IAudioClient]
    mov r8d, 23
    xor r9d, r9d
    call qword ptr [rax + 24]  # IMMDevice_Activate
    test eax, eax
    setns sil
    mov rcx, qword ptr [rsp + 176]
    jmp .LStartRecording_14
.LStartRecording_13:
    xor esi, esi
.LStartRecording_14:
    test rcx, rcx
    je .LStartRecording_16
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # IMMDevice_Release
.LStartRecording_16:
    mov rcx, qword ptr [rsp + 168]
    test sil, sil
    je .LStartRecording_23
    mov rax, qword ptr [rcx]
    lea rdx, [rsp + 160]
    call qword ptr [rax + 64]  # IAudioClient_GetMixFormat
    mov rcx, qword ptr [rsp + 168]
    test eax, eax
    js .LStartRecording_23
    mov rax, qword ptr [rcx]
    mov rdx, qword ptr [rsp + 160]
    and qword ptr [rsp + 48], 0
    mov qword ptr [rsp + 40], rdx
    and qword ptr [rsp + 32], 0
    xor edx, edx
    mov r8d, 393216
    xor r9d, r9d
    call qword ptr [rax + 24]  # IAudioClient_Initialize
    mov rcx, qword ptr [rsp + 168]
    test eax, eax
    js .LStartRecording_23
    mov rax, qword ptr [rcx]
    lea rdx, [rip + IID_IAudioCaptureClient]
    lea r8, [rip + gAudio+8]
    call qword ptr [rax + 112]  # IAudioClient_GetService
    mov rcx, qword ptr [rsp + 168]
    test eax, eax
    js .LStartRecording_23
    mov qword ptr [rip + gAudio], rcx
    mov rax, qword ptr [rsp + 160]
    mov qword ptr [rip + gAudio+16], rax
    and qword ptr [rip + gAudio+32], 0
    mov word ptr [rip + gAudio+48], 257
    mov eax, dword ptr [rax + 8]
    dec eax
    bsr ecx, eax
    xor ecx, 31
    mov dl, 32
    sub dl, cl
    cmp eax, 65535
    movzx eax, dl
    mov ecx, 16
    cmovae ecx, eax
    mov eax, 1
    mov edi, 1
    shl edi, cl
    mov r8d, 2
    shl r8d, cl
    mov dword ptr [rsp + 32], eax
    and dword ptr [rsp + 48], 0
    and qword ptr [rsp + 40], 0
    xor ebp, ebp
    xor ecx, ecx
    xor edx, edx
    mov r9d, 270336
    call qword ptr [rip + __imp_VirtualAlloc2]
    mov r15, rax
    lea r14, [rax + rdi]
    mov rcx, rax
    mov rdx, rdi
    mov r8d, 32770
    call qword ptr [rip + __imp_VirtualFree]
    mov dword ptr [rsp + 32], edi
    and qword ptr [rsp + 40], 0
    mov esi, 4
    mov rcx, -1
    xor edx, edx
    mov r8d, 4
    xor r9d, r9d
    call qword ptr [rip + __imp_CreateFileMappingW]
    mov r12, rax
    mov dword ptr [rsp + 48], esi
    mov esi, 16384
    mov dword ptr [rsp + 40], esi
    mov qword ptr [rsp + 32], rdi
    and dword ptr [rsp + 64], 0
    and qword ptr [rsp + 56], 0
    mov r13, qword ptr [rip + __imp_MapViewOfFile3]
    mov rcx, rax
    xor edx, edx
    mov r8, r15
    xor r9d, r9d
    call r13
    mov r10, r13
    mov r13, rax
    mov eax, 4
    mov dword ptr [rsp + 48], eax
    mov dword ptr [rsp + 40], esi
    and dword ptr [rsp + 64], 0
    mov qword ptr [rsp + 32], rdi
    and qword ptr [rsp + 56], 0
    mov rcx, r12
    xor edx, edx
    mov r8, r14
    xor r9d, r9d
    call r10
    mov rcx, r12
    call qword ptr [rip + __imp_CloseHandle]
    mov rcx, r15
    xor edx, edx
    mov r8d, 32768
    mov rsi, qword ptr [rip + __imp_VirtualFree]
    call rsi
    mov rcx, r14
    xor edx, edx
    mov r8d, 32768
    call rsi
    mov qword ptr [rip + gAudio+72], r13
    mov dword ptr [rip + gAudio+80], edi
    and qword ptr [rip + gAudio+84], 0
    mov byte ptr [rip + gAudio+50], 0
    xor ecx, ecx
    xor edx, edx
    xor r8d, r8d
    xor r9d, r9d
    call qword ptr [rip + __imp_CreateEventW]
    mov qword ptr [rip + gAudio+56], rax
    and qword ptr [rsp + 40], 0
    and dword ptr [rsp + 32], 0
    lea r8, [rip + AudioCapture__Thread]
    xor ecx, ecx
    xor edx, edx
    lea r9, [rip + gAudio]
    call qword ptr [rip + __imp_CreateThread]
    mov qword ptr [rip + gAudio+64], rax
    mov rcx, qword ptr [rip + gAudio]
    mov rax, qword ptr [rcx]
    mov rdx, qword ptr [rip + gAudio+56]
    call qword ptr [rax + 104]  # IAudioClient_SetEventHandle
    test eax, eax
    js .LStartRecording_43
    mov rcx, qword ptr [rip + gAudio]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 80]  # IAudioClient_Start
    test eax, eax
    js .LStartRecording_43
    lea rsi, [rsp + 184]
    mov rcx, rsi
    call qword ptr [rip + __imp_QueryPerformanceCounter]
    mov rax, qword ptr [rsi]
    mov qword ptr [rip + gAudio+24], rax
    lea rsi, [rsp + 176]
    mov rcx, rsi
    call qword ptr [rip + __imp_QueryPerformanceFrequency]
    mov rax, qword ptr [rsi]
    mov qword ptr [rip + gAudio+40], rax
    mov ebp, 1
    jmp .LStartRecording_26
.LStartRecording_23:
    test rcx, rcx
    je .LStartRecording_25
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # IAudioClient_Release
.LStartRecording_25:
    mov rcx, qword ptr [rsp + 160]
    call qword ptr [rip + __imp_CoTaskMemFree]
    xor ebp, ebp
.LStartRecording_26:
    mov dword ptr [rip + gHasPlayback], ebp
    call Microphone_Start
    test eax, eax
    setns dl
    mov ecx, dword ptr [rip + gHasPlayback]
    test ecx, ecx
    setne r8b
    or r8b, dl
    cmp r8b, 1
    jne .LStartRecording_34
    test eax, eax
    jns .LStartRecording_29
    lea rcx, [rip + textMicrophoneUnavailableRecordingSystemAudioOnly]
    lea rdx, [rip + textUniversalRecorder]
    mov r8d, 2
    call ShowNotification
    mov ecx, dword ptr [rip + gHasPlayback]
.LStartRecording_29:
    test ecx, ecx
    jne .LStartRecording_31
    lea rcx, [rip + textSystemAudioUnavailableRecordingTheMicrophoneOnly]
    lea rdx, [rip + textUniversalRecorder]
    mov r8d, 2
    call ShowNotification
    cmp dword ptr [rip + gHasPlayback], 0
    je .LStartRecording_42
.LStartRecording_31:
    mov rax, qword ptr [rip + gAudio+16]
.LStartRecording_32:
    lea rdx, [rsp + 112]
    mov qword ptr [rdx + 16], rax
    and qword ptr [rip + gNextAudioFrame], 0
    mov rcx, rbx
    call Encoder_Start
    test eax, eax
    je .LStartRecording_39
    and qword ptr [rip + gRecordingNextEncode], 0
    and qword ptr [rip + gRecordingLastFrame], 0
    call ScreenCapture_Start
    mov rcx, qword ptr [rip + gWindow]
    mov rsi, qword ptr [rip + __imp_SetTimer]
    mov edx, 1
    mov r8d, 100
    xor r9d, r9d
    call rsi
    mov rcx, qword ptr [rip + gWindow]
    mov edx, 2
    mov r8d, 100
    xor r9d, r9d
    call rsi
    mov ecx, -2147483646
    call qword ptr [rip + __imp_SetThreadExecutionState]
    mov dword ptr [rip + gRecordingState], eax
    mov byte ptr [rip + gRecording], 1
    mov rcx, qword ptr [rip + gWindow]
    mov edx, 1
    call SetTrayIcon
    call qword ptr [rip + __imp_GetTickCount64]
    mov qword ptr [rip + gStarted], rax
    mov rcx, qword ptr [rip + gDot]
    mov edx, 4
    call qword ptr [rip + __imp_ShowWindow]
    mov rcx, qword ptr [rip + gWindow]
    mov edx, 1027
    xor r8d, r8d
    xor r9d, r9d
    call qword ptr [rip + __imp_PostMessageW]
    jmp .LStartRecording_38
.LStartRecording_34:
    lea rcx, [rip + textNoMicrophoneOrSystemAudioIsAvailable]
    lea rdx, [rip + textUniversalRecorder]
.LStartRecording_35:
    mov r8d, 2
.LStartRecording_36:
    call ShowNotification
.LStartRecording_37:
    lea rcx, [rip + gCapture]
    call ScreenCapture_Stop
.LStartRecording_38:
    mov rax, qword ptr [rbx]
    mov rcx, rbx
    call qword ptr [rax + 16]
    mov rcx, qword ptr [rsp + 1760]
    xor rcx, rsp
    call __security_check_cookie
    nop
    add rsp, 1768
    pop rbx
    pop rbp
    pop rdi
    pop rsi
    pop r12
    pop r13
    pop r14
    pop r15
    ret
.LStartRecording_39:
    cmp dword ptr [rip + gHasPlayback], 0
    je .LStartRecording_41
    call AudioCapture_Stop
.LStartRecording_41:
    call Microphone_Stop
    jmp .LStartRecording_37
.LStartRecording_42:
    lea rax, [rsp + 80]
    jmp .LStartRecording_32
.LStartRecording_43:
    call AudioCapture_Stop
    jmp .LStartRecording_26
    .seh_endproc
