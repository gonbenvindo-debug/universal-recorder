; Window, notification icon, preferences and global hotkey.
; UTF-8 source literals are converted to native UTF-16 once at startup.
uiString MACRO dest,literal
    .const
    db literal,0
    .data?
    dest dw 128 dup(?)
ENDM

.const
utf8Strings LABEL BYTE
.data?
uiStrings LABEL WORD
uiString titleText, <"Universal Recorder ASM">
uiString recordText, <"Gravar">
uiString stopText, <"Parar">
uiString startingText, <"A iniciar...">
uiString stoppingText, <"A guardar o MP4...">
uiString readyText, <"Pronto">
uiString idleTip, <"Universal Recorder ASM | Pronto">
uiString recTip, <"A gravar %02u:%02u:%02u | %s">
sourceStatus LABEL WORD             ; four buffers in sourceMask order
uiString noAudioText, <"Sem dispositivo de som">
uiString systemText, <"Apenas som do sistema">
uiString micText, <"Apenas microfone">
uiString bothText, <"Som do sistema e microfone">
uiString autoText, <"Monitor sob o ponteiro">
uiString nativeText, <"Nativa">
uiString limitText, <"Lado menor até %u px">
uiString numberText, <"%u">
uiString iniFile, <"UniversalRecorderAsm.ini">
uiString sectionText, <"Recorder">
uiString settingsText, <"Settings">
uiString folderText, <"Escolher a pasta das gravações">
uiString openText, <"Abrir gravador">
uiString quitText, <"Sair">
uiString alreadyText, <"O gravador já está aberto na área de notificação.">
uiString hotkeyText, <"Atalho ocupado. Escolhe outra combinação.">
uiString folderError, <"A pasta das gravações está indisponível. Escolhe outra pasta.">
uiString setupError, <"Não foi possível iniciar o gravador.">
uiString writeError, <"Erro de gravação do Windows (0x%08X).">
uiString savedText, <"Guardado em %s">
uiString systemTaskbar, <"TaskbarCreated">
uiString mutexText, <"Local\UniversalRecorderAsm.UserInterface">
uiString settingsError, <"Não foi possível guardar as preferências.">
uiString monitorError, <"O monitor selecionado está indisponível.">
uiString trayError, <"Ícone de notificação indisponível. Usa a janela do gravador.">
uiString filenamePattern, <"%04u%02u%02u_%02u%02u%02u_%03u.mp4">
uiString refreshText, <"Igual ao monitor">
.const
    db 0                           ; end of string list
.data?
align 8
iconIdle dq ?
iconActive dq ?
instanceMutex dq ?
dotBrush dq ?
monitorMatch dq ?
shellMessage dd ?
hotInstalled dd ?
loadingUI db ?
folderDialog db ?
.data
align 8
hotModifiers db 0,4,2,6,1,5,3,7
controlsInit dd 8,40h
browseInfo dq 0,0,OFFSET uiText,OFFSET folderText
    dd 41h,0
    dq 0,0,0
.data?
align 8
circlePixels dd 32*32 dup(?)
circleMask dd 32 dup(?)
notifyData db 976 dup(?)
messageData db 48 dup(?)
mousePoint dq ?
monitorInfo db 104 dup(?)
displayDevice db 840 dup(?)
displayMode db 220 dup(?)
iniPath dw 260 dup(?)
uiText dw 480 dup(?)

.code
mainPostMessageW PROC
    mov rcx,mainWindow
    jmp PostMessageW
mainPostMessageW ENDP

mainSetDlgItemTextW PROC
    mov rcx,mainWindow
    jmp SetDlgItemTextW
mainSetDlgItemTextW ENDP

routine controlMessage,40
    ; ECX control ID, EDX message, R8 WPARAM, R9 LPARAM.
    mov [rsp+32],r9
    mov r9,r8
    mov r8,rdx
    mov edx,ecx
    win SendDlgItemMessageW,mainWindow
finish controlMessage

readMonitorInfo PROC
    lea rdx,monitorInfo
    mov dword ptr [rdx],104
    jmp GetMonitorInfoW
readMonitorInfo ENDP

mainShowWindow PROC
    mov rcx,mainWindow
    jmp ShowWindow
mainShowWindow ENDP

; ECX is opaque ARGB. Pixel centres range from -31 to 31 in half-pixel units.
routine circleIcon,64,rbx,rsi,rdi
    lea rdi,circlePixels
    lea rsi,circleMask
    mov r8d,-31
circleRow:
    mov edx,r8d
    imul edx,edx
    xor ebx,ebx
    mov r9d,-31
circlePixel:
    mov eax,r9d
    imul eax,eax
    add eax,edx
    cmp eax,27*27
    sbb eax,eax                     ; opaque inside the circle
    cmc
    rcl ebx,1                       ; AND mask is 1 outside
    and eax,ecx
    stosd
    add r9d,2
    cmp r9d,32
    jl circlePixel
    bswap ebx                       ; leftmost pixel is the first byte's high bit
    mov [rsi],ebx
    add rsi,4
    add r8d,2
    cmp r8d,32
    jl circleRow
    win CreateIcon,OFFSET __ImageBase,32,32,1,32,OFFSET circleMask,OFFSET circlePixels
finish circleIcon

updateTray PROC
    ; ECX is NIM_ADD, NIM_MODIFY or NIM_DELETE.
    lea rdx,notifyData
    mov rax,iconIdle
    cmp uiState,0
    cmovne rax,iconActive
    mov [rdx+32],rax
    jmp Shell_NotifyIconW
updateTray ENDP

routine showStatus,32,rsi
    ; RCX is text. Keep the tray tooltip in step with the window.
    mov rsi,rcx
    win mainSetDlgItemTextW,,207,rsi
    win lstrcpynW,OFFSET notifyData+40,rsi,128
    win updateTray,1
finish showStatus

routine savePreferences,40
    cmp loadingUI,0
    jne saveReturn
    win WritePrivateProfileStructW,OFFSET sectionText,OFFSET settingsText,OFFSET configBegin,configBytes,OFFSET iniPath
    test eax,eax
    jnz saveReturn
    win mainSetDlgItemTextW,,207,OFFSET settingsError
saveReturn:
finish savePreferences

registerKey PROC
    ; The hotkey control and RegisterHotKey swap the Shift and Alt bits.
    movzx r9d,cl
    shr ecx,8
    and ecx,7
    lea rdx,hotModifiers
    movzx r8d,byte ptr [rdx+rcx]
    or r8d,4000h                    ; MOD_NOREPEAT
    mov edx,1
    mov rcx,mainWindow
    jmp RegisterHotKey
registerKey ENDP

; Caller has filled MONITORINFOEX. Return a persistent device path and a display label.
routine describeMonitor,40
    mov dword ptr displayDevice,840
    win EnumDisplayDevicesW,OFFSET monitorInfo+40,0,OFFSET displayDevice,1
    test eax,eax
    jz basicMonitor
    cmp word ptr displayDevice[328],0
    je basicMonitor
    lea rax,displayDevice[328]
    lea rdx,displayDevice[68]
    cmp word ptr [rdx],0
    jne descriptionDone
    lea rdx,monitorInfo[40]
    jmp descriptionDone
basicMonitor:
    lea rax,monitorInfo[40]
    mov rdx,rax
descriptionDone:
finish describeMonitor

routine enumMonitor,48,rbx,rsi,rdi
    mov rsi,rcx
    win readMonitorInfo,rsi
    test eax,eax
    jz enumReturn
    call describeMonitor
    mov rbx,rax
    win controlMessage,201,143h,0,rdx
    test eax,eax
    js enumReturn
    mov rdi,rax
    win controlMessage,201,151h,rdi,rsi
    win lstrcmpiW,OFFSET cfgMonitor,rbx
    test eax,eax
    jnz enumReturn
    mov monitorMatch,rdi
enumReturn:
    mov eax,1
finish enumMonitor

routine listMonitors,40
    win controlMessage,201,14bh,0,0
    win controlMessage,201,143h,0,OFFSET autoText
    mov monitorMatch,0
    win EnumDisplayMonitors,0,0,OFFSET enumMonitor,0
    win controlMessage,201,14eh,monitorMatch,0
finish listMonitors

routine enableSettings,40,rbx,rdi
    mov edi,ecx
    mov ebx,201
settingsLoop:
    win GetDlgItem,mainWindow,rbx
    win EnableWindow,rax,rdi
    inc ebx
    cmp ebx,206
    jbe settingsLoop
finish enableSettings

routine toggleRecording,56
    cmp folderDialog,0
    jne toggleReturn
    cmp uiState,0
    je beginRecording
    cmp uiState,3
    je toggleReturn
    mov uiState,3
    win SetEvent,stopEvent
    win showStatus,OFFSET stoppingText
    jmp toggleReturn
beginRecording:
    win PathIsDirectoryW,OFFSET cfgFolder
    test eax,eax
    jnz pickMonitor
    win showStatus,OFFSET folderError
    jmp toggleReturn
pickMonitor:
    win controlMessage,201,147h,0,0
    test eax,eax
    jle pointerMonitor
    win controlMessage,201,150h,rax,0
    jmp readMonitor
pointerMonitor:
    win GetCursorPos,OFFSET mousePoint
    win MonitorFromPoint,mousePoint,2
readMonitor:
    win readMonitorInfo,rax
    test eax,eax
    jnz gotRect
    call listMonitors
    win showStatus,OFFSET monitorError
    jmp toggleReturn
gotRect:
    mov monitorHz,60
    mov word ptr displayMode[68],220
    win EnumDisplaySettingsW,OFFSET monitorInfo+40,-1,OFFSET displayMode
    test eax,eax
    jz monitorRateReady
    mov eax,dword ptr displayMode[184]
    cmp eax,2
    jb monitorRateReady
    cmp eax,1000
    ja monitorRateReady
    mov monitorHz,eax
monitorRateReady:
    movdqu xmm0,xmmword ptr monitorInfo[4]
    movdqu xmmword ptr captureRect,xmm0
    win ResetEvent,stopEvent
    mov uiState,1
    win enableSettings,0
    win mainSetDlgItemTextW,,208,OFFSET stopText
    win showStatus,OFFSET startingText
    mov eax,captureRect[8]
    sub eax,30
    mov edx,captureRect[4]
    add edx,12
    win SetWindowPos,dotWindow,-1,rax,rdx,16,16,50h
    win CreateThread,0,0,OFFSET recordWorker,0,0,0
    mov workerHandle,rax
    test rax,rax
    jnz toggleReturn
    call GetLastError
    or eax,80070000h
    mov workerError,eax
    win mainPostMessageW,,8003h,0,0
toggleReturn:
finish toggleRecording

routine durationStatus,48,rbx,rsi,rdi
    cmp uiState,2
    jne durationReturn
    call clock100ns
    sub rax,epoch
    xor edx,edx
    mov ecx,10000000
    div rcx
    xor edx,edx
    mov ecx,60
    div rcx
    mov ebx,edx
    xor edx,edx
    div rcx
    mov edi,edx
    mov esi,sourceMask
    shl esi,8
    lea rcx,sourceStatus
    add rsi,rcx
    win wsprintfW,OFFSET uiText,OFFSET recTip,rax,rdi,rbx,rsi
    win showStatus,OFFSET uiText
durationReturn:
finish durationStatus

routine recordingDone,40
    win KillTimer,mainWindow,1
    cmp workerHandle,0
    je doneUI
    win WaitForSingleObject,workerHandle,-1
    win CloseHandle,workerHandle
    mov workerHandle,0
doneUI:
    mov uiState,0
    win ShowWindow,dotWindow,0
    win enableSettings,1
    win mainSetDlgItemTextW,,208,OFFSET recordText
    cmp workerError,0
    je savedOK
    mov eax,workerError
    win wsprintfW,OFFSET uiText,OFFSET writeError,rax
    win mainShowWindow,,5
    jmp doneStatus
savedOK:
    win wsprintfW,OFFSET uiText,OFFSET savedText,OFFSET outputPath
doneStatus:
    win showStatus,OFFSET uiText
    cmp exitPending,0
    je doneReturn
    win DestroyWindow,mainWindow
doneReturn:
finish recordingDone

routine trayMenu,64,rbx,rsi,rdi
    call CreatePopupMenu
    test rax,rax
    jz trayReturn
    mov rsi,rax
    lea rax,recordText
    cmp uiState,0
    je menuLabel
    lea rax,stopText
menuLabel:
    win AppendMenuW,rsi,0,208,rax
    win AppendMenuW,rsi,0,211,OFFSET openText
    win AppendMenuW,rsi,0,210,OFFSET quitText
    win GetCursorPos,OFFSET mousePoint
    win SetForegroundWindow,mainWindow
    movsxd rdi,dword ptr mousePoint
    movsxd rbx,dword ptr mousePoint[4]
    win TrackPopupMenu,rsi,182h,rdi,rbx,0,mainWindow,0
    mov ebx,eax
    win DestroyMenu,rsi
    win mainPostMessageW,,0,0,0
    test ebx,ebx
    jz trayReturn
    win mainPostMessageW,,111h,rbx,0
trayReturn:
finish trayMenu

routine chooseFolder,40,rsi,rdi
    mov rax,mainWindow
    mov browseInfo,rax
    mov folderDialog,1
    win SHBrowseForFolderW,OFFSET browseInfo
    mov folderDialog,0
    test rax,rax
    jz browseReturn
    mov rsi,rax
    win SHGetPathFromIDListW,rsi,OFFSET uiText
    mov edi,eax
    win CoTaskMemFree,rsi
    test edi,edi
    jz browseReturn
    win lstrcpynW,OFFSET cfgFolder,OFFSET uiText,260
    win mainSetDlgItemTextW,,205,OFFSET cfgFolder
    call savePreferences
browseReturn:
finish chooseFolder

routine initDialog,40,rbx,rdi
    mov loadingUI,1
    mov mainWindow,rcx
    lea rdx,notifyData
    mov dword ptr [rdx],976
    mov [rdx+8],rcx
    mov dword ptr [rdx+16],1         ; uID
    mov dword ptr [rdx+20],7         ; callback, tooltip and icon
    mov dword ptr [rdx+24],8001h
    win SendMessageW,mainWindow,80h,0,iconIdle
    call listMonitors
    xor ebx,ebx
resLoop:
    lea rdi,nativeText
    test ebx,ebx
    jz addResolution
    lea rax,resLimits
    mov eax,[rax+rbx*4]
    win wsprintfW,OFFSET uiText,OFFSET limitText,rax
    lea rdi,uiText
addResolution:
    win controlMessage,202,143h,0,rdi
    inc ebx
    cmp ebx,resCount
    jb resLoop
    xor ebx,ebx
fpsLoop:
    lea rax,fpsTable
    mov eax,[rax+rbx*4]
    lea rdi,refreshText
    test eax,eax
    jz addRate
    win wsprintfW,OFFSET uiText,OFFSET numberText,rax
    lea rdi,uiText
addRate:
    win controlMessage,203,143h,0,rdi
    inc ebx
    cmp ebx,fpsCount
    jb fpsLoop
    mov eax,cfgRes
    win controlMessage,202,14eh,rax,0
    mov eax,cfgFps
    win controlMessage,203,14eh,rax,0
    mov eax,cfgHot
    win controlMessage,204,401h,rax,0
    win mainSetDlgItemTextW,,205,OFFSET cfgFolder
    win lstrcpynW,OFFSET notifyData+40,OFFSET idleTip,128
    win updateTray,0
    mov trayReady,eax
    test eax,eax
    jnz initShortcut
    win mainSetDlgItemTextW,,207,OFFSET trayError
initShortcut:
    mov ecx,cfgHot
    call registerKey
    mov hotInstalled,eax
    test eax,eax
    jnz initDone
    win mainSetDlgItemTextW,,207,OFFSET hotkeyText
initDone:
    mov loadingUI,0
    mov eax,1
finish initDialog

routine dialogProc,48,rsi
    ; Match the complete UINT before using a handler offset from the static table.
    lea rax,messageTable
    mov r10,rax
    mov esi,(messageTableEnd-messageTable)/4
findMessage:
    movzx r11d,word ptr [r10]
    cmp edx,r11d
    je foundMessage
    add r10,4
    dec esi
    jnz findMessage
    cmp edx,shellMessage
    jne unhandled
    test edx,edx
    je unhandled
    win updateTray,0
    mov trayReady,eax
    test eax,eax
    jz revealWindow
    jmp handled
foundMessage:
    movsx r10,word ptr [r10+2]
    add rax,r10
    jmp rax
messageTable LABEL BYTE
    dw 110h,dialogInit-messageTable
    dw 111h,command-messageTable
    dw 312h,toggle-messageTable
    dw 113h,timer-messageTable
    dw 8001h,trayEvent-messageTable
    dw 8002h,workerStarted-messageTable
    dw 8003h,workerFinished-messageTable
    dw 7eh,displaysChanged-messageTable
    dw 10h,hideWindow-messageTable
    dw 11h,allowShutdown-messageTable
    dw 16h,endSession-messageTable
    dw 2,dialogDestroy-messageTable
messageTableEnd LABEL BYTE
dialogInit:
    call initDialog
    jmp handled
command:
    cmp r8w,208
    je toggle
    cmp r8w,209
    je hideWindow
    cmp r8w,2
    je hideWindow
    cmp r8w,210
    je quitWindow
    cmp r8w,211
    je revealWindow
    cmp loadingUI,0
    jne unhandled
    cmp uiState,0
    jne unhandled
    cmp r8w,206
    je browseFolder
    mov eax,r8d
    shr eax,16
    cmp r8w,204
    je hotChanged
    cmp eax,1
    jne unhandled
    movzx esi,r8w
    cmp esi,201
    jb unhandled
    cmp esi,203
    ja unhandled
    win controlMessage,rsi,147h,0,0
    test eax,eax
    js unhandled
    cmp esi,201
    je monitorChanged
    cmp esi,202
    jne fpsChanged
    mov cfgRes,eax
    jmp persist
fpsChanged:
    mov cfgFps,eax
    jmp persist
monitorChanged:
    mov cfgMonitor,0
    test eax,eax
    jz persist
    win controlMessage,201,150h,rax,0
    win readMonitorInfo,rax
    test eax,eax
    jz persist
    call describeMonitor
    win lstrcpynW,OFFSET cfgMonitor,rax,128
persist:
    call savePreferences
    jmp handled
hotChanged:
    cmp eax,300h                     ; EN_CHANGE
    jne unhandled
    win controlMessage,204,402h,0,0
    test al,al
    jz handled
    mov esi,eax
    win UnregisterHotKey,mainWindow,1
    win registerKey,rsi
    mov hotInstalled,eax
    test eax,eax
    jz restoreKey
    mov cfgHot,esi
    win showStatus,OFFSET readyText
    jmp persist
restoreKey:
    mov ecx,cfgHot
    call registerKey
    mov hotInstalled,eax
    mov loadingUI,1
    mov eax,cfgHot
    win controlMessage,204,401h,rax,0
    mov loadingUI,0
    win showStatus,OFFSET hotkeyText
    jmp handled
browseFolder:
    call chooseFolder
    jmp handled
toggle:
    call toggleRecording
    jmp handled
timer:
    call durationStatus
    jmp handled
workerStarted:
    cmp uiState,1
    jne handled
    mov uiState,2
    win SetTimer,mainWindow,1,1000,0
    call durationStatus
    jmp handled
workerFinished:
    call recordingDone
    jmp handled
displaysChanged:
    cmp uiState,0
    je refreshNow
    ; Finalize before refreshing monitor handles.
    cmp uiState,3
    je refreshNow
    call toggleRecording
refreshNow:
    call listMonitors
    jmp handled
trayEvent:
    cmp r9w,205h
    je contextMenu
    cmp r9w,202h
    je revealWindow
    jmp unhandled
contextMenu:
    call trayMenu
    jmp handled
revealWindow:
    win mainShowWindow,,9
    win SetForegroundWindow,mainWindow
    jmp handled
hideWindow:
    cmp trayReady,0
    je minimizeWindow
    win mainShowWindow,,0
    jmp handled
minimizeWindow:
    win mainShowWindow,,6
    jmp handled
allowShutdown:
    cmp workerHandle,0
    je handled
    win SetEvent,stopEvent
    win WaitForSingleObject,workerHandle,-1
    jmp handled
endSession:
    test r8d,r8d
    jz handled
quitWindow:
    cmp uiState,0
    je destroyNow
    mov exitPending,1
    cmp uiState,3
    je handled
    call toggleRecording
    jmp handled
destroyNow:
    win DestroyWindow,mainWindow
    jmp handled
dialogDestroy:
    win UnregisterHotKey,mainWindow,1
    win updateTray,2
    win PostQuitMessage,0
handled:
    mov eax,1
    jmp dialogReturn
unhandled:
    xor eax,eax
dialogReturn:
finish dialogProc

dotProc PROC
    xor eax,eax
    cmp edx,136h                      ; WM_CTLCOLORDLG
    cmove rax,dotBrush
    ret
dotProc ENDP

routine entry,56,rsi,rdi
    lea rsi,uiStrings
    lea rdi,utf8Strings
loadStrings:
    win MultiByteToWideChar,65001,8,rdi,-1,rsi,128
    test eax,eax
    jz startupFailed
nextString:
    cmp byte ptr [rdi],0
    lea rdi,[rdi+1]
    jne nextString
    add rsi,256
    cmp byte ptr [rdi],0
    jne loadStrings
    win SetProcessDpiAwarenessContext,-4
    win CreateMutexW,0,0,OFFSET mutexText
    mov instanceMutex,rax
    call GetLastError
    cmp eax,183
    jne startup
    win MessageBoxW,0,OFFSET alreadyText,OFFSET titleText,40h
    win ExitProcess,0
startup:
    win CoInitializeEx,0,2
    failed startupFailed
    win InitCommonControlsEx,OFFSET controlsInit
    win SHGetFolderPathW,0,1ch,0,0,OFFSET iniPath
    failed startupFailed
    win PathAppendW,OFFSET iniPath,OFFSET iniFile
    test eax,eax
    jz startupFailed
    win GetPrivateProfileStructW,OFFSET sectionText,OFFSET settingsText,OFFSET configBegin,configBytes,OFFSET iniPath
    test eax,eax
    jz defaults
    mov cfgFolder[518],0
    mov cfgMonitor[254],0
    cmp cfgRes,resCount
    jae defaults
    cmp cfgFps,fpsCount
    jae defaults
    test cfgHot,0ffh
    jz defaults
    win PathIsRelativeW,OFFSET cfgFolder
    test eax,eax
    jz haveSettings
defaults:
    mov cfgRes,7
    mov cfgFps,4
    mov cfgHot,352h
    mov cfgMonitor,0
    win SHGetFolderPathW,0,800eh,0,0,OFFSET cfgFolder
    failed startupFailed
haveSettings:
    win CreateEventW,0,1,0,0
    test rax,rax
    jz startupFailed
    mov stopEvent,rax
    win RegisterWindowMessageW,OFFSET systemTaskbar
    mov shellMessage,eax
    win circleIcon,0fffaba1dh
    test rax,rax
    jz startupFailed
    mov iconIdle,rax
    win circleIcon,0ffec3b40h
    test rax,rax
    jz startupFailed
    mov iconActive,rax
    win CreateSolidBrush,403bech
    mov dotBrush,rax
    win CreateDialogParamW,OFFSET __ImageBase,102,0,OFFSET dotProc,0
    test rax,rax
    jz startupFailed
    mov dotWindow,rax
    win CreateEllipticRgn,0,0,16,16
    win SetWindowRgn,dotWindow,rax,0
    win SetWindowDisplayAffinity,dotWindow,11h
    win CreateDialogParamW,OFFSET __ImageBase,101,0,OFFSET dialogProc,0
    test rax,rax
    jz startupFailed
    cmp trayReady,0
    je showStartup
    cmp hotInstalled,0
    jne messageLoop
showStartup:
    win mainShowWindow,,5
messageLoop:
    win GetMessageW,OFFSET messageData,0,0,0
    test eax,eax
    jle appExit
    win IsDialogMessageW,mainWindow,OFFSET messageData
    test eax,eax
    jnz messageLoop
    win TranslateMessage,OFFSET messageData
    win DispatchMessageW,OFFSET messageData
    jmp messageLoop
appExit:
    win DestroyWindow,dotWindow
    win DestroyIcon,iconActive
    win DestroyIcon,iconIdle
    win DeleteObject,dotBrush
    win CloseHandle,stopEvent
    win CloseHandle,instanceMutex
    call CoUninitialize
    win ExitProcess,0
startupFailed:
    win MessageBoxW,0,OFFSET setupError,OFFSET titleText,10h
    win ExitProcess,1
finish entry
