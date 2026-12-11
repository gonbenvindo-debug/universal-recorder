# Display paths, supported H.264 modes and native submenus.

.text
RefreshMonitors:
    .seh_proc RefreshMonitors
    push rsi
    .seh_pushreg rsi
    sub rsp, 96
    .seh_stackalloc 96
    .seh_endprologue
    mov rax, qword ptr [rip + __security_cookie]
    xor rax, rsp
    mov qword ptr [rsp + 88], rax
    mov rcx, qword ptr [rip + gMonitors]
    test rcx, rcx
    jne .LRefreshMonitors_2
    mov ecx, 784
    mov edx, 4
    call qword ptr [rip + __imp_DSA_Create]
    mov rcx, rax
    mov qword ptr [rip + gMonitors], rax
    test rax, rax
    je .LRefreshMonitors_7
.LRefreshMonitors_2:
    call qword ptr [rip + __imp_DSA_DeleteAllItems]
    xorps xmm0, xmm0
    movaps xmmword ptr [rsp + 64], xmm0
    and qword ptr [rsp + 80], 0
    lea rdx, [rsp + 60]
    lea r8, [rsp + 56]
    mov ecx, 2
    call qword ptr [rip + __imp_GetDisplayConfigBufferSizes]
    test eax, eax
    jne .LRefreshMonitors_6
    mov ecx, dword ptr [rsp + 60]
    mov edx, 72
    call calloc
    mov rsi, rax
    mov qword ptr [rsp + 64], rax
    mov ecx, dword ptr [rsp + 56]
    mov edx, 64
    call calloc
    mov qword ptr [rsp + 72], rax
    test rsi, rsi
    sete cl
    test rax, rax
    sete dl
    or dl, cl
    jne .LRefreshMonitors_6
    and qword ptr [rsp + 40], 0
    mov qword ptr [rsp + 32], rax
    lea rdx, [rsp + 60]
    lea r9, [rsp + 56]
    mov ecx, 2
    mov r8, rsi
    call qword ptr [rip + __imp_QueryDisplayConfig]
    test eax, eax
    jne .LRefreshMonitors_6
    mov eax, dword ptr [rsp + 60]
    mov dword ptr [rsp + 80], eax
    mov eax, dword ptr [rsp + 56]
    mov dword ptr [rsp + 84], eax
.LRefreshMonitors_6:
    lea r8, [rip + CollectMonitor]
    lea rsi, [rsp + 64]
    xor ecx, ecx
    xor edx, edx
    mov r9, rsi
    call qword ptr [rip + __imp_EnumDisplayMonitors]
    mov rcx, qword ptr [rsi]
    call free
    mov rcx, qword ptr [rsi + 8]
    call free
.LRefreshMonitors_7:
    mov rcx, qword ptr [rsp + 88]
    xor rcx, rsp
    call __security_check_cookie
    nop
    add rsp, 96
    pop rsi
    ret
    .seh_endproc

MonitorMenu:
    .seh_proc MonitorMenu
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
    sub rsp, 680
    .seh_stackalloc 680
    .seh_endprologue
    mov rax, qword ptr [rip + __security_cookie]
    xor rax, rsp
    mov qword ptr [rsp + 672], rax
    mov rax, qword ptr [rip + gMonitors]
    test rax, rax
    je .LMonitorMenu_5
    cmp dword ptr [rax], 2
    jl .LMonitorMenu_5
    mov qword ptr [rsp + 56], rcx
    call qword ptr [rip + __imp_CreatePopupMenu]
    lea r9, [rip + textAutomaticMonitorUnderThePointer]
    xor ebx, ebx
    mov r8d, 30000
    mov qword ptr [rsp + 48], rax
    mov rcx, rax
    xor edx, edx
    call qword ptr [rip + __imp_AppendMenuW]
    mov ebp, 30000
    mov r12, qword ptr [rip + __imp_DSA_GetItemPtr]
    mov rdi, qword ptr [rip + __imp_lstrcmpiW]
.LMonitorMenu_3:
    mov rcx, qword ptr [rip + gMonitors]
    movsxd rax, dword ptr [rcx]
    cmp rbx, rax
    jge .LMonitorMenu_4
    mov dword ptr [rsp + 44], ebp
    mov edx, ebx
    call r12
    mov r13, rax
    lea r14, [rax + 520]
    xor r15d, r15d
    xor ebp, ebp
    xor esi, esi
.LMonitorMenu_7:
    mov rcx, qword ptr [rip + gMonitors]
    movsxd rax, dword ptr [rcx]
    cmp r15, rax
    jge .LMonitorMenu_8
    mov edx, r15d
    call r12
    lea rdx, [rax + 520]
    mov rcx, r14
    call rdi
    xor ecx, ecx
    test eax, eax
    sete cl
    cmp rbx, r15
    setae al
    add ebp, ecx
    and cl, al
    movzx eax, cl
    add esi, eax
    inc r15
    jmp .LMonitorMenu_7
.LMonitorMenu_8:
    xor eax, eax
.LMonitorMenu_9:
    movzx ecx, word ptr [r14]
    movsxd r8, eax
    cmp ecx, 38
    je .LMonitorMenu_14
    test ecx, ecx
    je .LMonitorMenu_11
    jmp .LMonitorMenu_15
.LMonitorMenu_14:
    lea eax, [r8 + 1]
    mov word ptr [rsp + 2*r8 + 64], 38
    movzx ecx, word ptr [r14]
.LMonitorMenu_15:
    movsxd rdx, eax
    inc eax
    mov word ptr [rsp + 2*rdx + 64], cx
    add r14, 2
    jmp .LMonitorMenu_9
.LMonitorMenu_11:
    and word ptr [rsp + 2*r8 + 64], 0
    cmp ebp, 1
    jbe .LMonitorMenu_13
    lea rcx, [rsp + 2*r8]
    add rcx, 64
    mov edx, 300
    sub rdx, r8
    lea r8, [rip + textD]
    mov r9d, esi
    call _snwprintf
.LMonitorMenu_13:
    lea rsi, [rbx + 30001]
    add r13, 8
    mov rcx, r13
    lea rdx, [rip + monitorPath]
    call rdi
    test eax, eax
    mov ebp, dword ptr [rsp + 44]
    cmove ebp, esi
    mov rcx, qword ptr [rsp + 48]
    xor edx, edx
    mov r8, rsi
    lea r9, [rsp + 64]
    call qword ptr [rip + __imp_AppendMenuW]
    inc rbx
    jmp .LMonitorMenu_3
.LMonitorMenu_4:
    mov rsi, qword ptr [rsp + 48]
    mov rcx, rsi
    mov edx, ebp
    mov r8d, 8
    call qword ptr [rip + __imp_CheckMenuItem]
    movzx edx, byte ptr [rip + gRecording]
    or edx, 16
    lea r9, [rip + textMonitor]
    mov rcx, qword ptr [rsp + 56]
    mov r8, rsi
    call qword ptr [rip + __imp_AppendMenuW]
.LMonitorMenu_5:
    mov rcx, qword ptr [rsp + 672]
    xor rcx, rsp
    call __security_check_cookie
    nop
    add rsp, 680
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

VideoMenus:
    .seh_proc VideoMenus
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
    sub rsp, 216
    .seh_stackalloc 216
    .seh_endprologue
    mov qword ptr [rsp + 64], rcx
    mov rax, qword ptr [rip + __security_cookie]
    xor rax, rsp
    mov qword ptr [rsp + 208], rax
    and dword ptr [rsp + 76], 0
    mov rcx, rdx
    call LoadVideoModes
    test eax, eax
    je .LVideoMenus_1
    lea rcx, [rsp + 76]
    call SelectedVideoMode
    mov r14, rax
    jmp .LVideoMenus_3
.LVideoMenus_1:
    xor r14d, r14d
.LVideoMenus_3:
    mov rsi, qword ptr [rip + __imp_CreatePopupMenu]
    call rsi
    mov qword ptr [rsp + 40], rax
    call rsi
    mov qword ptr [rsp + 48], rax
    test r14, r14
    je .LVideoMenus_20
    mov r15d, dword ptr [rsp + 76]
    mov qword ptr [rsp + 56], r15
    neg r15
    lea r13, [rip + gFps]
    mov r12d, 100
    lea rbp, [rsp + 80]
    mov rdi, qword ptr [rip + __imp_AppendMenuW]
    lea rsi, [rip + textUFps]
    mov rbx, qword ptr [rsp + 40]
.LVideoMenus_5:
    cmp r12, 124
    je .LVideoMenus_6
    mov eax, dword ptr [r14 + 8]
    lea ecx, [r12 - 100]
    movzx ecx, cl
    bt eax, ecx
    jae .LVideoMenus_19
    cmp r12, 123
    jne .LVideoMenus_13
    mov r8d, dword ptr [rip + refreshDenominator]
    mov ecx, dword ptr [rip + refreshNumerator]
    mov edx, 100
    call qword ptr [rip + __imp_MulDiv]
    xor edx, edx
    mov ecx, 100
    div ecx
    test edx, edx
    je .LVideoMenus_16
    mov dword ptr [rsp + 32], edx
    mov edx, 64
    mov rcx, rbp
    lea r8, [rip + textU02uFpsDisplayRefreshRate]
    jmp .LVideoMenus_17
.LVideoMenus_13:
    mov r9d, dword ptr [r13]
    mov edx, 64
    mov rcx, rbp
    mov r8, rsi
    jmp .LVideoMenus_18
.LVideoMenus_16:
    mov edx, 64
    mov rcx, rbp
    lea r8, [rip + textUFpsDisplayRefreshRate]
.LVideoMenus_17:
    mov r9d, eax
.LVideoMenus_18:
    call _snwprintf
    lea rax, [r15 + r12]
    xor edx, edx
    cmp rax, 100
    sete dl
    shl edx, 3
    mov rcx, rbx
    mov r8, r12
    mov r9, rbp
    call rdi
.LVideoMenus_19:
    add r13, 4
    inc r12
    jmp .LVideoMenus_5
.LVideoMenus_6:
    mov ebp, 1
    mov rcx, qword ptr [rsp + 56]
    shl ebp, cl
    xor esi, esi
    mov rbx, qword ptr [rip + __imp_DSA_GetItemPtr]
    lea r15, [rip + textUU]
    lea r12, [rsp + 80]
.LVideoMenus_7:
    mov rcx, qword ptr [rip + videoSizes]
    movsxd rax, dword ptr [rcx]
    cmp rsi, rax
    jge .LVideoMenus_20
    mov edx, esi
    call rbx
    test dword ptr [rax + 8], ebp
    je .LVideoMenus_10
    mov r13, rax
    mov r9d, dword ptr [rax]
    mov eax, dword ptr [rax + 4]
    mov dword ptr [rsp + 32], eax
    mov edx, 64
    mov rcx, r12
    mov r8, r15
    call _snwprintf
    lea r8, [rsi + 1000]
    xor edx, edx
    cmp r13, r14
    sete dl
    shl edx, 3
    mov rcx, qword ptr [rsp + 48]
    mov r9, r12
    call rdi
.LVideoMenus_10:
    inc rsi
    jmp .LVideoMenus_7
.LVideoMenus_20:
    test r14, r14
    sete al
    or al, byte ptr [rip + gRecording]
    movzx esi, al
    and esi, 1
    or esi, 16
    lea r9, [rip + textFps]
    mov rdi, qword ptr [rip + __imp_AppendMenuW]
    mov rbx, qword ptr [rsp + 64]
    mov rcx, rbx
    mov edx, esi
    mov r8, qword ptr [rsp + 40]
    call rdi
    lea r9, [rip + textResolution]
    mov rcx, rbx
    mov edx, esi
    mov r8, qword ptr [rsp + 48]
    call rdi
    mov rcx, qword ptr [rsp + 208]
    xor rcx, rsp
    call __security_check_cookie
    nop
    add rsp, 216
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

SelectedMonitor:
    .seh_proc SelectedMonitor
    push r15
    .seh_pushreg r15
    push r14
    .seh_pushreg r14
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
    sub rsp, 32
    .seh_stackalloc 32
    .seh_endprologue
    mov rdi, rcx
    xor esi, esi
    mov r15, qword ptr [rip + __imp_DSA_GetItemPtr]
    lea rbx, [rip + monitorPath]
    mov r12, qword ptr [rip + __imp_lstrcmpiW]
    xor ebp, ebp
.LSelectedMonitor_1:
    mov rcx, qword ptr [rip + gMonitors]
    test rcx, rcx
    je .LSelectedMonitor_5
    cmp ebp, dword ptr [rcx]
    jge .LSelectedMonitor_5
    mov edx, ebp
    call r15
    mov r14, rax
    lea rcx, [rax + 8]
    mov rdx, rbx
    call r12
    test eax, eax
    je .LSelectedMonitor_4
    test rsi, rsi
    je .LSelectedMonitor_8
    cmp qword ptr [r14], rdi
    jne .LSelectedMonitor_9
.LSelectedMonitor_8:
    mov rsi, r14
.LSelectedMonitor_9:
    inc ebp
    jmp .LSelectedMonitor_1
.LSelectedMonitor_4:
    mov rsi, r14
.LSelectedMonitor_5:
    mov rax, rsi
    add rsp, 32
    pop rbx
    pop rbp
    pop rdi
    pop rsi
    pop r12
    pop r14
    pop r15
    ret
    .seh_endproc

SelectedVideoMode:
    .seh_proc SelectedVideoMode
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
    sub rsp, 40
    .seh_stackalloc 40
    .seh_endprologue
    xor ebx, ebx
    cmp qword ptr [rip + videoMonitor], 0
    je .LSelectedVideoMode_1
    mov rsi, rcx
    mov r14, qword ptr [rip + __imp_DSA_GetItemPtr]
    xor ebp, ebp
    xor r15d, r15d
.LSelectedVideoMode_4:
    mov rcx, qword ptr [rip + videoSizes]
    cmp ebx, dword ptr [rcx]
    jge .LSelectedVideoMode_13
    mov edx, ebx
    call r14
    mov ecx, dword ptr [rax + 8]
    test ecx, ecx
    je .LSelectedVideoMode_12
    mov rdi, rax
    test r15, r15
    je .LSelectedVideoMode_8
    mov rax, r15
.LSelectedVideoMode_8:
    mov r9d, dword ptr [rdi]
    mov edx, dword ptr [rdi + 4]
    mov r8d, dword ptr [rip + maxVideoWidth]
    mov r11d, r8d
    xor r11d, r9d
    mov r10d, dword ptr [rip + maxVideoHeight]
    mov r15d, edx
    xor r15d, r10d
    or r15d, r11d
    je .LSelectedVideoMode_15
    imul edx, r9d
    cmp edx, ebp
    jbe .LSelectedVideoMode_10
    mov ecx, r10d
    mov r9d, edx
    imul rcx, r8
    cmp rcx, r9
    cmovae ebp, edx
    cmovb rdi, rax
    mov r15, rdi
    jmp .LSelectedVideoMode_12
.LSelectedVideoMode_10:
    mov r15, rax
.LSelectedVideoMode_12:
    inc ebx
    jmp .LSelectedVideoMode_4
.LSelectedVideoMode_13:
    test r15, r15
    je .LSelectedVideoMode_1
    mov ecx, dword ptr [r15 + 8]
    mov rdi, r15
.LSelectedVideoMode_15:
    mov ebp, dword ptr [rip + maxVideoFPS]
    bsf eax, ecx
    mov dword ptr [rsi], eax
    xor ebx, ebx
    mov r14, qword ptr [rip + __imp_MulDiv]
.LSelectedVideoMode_16:
    cmp ebx, 24
    je .LSelectedVideoMode_2
    mov eax, dword ptr [rdi + 8]
    bt eax, ebx
    jae .LSelectedVideoMode_21
    mov ecx, ebx
    call VideoRate
    mov r8, rax
    shr r8, 32
    mov ecx, eax
    mov edx, 1
    call r14
    test ebp, ebp
    je .LSelectedVideoMode_20
    cmp ebp, eax
    jb .LSelectedVideoMode_21
.LSelectedVideoMode_20:
    mov dword ptr [rsi], ebx
.LSelectedVideoMode_21:
    inc ebx
    jmp .LSelectedVideoMode_16
.LSelectedVideoMode_1:
    xor edi, edi
.LSelectedVideoMode_2:
    mov rax, rdi
    add rsp, 40
    pop rbx
    pop rbp
    pop rdi
    pop rsi
    pop r14
    pop r15
    ret
    .seh_endproc

CollectMonitor:
    .seh_proc CollectMonitor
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
    sub rsp, 3112
    .seh_stackalloc 3112
    movaps xmmword ptr [rsp + 3088], xmm6
    .seh_savexmm xmm6, 3088
    .seh_endprologue
    mov rbx, r9
    mov rsi, rcx
    mov rax, qword ptr [rip + __security_cookie]
    xor rax, rsp
    mov qword ptr [rsp + 3080], rax
    xorps xmm6, xmm6
    lea rdx, [rsp + 2976]
    movups xmmword ptr [rdx + 84], xmm6
    movups xmmword ptr [rdx + 68], xmm6
    movups xmmword ptr [rdx + 52], xmm6
    movups xmmword ptr [rdx + 36], xmm6
    movups xmmword ptr [rdx + 20], xmm6
    movups xmmword ptr [rdx + 4], xmm6
    and dword ptr [rdx + 100], 0
    mov dword ptr [rdx], 104
    call qword ptr [rip + __imp_GetMonitorInfoW]
    test eax, eax
    je .LCollectMonitor_5
    lea rdx, [rsp + 2140]
    mov ecx, 836
    xor eax, eax
    mov rdi, rdx
    rep stosb es:[rdi], al
    mov dword ptr [rdx - 4], 840
    lea r14, [rsp + 3016]
    lea r8, [rsp + 2136]
    mov rcx, r14
    xor edx, edx
    mov r9d, 1
    call qword ptr [rip + __imp_EnumDisplayDevicesW]
    lea r12, [rsp + 1360]
    mov ecx, 776
    xor eax, eax
    mov rdi, r12
    rep stosb es:[rdi], al
    mov rdi, r14
    lea rdx, [rsp + 2204]
    cmp word ptr [rdx], 0
    cmove rdx, r14
    mov qword ptr [r12 - 8], rsi
    mov r14d, 520
    lea rax, [rsp + 1352]
    lea rcx, [rax + r14]
    mov rsi, qword ptr [rip + __imp_StrCpyNW]
    mov r8d, 128
    call rsi
    lea rdx, [rsp + 2464]
    cmp word ptr [rdx], 0
    cmove rdx, rdi
    mov rcx, r12
    mov r8d, 256
    call rsi
    mov rax, qword ptr [rip + gMonitors]
    mov eax, dword ptr [rax]
    mov dword ptr [rsp + 44], eax
    lea r15, [rsp + 1276]
    lea rsi, [rsp + 1288]
    lea rax, [rsp + 480]
    add r14, rax
    mov qword ptr [rsp + 48], r14
    mov ebp, 52
    mov r13, qword ptr [rip + __imp_DisplayConfigGetDeviceInfo]
    xor r14d, r14d
.LCollectMonitor_2:
    mov eax, dword ptr [rbx + 16]
    cmp r14, rax
    jae .LCollectMonitor_3
    mov r12, qword ptr [rbx]
    movups xmmword ptr [r15 + 60], xmm6
    movups xmmword ptr [r15 + 48], xmm6
    movups xmmword ptr [r15 + 32], xmm6
    movups xmmword ptr [r15 + 16], xmm6
    movups xmmword ptr [r15], xmm6
    movabs rax, 360777252865
    mov qword ptr [rsp + 1268], rax
    mov rax, qword ptr [r12 + rbp - 52]
    mov qword ptr [rsp + 1276], rax
    mov eax, dword ptr [r12 + rbp - 44]
    mov dword ptr [rsp + 1284], eax
    lea rcx, [rsp + 1268]
    call r13
    test eax, eax
    jne .LCollectMonitor_18
    mov rcx, rsi
    mov rdx, rdi
    call qword ptr [rip + __imp_lstrcmpiW]
    test eax, eax
    jne .LCollectMonitor_18
    mov ecx, 784
    lea rdi, [rsp + 480]
    lea rsi, [rsp + 1352]
    rep movsb es:[rdi], [rsi]
    mov ecx, 412
    xor eax, eax
    lea rdi, [rsp + 68]
    rep stosb es:[rdi], al
    movabs rax, 1803886264322
    mov qword ptr [rsp + 60], rax
    mov rax, qword ptr [r12 + rbp - 32]
    mov qword ptr [rsp + 68], rax
    mov eax, dword ptr [r12 + rbp - 24]
    mov dword ptr [rsp + 76], eax
    lea rcx, [rsp + 60]
    call r13
    test eax, eax
    jne .LCollectMonitor_13
    cmp word ptr [rsp + 96], 0
    je .LCollectMonitor_11
    mov rcx, qword ptr [rsp + 48]
    lea rdx, [rsp + 96]
    call qword ptr [rip + __imp_StrCpyW]
.LCollectMonitor_11:
    cmp word ptr [rsp + 224], 0
    je .LCollectMonitor_13
    lea rcx, [rsp + 488]
    lea rdx, [rsp + 224]
    call qword ptr [rip + __imp_StrCpyW]
.LCollectMonitor_13:
    mov eax, dword ptr [r12 + rbp - 4]
    mov ecx, dword ptr [r12 + rbp]
    test eax, eax
    setne dl
    test ecx, ecx
    setne r8b
    test dl, r8b
    je .LCollectMonitor_15
    lea rdi, [rsp + 3016]
    lea rsi, [rsp + 1288]
    jmp .LCollectMonitor_17
.LCollectMonitor_15:
    mov edx, dword ptr [r12 + rbp - 20]
    cmp edx, dword ptr [rbx + 20]
    lea rdi, [rsp + 3016]
    lea rsi, [rsp + 1288]
    jae .LCollectMonitor_17
    mov rcx, qword ptr [rbx + 8]
    shl rdx, 6
    mov eax, dword ptr [rcx + rdx + 32]
    mov ecx, dword ptr [rcx + rdx + 36]
.LCollectMonitor_17:
    mov dword ptr [rsp + 1256], eax
    mov dword ptr [rsp + 1260], ecx
    mov rcx, qword ptr [rip + gMonitors]
    mov edx, 2147483647
    lea r8, [rsp + 480]
    call qword ptr [rip + __imp_DSA_InsertItem]
.LCollectMonitor_18:
    inc r14
    add rbp, 72
    jmp .LCollectMonitor_2
.LCollectMonitor_3:
    mov rcx, qword ptr [rip + gMonitors]
    mov eax, dword ptr [rsp + 44]
    cmp eax, dword ptr [rcx]
    jne .LCollectMonitor_5
    lea r8, [rsp + 1352]
    mov edx, 2147483647
    call qword ptr [rip + __imp_DSA_InsertItem]
.LCollectMonitor_5:
    mov rcx, qword ptr [rsp + 3080]
    xor rcx, rsp
    call __security_check_cookie
    mov eax, 1
    movaps xmm6, xmmword ptr [rsp + 3088]
    add rsp, 3112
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

LoadVideoModes:
    .seh_proc LoadVideoModes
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
    sub rsp, 680
    .seh_stackalloc 680
    .seh_endprologue
    mov rax, qword ptr [rip + __security_cookie]
    xor rax, rsp
    mov qword ptr [rsp + 672], rax
    xorps xmm0, xmm0
    movups xmmword ptr [rsp + 652], xmm0
    movups xmmword ptr [rsp + 636], xmm0
    movups xmmword ptr [rsp + 620], xmm0
    movups xmmword ptr [rsp + 604], xmm0
    movups xmmword ptr [rsp + 588], xmm0
    and dword ptr [rsp + 668], 0
    movups xmmword ptr [rsp + 572], xmm0
    mov dword ptr [rsp + 568], 104
    xor ebp, ebp
    test rcx, rcx
    je .LLoadVideoModes_33
    mov rsi, rcx
    mov rcx, qword ptr [rcx]
    lea rdx, [rsp + 568]
    call qword ptr [rip + __imp_GetMonitorInfoW]
    test eax, eax
    je .LLoadVideoModes_33
    xor ebp, ebp
    lea r12, [rsp + 348]
    mov ecx, 220
    xor eax, eax
    mov rdi, r12
    rep stosb es:[rdi], al
    mov word ptr [r12 + 68], 220
    lea r15, [rsp + 608]
    mov rcx, r15
    mov edx, -1
    mov r8, r12
    call qword ptr [rip + __imp_EnumDisplaySettingsW]
    mov ebx, dword ptr [r15 - 28]
    mov r14d, dword ptr [r15 - 24]
    sub ebx, dword ptr [r15 - 36]
    sub r14d, dword ptr [r15 - 32]
    mov r12d, dword ptr [r12 + 184]
    cmp r12d, 1
    ja .LLoadVideoModes_5
    lea rdx, [rsp + 60]
    mov ecx, 72
    xor eax, eax
    mov rdi, rdx
    rep stosd es:[rdi], eax
    mov dword ptr [rdx - 4], 292
    lea rdi, [rsp + 56]
    xor ecx, ecx
    mov rdx, rdi
    call qword ptr [rip + __imp_DwmGetCompositionTimingInfo]
    test eax, eax
    setns al
    mov r8d, dword ptr [rdi + 24]
    test r8d, r8d
    setne cl
    and cl, al
    cmp cl, 1
    jne .LLoadVideoModes_5
    mov ecx, dword ptr [rsp + 76]
    mov edx, 1
    call qword ptr [rip + __imp_MulDiv]
    mov r12d, eax
.LLoadVideoModes_5:
    mov eax, dword ptr [rsi + 776]
    mov ecx, dword ptr [rsi + 780]
    test eax, eax
    setne dl
    test ecx, ecx
    setne r8b
    test dl, r8b
    cmovne r12d, eax
    mov eax, 1
    cmovne eax, ecx
    test r12d, r12d
    je .LLoadVideoModes_33
    mov rcx, qword ptr [rip + videoMonitor]
    cmp rcx, qword ptr [rsi]
    jne .LLoadVideoModes_10
    cmp dword ptr [rip + videoWidth], ebx
    jne .LLoadVideoModes_10
    cmp dword ptr [rip + videoHeight], r14d
    jne .LLoadVideoModes_10
    mov ecx, r12d
    mov edx, dword ptr [rip + refreshDenominator]
    imul rdx, rcx
    mov ecx, dword ptr [rip + refreshNumerator]
    mov r8d, eax
    imul r8, rcx
    mov ebp, 1
    cmp rdx, r8
    je .LLoadVideoModes_33
.LLoadVideoModes_10:
    and qword ptr [rip + videoMonitor], 0
    mov dword ptr [rip + refreshNumerator], r12d
    mov dword ptr [rip + refreshDenominator], eax
    mov dword ptr [rip + videoWidth], ebx
    mov dword ptr [rip + videoHeight], r14d
    mov rcx, qword ptr [rip + videoSizes]
    test rcx, rcx
    je .LLoadVideoModes_12
    call qword ptr [rip + __imp_DSA_Destroy]
.LLoadVideoModes_12:
    mov ecx, 16
    mov edx, 8
    call qword ptr [rip + __imp_DSA_Create]
    mov qword ptr [rip + videoSizes], rax
    mov ebp, 0
    test rax, rax
    je .LLoadVideoModes_33
    mov qword ptr [rsp + 48], rsi
    mov ecx, ebx
    mov edx, r14d
    call AddVideoSize
    xor edi, edi
    lea r12, [rsp + 348]
    mov rsi, qword ptr [rip + __imp_EnumDisplaySettingsW]
.LLoadVideoModes_14:
    mov rcx, r15
    mov edx, edi
    mov r8, r12
    call rsi
    test eax, eax
    je .LLoadVideoModes_15
    mov ecx, dword ptr [rsp + 520]
    cmp ecx, ebx
    ja .LLoadVideoModes_23
    mov edx, dword ptr [rsp + 524]
    cmp edx, r14d
    ja .LLoadVideoModes_23
    call AddVideoSize
.LLoadVideoModes_23:
    inc edi
    jmp .LLoadVideoModes_14
.LLoadVideoModes_15:
    cmp ebx, r14d
    mov r12d, r14d
    cmovb r12d, ebx
    lea eax, [r14 + r14]
    mov dword ptr [rsp + 44], eax
    lea ebp, [rbx + rbx]
    xor r13d, r13d
    lea rsi, [rip + LoadVideoModes.shortEdges]
    mov rdi, qword ptr [rip + __imp_MulDiv]
.LLoadVideoModes_16:
    cmp r13, 40
    je .LLoadVideoModes_26
    mov r15d, dword ptr [r13 + rsi]
    cmp r15d, r12d
    jae .LLoadVideoModes_26
    cmp ebx, r14d
    jae .LLoadVideoModes_19
    mov ecx, r14d
    mov edx, r15d
    mov r8d, ebp
    call rdi
    lea edx, [rax + rax]
    mov ecx, r15d
    jmp .LLoadVideoModes_25
.LLoadVideoModes_19:
    mov ecx, ebx
    mov edx, r15d
    mov r8d, dword ptr [rsp + 44]
    call rdi
    lea ecx, [rax + rax]
    mov edx, r15d
.LLoadVideoModes_25:
    call AddVideoSize
    add r13, 4
    jmp .LLoadVideoModes_16
.LLoadVideoModes_26:
    call CreateDevice
    test rax, rax
    je .LLoadVideoModes_27
    mov rdi, rax
    mov rcx, rax
    mov edx, 1
    call ProbeVideoEncoder
    xor ebp, ebp
    mov rcx, rdi
    xor edx, edx
    call ProbeVideoEncoder
    mov rax, qword ptr [rdi]
    mov rcx, rdi
    call qword ptr [rax + 16]  # ID3D11Device_Release
    mov rbx, qword ptr [rip + __imp_DSA_GetItemPtr]
.LLoadVideoModes_29:
    mov edi, ebp
    mov rcx, qword ptr [rip + videoSizes]
    mov esi, dword ptr [rcx]
    cmp ebp, esi
    jge .LLoadVideoModes_32
    mov edx, edi
    call rbx
    lea ebp, [rdi + 1]
    cmp dword ptr [rax + 8], 0
    je .LLoadVideoModes_29
    mov rax, qword ptr [rsp + 48]
    mov rax, qword ptr [rax]
    mov qword ptr [rip + videoMonitor], rax
.LLoadVideoModes_32:
    xor ebp, ebp
    cmp edi, esi
    setl bpl
    jmp .LLoadVideoModes_33
.LLoadVideoModes_27:
    xor ebp, ebp
.LLoadVideoModes_33:
    mov rcx, qword ptr [rsp + 672]
    xor rcx, rsp
    call __security_check_cookie
    mov eax, ebp
    add rsp, 680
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

AddVideoSize:
    .seh_proc AddVideoSize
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
    mov esi, edx
    mov edi, ecx
    mov rax, qword ptr [rip + __security_cookie]
    xor rax, rsp
    mov qword ptr [rsp + 56], rax
    mov eax, -16385
    lea ecx, [rdi + rax]
    mov edx, -16383
    cmp ecx, edx
    setb cl
    add eax, esi
    cmp eax, edx
    setb al
    or al, cl
    jne .LAddVideoSize_10
    inc edi
    mov eax, 65534
    and edi, eax
    mov dword ptr [rsp + 40], edi
    inc esi
    and esi, eax
    mov dword ptr [rsp + 44], esi
    and qword ptr [rsp + 48], 0
    mov rax, qword ptr [rip + videoSizes]
    mov ebx, dword ptr [rax]
    xor ebp, ebp
    test ebx, ebx
    cmovle ebx, ebp
    mov r14, qword ptr [rip + __imp_DSA_GetItemPtr]
.LAddVideoSize_2:
    cmp ebx, ebp
    je .LAddVideoSize_9
    mov rcx, qword ptr [rip + videoSizes]
    mov edx, ebp
    call r14
    cmp dword ptr [rax], edi
    jne .LAddVideoSize_6
    cmp dword ptr [rax + 4], esi
    je .LAddVideoSize_10
.LAddVideoSize_6:
    ja .LAddVideoSize_8
    inc ebp
    jmp .LAddVideoSize_2
.LAddVideoSize_8:
    mov ebx, ebp
.LAddVideoSize_9:
    mov rcx, qword ptr [rip + videoSizes]
    lea r8, [rsp + 40]
    mov edx, ebx
    call qword ptr [rip + __imp_DSA_InsertItem]
.LAddVideoSize_10:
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

ProbeVideoEncoder:
    .seh_proc ProbeVideoEncoder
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
    sub rsp, 488
    .seh_stackalloc 488
    .seh_endprologue
    mov rax, qword ptr [rip + __security_cookie]
    xor rax, rsp
    mov qword ptr [rsp + 480], rax
    and qword ptr [rsp + 80], 0
    mov esi, edx
    and dword ptr [rsp + 76], 0
    mov rdi, rcx
    movups xmm0, xmmword ptr [rip + MFMediaType_Video]
    movaps xmmword ptr [rsp + 448], xmm0
    movups xmm1, xmmword ptr [rip + MFVideoFormat_NV12]
    movaps xmmword ptr [rsp + 464], xmm1
    movaps xmmword ptr [rsp + 416], xmm0
    movups xmm0, xmmword ptr [rip + MFVideoFormat_H264]
    movaps xmmword ptr [rsp + 432], xmm0
    lea rcx, [rsp + 104]
    mov edx, 1
    call MFCreateAttributes
    test eax, eax
    js .LProbeVideoEncoder_8
    test esi, esi
    je .LProbeVideoEncoder_2
    mov rax, qword ptr [rdi]
    lea rdx, [rip + IID_IDXGIDevice]
    lea rbx, [rsp + 96]
    mov rcx, rdi
    mov r8, rbx
    call qword ptr [rax]  # ID3D11Device_QueryInterface
    mov rcx, qword ptr [rbx]
    mov rax, qword ptr [rcx]
    lea rdi, [rsp + 88]
    mov rdx, rdi
    call qword ptr [rax + 56]  # IDXGIDevice_GetAdapter
    mov rcx, qword ptr [rbx]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # IDXGIDevice_Release
    mov rcx, qword ptr [rdi]
    mov rax, qword ptr [rcx]
    lea rdx, [rsp + 112]
    call qword ptr [rax + 64]  # IDXGIAdapter_GetDesc
    mov rcx, qword ptr [rdi]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # IDXGIAdapter_Release
    mov rcx, qword ptr [rsp + 104]
    mov rax, qword ptr [rcx]
    lea r8, [rsp + 408]
    lea rdx, [rip + MFT_ENUM_ADAPTER_LUID]
    mov r9d, 8
    call qword ptr [rax + 208]  # IMFAttributes_SetBlob
    mov edx, 70
    jmp .LProbeVideoEncoder_4
.LProbeVideoEncoder_2:
    mov edx, 65
.LProbeVideoEncoder_4:
    mov rax, qword ptr [rsp + 104]
    movups xmm0, xmmword ptr [rip + MFT_CATEGORY_VIDEO_ENCODER]
    lea rcx, [rsp + 112]
    movaps xmmword ptr [rcx], xmm0
    lea r8, [rsp + 76]
    mov qword ptr [rsp + 48], r8
    lea r8, [rsp + 80]
    mov qword ptr [rsp + 40], r8
    mov qword ptr [rsp + 32], rax
    lea r8, [rsp + 448]
    lea r9, [rsp + 416]
    call MFTEnum2
    mov edi, eax
    mov rcx, qword ptr [rsp + 104]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # IMFAttributes_Release
    test edi, edi
    js .LProbeVideoEncoder_8
    xor edi, edi
    mov dword ptr [rsp + 60], esi
.LProbeVideoEncoder_6:
    mov eax, dword ptr [rsp + 76]
    cmp rdi, rax
    jae .LProbeVideoEncoder_7
    mov rax, qword ptr [rsp + 80]
    mov rcx, qword ptr [rax + 8*rdi]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + IID_IMFTransform]
    lea r8, [rsp + 112]
    call qword ptr [rax + 264]  # IMFActivate_ActivateObject
    test eax, eax
    js .LProbeVideoEncoder_17
    and dword ptr [rsp + 416], 0
    mov rcx, qword ptr [rsp + 112]
    mov rax, qword ptr [rcx]
    lea rdx, [rsp + 448]
    call qword ptr [rax + 64]  # IMFTransform_GetAttributes
    test eax, eax
    js .LProbeVideoEncoder_14
    test esi, esi
    je .LProbeVideoEncoder_13
    mov rcx, qword ptr [rsp + 448]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + MF_TRANSFORM_ASYNC_UNLOCK]
    mov r8d, 1
    call qword ptr [rax + 168]  # IMFAttributes_SetUINT32
.LProbeVideoEncoder_13:
    mov rcx, qword ptr [rsp + 448]
    mov rax, qword ptr [rcx]
    lea rdx, [rip + MF_VIDEO_MAX_MB_PER_SEC]
    lea r8, [rsp + 416]
    call qword ptr [rax + 56]  # IMFAttributes_GetUINT32
    and byte ptr [rsp + 419], 15
    mov rcx, qword ptr [rsp + 448]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # IMFAttributes_Release
.LProbeVideoEncoder_14:
    mov qword ptr [rsp + 64], rdi
    xor ebp, ebp
.LProbeVideoEncoder_15:
    mov rcx, qword ptr [rip + videoSizes]
    cmp ebp, dword ptr [rcx]
    jge .LProbeVideoEncoder_16
    mov edx, ebp
    call qword ptr [rip + __imp_DSA_GetItemPtr]
    mov r13, rax
    mov eax, dword ptr [rax]
    mov edi, dword ptr [r13 + 4]
    add eax, 15
    shr eax, 4
    add edi, 15
    shr edi, 4
    imul edi, eax
    lea rsi, [rip + gFps]
    xor r15d, r15d
.LProbeVideoEncoder_19:
    cmp r15, 24
    je .LProbeVideoEncoder_20
    mov ebx, 1
    mov ecx, r15d
    shl ebx, cl
    mov eax, dword ptr [r13 + 8]
    bt eax, r15d
    jae .LProbeVideoEncoder_22
.LProbeVideoEncoder_34:
    inc r15
    add rsi, 4
    jmp .LProbeVideoEncoder_19
.LProbeVideoEncoder_22:
    mov ecx, r15d
    call VideoRate
    mov r14, rax
    cmp r15, 23
    je .LProbeVideoEncoder_24
    mov r12d, dword ptr [rsi]
    mov r8d, dword ptr [rip + refreshDenominator]
    mov ecx, dword ptr [rip + refreshNumerator]
    mov edx, 1
    call qword ptr [rip + __imp_MulDiv]
    cmp r12d, eax
    jae .LProbeVideoEncoder_34
.LProbeVideoEncoder_24:
    mov eax, dword ptr [rsp + 416]
    test rax, rax
    je .LProbeVideoEncoder_26
    mov rcx, r14
    shr rcx, 32
    mov edx, r14d
    imul rdx, rdi
    imul rcx, rax
    cmp rdx, rcx
    ja .LProbeVideoEncoder_34
.LProbeVideoEncoder_26:
    mov edx, dword ptr [r13]
    mov r8d, dword ptr [r13 + 4]
    cmp edx, 1280
    setae al
    cmp r8d, 577
    setae cl
    or cl, al
    movzx ecx, cl
    mov r9, r14
    call Encoder_VideoType
    test rax, rax
    je .LProbeVideoEncoder_34
    mov r12, rax
    mov rcx, qword ptr [rsp + 112]
    mov rax, qword ptr [rcx]
    xor edx, edx
    mov r8, r12
    xor r9d, r9d
    call qword ptr [rax + 128]  # IMFTransform_SetOutputType
    test eax, eax
    js .LProbeVideoEncoder_33
    mov ecx, dword ptr [r13]
    mov edx, dword ptr [r13 + 4]
    mov r8, r14
    call Encoder_InputType
    test rax, rax
    je .LProbeVideoEncoder_33
    mov r14, rax
    mov rcx, qword ptr [rsp + 112]
    mov rax, qword ptr [rcx]
    xor edx, edx
    mov r8, r14
    mov r9d, 1
    call qword ptr [rax + 120]  # IMFTransform_SetInputType
    test eax, eax
    js .LProbeVideoEncoder_32
    or dword ptr [r13 + 8], ebx
    cmp dword ptr [rsp + 60], 0
    je .LProbeVideoEncoder_32
    or dword ptr [r13 + 12], ebx
.LProbeVideoEncoder_32:
    mov rax, qword ptr [r14]
    mov rcx, r14
    call qword ptr [rax + 16]  # IMFMediaType_Release
.LProbeVideoEncoder_33:
    mov rcx, qword ptr [rsp + 112]
    mov rax, qword ptr [rcx]
    xor edx, edx
    xor r8d, r8d
    xor r9d, r9d
    call qword ptr [rax + 120]  # IMFTransform_SetInputType
    mov rcx, qword ptr [rsp + 112]
    mov rax, qword ptr [rcx]
    xor edx, edx
    xor r8d, r8d
    xor r9d, r9d
    call qword ptr [rax + 128]  # IMFTransform_SetOutputType
    mov rax, qword ptr [r12]
    mov rcx, r12
    call qword ptr [rax + 16]  # IMFMediaType_Release
    jmp .LProbeVideoEncoder_34
.LProbeVideoEncoder_20:
    inc ebp
    jmp .LProbeVideoEncoder_15
.LProbeVideoEncoder_16:
    mov rcx, qword ptr [rsp + 112]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # IMFTransform_Release
    mov rax, qword ptr [rsp + 80]
    mov rdi, qword ptr [rsp + 64]
    mov rcx, qword ptr [rax + 8*rdi]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 272]  # IMFActivate_ShutdownObject
    mov esi, dword ptr [rsp + 60]
.LProbeVideoEncoder_17:
    mov rax, qword ptr [rsp + 80]
    mov rcx, qword ptr [rax + 8*rdi]
    mov rax, qword ptr [rcx]
    call qword ptr [rax + 16]  # IMFActivate_Release
    inc rdi
    jmp .LProbeVideoEncoder_6
.LProbeVideoEncoder_7:
    mov rcx, qword ptr [rsp + 80]
    call qword ptr [rip + __imp_CoTaskMemFree]
.LProbeVideoEncoder_8:
    mov rcx, qword ptr [rsp + 480]
    xor rcx, rsp
    call __security_check_cookie
    nop
    add rsp, 488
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

VideoRate:
    mov eax, dword ptr [rip + refreshDenominator]
    shl rax, 32
    cmp ecx, 23
    mov ecx, ecx
    lea rdx, [rip + gFps]
    lea rcx, [rdx + 4*rcx]
    lea rdx, [rip + refreshNumerator]
    cmovne rdx, rcx
    movabs rcx, 4294967296
    cmove rcx, rax
    mov eax, dword ptr [rdx]
    or rax, rcx
    ret
