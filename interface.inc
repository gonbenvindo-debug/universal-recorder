; Notification menu, shortcut editor, preferences and recording indicator.
sizeCommand    EQU 400
rateCommand    EQU 500
monitorCommand EQU 1000
; Widen the built-in English ASCII strings to UTF-16 at startup.
uiString MACRO dest,literal
    LOCAL firstByte
    .const
    firstByte LABEL BYTE
    db literal,0
    IF ($-firstByte) GT 128
        .ERR <UI text exceeds 127 characters>
    ENDIF
    .data?
    dest dw 128 dup(?)
ENDM

.const
englishUI dw 'e','n','-','U','S',0,0
asciiStrings LABEL BYTE
.data?
uiStrings LABEL WORD
uiString titleText, <"Universal Recorder ASM">
uiString stopText, <"Stop recording">
uiString recordText, <"Start recording">
uiString monitorLabel, <"Monitor">
uiString rateLabel, <"Frame rate">
uiString sizeLabel, <"Resolution">
uiString nativeText, <"Native">
uiString autoText, <"Monitor under pointer">
uiString refreshText, <"Match monitor">
uiString pickFolderText, <"Choose recordings folder...">
uiString shortcutText, <"Set keyboard shortcut...">
uiString quitText, <"Exit">
uiString startingText, <"Starting...">
uiString stoppingText, <"Saving MP4...">
uiString idleTip, <"Universal Recorder ASM | Ready">
uiString recTip, <"Recording %02u:%02u:%02u | %s">
sourceStatus LABEL WORD             ; four buffers in sourceMask order
uiString noAudioText, <"No audio device">
uiString systemText, <"System audio only">
uiString micText, <"Microphone only">
uiString bothText, <"System audio and microphone">
uiString limitText, <"%up">
uiString numberText, <"%u">
uiString iniFile, <"UniversalRecorderAsm.ini">
uiString sectionText, <"Recorder">
uiString settingsText, <"Settings">
uiString folderText, <"Recordings folder">
uiString folderLabel, <"&Folder:">
uiString folderHint, <"Expand to see subfolders.">
uiString newFolderText, <"&New folder">
uiString cancelText, <"Cancel">
uiString alreadyText, <"Already running in the system tray.">
uiString hotkeyText, <"Shortcut in use. Choose another.">
uiString folderError, <"Choose an available recordings folder.">
uiString setupError, <"Recorder startup failed.">
uiString writeError, <"Recording error (0x%08X).">
uiString savedText, <"Saved to %s">
uiString systemTaskbar, <"TaskbarCreated">
uiString mutexText, <"Local\UniversalRecorderAsm.UserInterface">
uiString settingsError, <"Could not save settings.">
uiString monitorError, <"Selected monitor unavailable.">
uiString trayError, <"Notification icon unavailable.">
uiString filenamePattern, <"%04u%02u%02u_%02u%02u%02u_%03u.mp4">
.const
    db 0                           ; end of string list
.data?
align 8
iconIdle dq ?
iconActive dq ?
instanceMutex dq ?
dotBrush dq ?
monitorMatch dq ?
activeMenu dq ?
shellMessage dd ?
editing db ?                         ; 1 folder picker, 2 shortcut editor
.data
align 8
monitorItem dd 80,63h,0,0,monitorCommand,0    ; MENUITEMINFOW with text, state, ID and HMONITOR
    dq 7 dup(0)
hotModifiers db 0,4,2,6,1,5,3,7
controlsInit dd 8,40h
browseInfo dq 0,0,OFFSET uiText,OFFSET folderText
    dd 41h,0
    dq OFFSET browseProc,0,0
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

warn PROC
    mov rdx,rcx
    mov rcx,mainWindow
    lea r8,titleText
    mov r9d,30h
    jmp MessageBoxW
warn ENDP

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

routine showStatus,40
    win lstrcpynW,OFFSET notifyData+40,rcx,128
    win updateTray,1
finish showStatus

routine savePreferences,40
    win WritePrivateProfileStructW,OFFSET sectionText,OFFSET settingsText,OFFSET configBegin,configBytes,OFFSET iniPath
    test eax,eax
    jnz saveReturn
    win warn,OFFSET settingsError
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

; A menu handle requests menu entries. Without one, only resolve the saved device path.
routine enumMonitor,32,rbx,rsi,rdi
    mov rdi,r9
    mov rsi,rcx
    call readMonitorInfo
    test eax,eax
    jz enumReturn
    call describeMonitor
    lea rbx,monitorItem
    mov [rbx+56],rdx
    win lstrcmpiW,OFFSET cfgMonitor,rax
    mov dword ptr [rbx+12],0
    test eax,eax
    jne enumAppend
    mov monitorMatch,rsi
    mov byte ptr [rbx+12],8          ; MF_CHECKED
enumAppend:
    test rdi,rdi
    jz enumReturn
    inc dword ptr [rbx+16]
    mov [rbx+48],rsi
    win InsertMenuItemW,rdi,-1,1,rbx
enumReturn:
    mov eax,1
finish enumMonitor

listMonitors PROC
    mov r9,rcx
    and monitorMatch,0
    lea r8,enumMonitor
    xor edx,edx
    xor ecx,ecx
    jmp EnumDisplayMonitors
listMonitors ENDP

routine toggleRecording,56
    cmp editing,0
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
    win warn,OFFSET folderError
    jmp toggleReturn
pickMonitor:
    cmp cfgMonitor,0
    je pointerMonitor
    win listMonitors,0
    mov rax,monitorMatch
    test rax,rax
    jnz readMonitor

pointerMonitor:
    win GetCursorPos,OFFSET mousePoint
    win MonitorFromPoint,mousePoint,2
readMonitor:
    win readMonitorInfo,rax
    test eax,eax
    jnz gotRect
    win warn,OFFSET monitorError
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
    cmp workerError,0
    je savedOK
    mov eax,workerError
    win wsprintfW,OFFSET uiText,OFFSET writeError,rax
    win warn,OFFSET uiText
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

; Add a submenu to the root, disabling it while a recording is active.
routine newSubmenu,40,rbx,rsi
    mov rsi,rcx
    call CreatePopupMenu
    mov rbx,rax
    test rax,rax
    jz subReturn
    xor edx,edx
    cmp uiState,0
    setne dl
    or dl,10h                        ; MF_POPUP
    win AppendMenuW,activeMenu,,rbx,rsi
    test eax,eax
    jnz subReady
    win DestroyMenu,rbx
    xor ebx,ebx
subReady:
    mov rax,rbx
subReturn:
finish newSubmenu

; The zero entry in each numeric table uses the descriptive label (native size or monitor rate).
; RCX submenu title, RDX values, R8 first command, R9 count, followed by format, zero label and selected index.
routine choiceMenu,48,rbx,rsi,rdi
    mov rsi,rdx
    mov ebx,r8d
    add r9d,ebx
    mov [rsp+32],r9d
    add [rsp+128],ebx
    call newSubmenu
    mov rdi,rax
    test rax,rax
    jz choicesDone
choiceLoop:
    mov eax,[rsi]
    mov r9,[rsp+120]
    test eax,eax
    jz choiceLabel
    win wsprintfW,OFFSET uiText,[rsp+112],rax
    lea r9,uiText
choiceLabel:
    xor edx,edx
    cmp ebx,[rsp+128]
    sete dl
    shl edx,3                        ; MF_CHECKED
    win AppendMenuW,rdi,,rbx
    add rsi,4
    inc ebx
    cmp ebx,[rsp+32]
    jb choiceLoop
choicesDone:
finish choiceMenu

routine trayMenu,64,rbx,rsi,rdi
    cmp editing,0
    jne trayReturn
    cmp activeMenu,0
    jne trayReturn
    call CreatePopupMenu
    test rax,rax
    jz trayReturn
    mov activeMenu,rax
    mov rsi,rax
    lea r9,recordText
    lea rax,stopText
    cmp uiState,0
    cmovne r9,rax
    win AppendMenuW,rsi,0,208
    win AppendMenuW,rsi,800h,0,0
    win newSubmenu,OFFSET monitorLabel
    mov rdi,rax
    test rax,rax
    jz closeMenu
    win AppendMenuW,rdi,0,monitorCommand,OFFSET autoText
    lea rbx,monitorItem
    mov byte ptr [rbx+4],63h
    mov dword ptr [rbx+16],monitorCommand
    win listMonitors,rdi
    cmp monitorMatch,0
    jne ratesMenu
    win CheckMenuItem,rdi,monitorCommand,8
ratesMenu:
    mov eax,cfgFps
    win choiceMenu,OFFSET rateLabel,OFFSET fpsTable,rateCommand,fpsCount,OFFSET numberText,OFFSET refreshText,rax
    mov eax,cfgRes
    win choiceMenu,OFFSET sizeLabel,OFFSET resLimits,sizeCommand,resCount,OFFSET limitText,OFFSET nativeText,rax
    xor ebx,ebx
    cmp uiState,0
    setne bl                         ; MF_GRAYED
    win AppendMenuW,rsi,rbx,206,OFFSET pickFolderText
    win AppendMenuW,rsi,rbx,204,OFFSET shortcutText
    win AppendMenuW,rsi,0,210,OFFSET quitText
trackMenu:
    win GetCursorPos,OFFSET mousePoint
    win SetForegroundWindow,mainWindow
    movsxd r8,dword ptr mousePoint
    movsxd r9,dword ptr mousePoint[4]
    win TrackPopupMenu,rsi,182h,,,0,mainWindow,0
    test eax,eax
    jz closeMenu
    mov ebx,eax
    cmp eax,monitorCommand
    jbe postChoice
    mov dword ptr monitorItem[4],20h
    win GetMenuItemInfoW,rdi,rbx,0,OFFSET monitorItem
    test eax,eax
    jz closeMenu
    mov rax,qword ptr monitorItem[48]
    jmp sendChoice
postChoice:
    xor eax,eax
sendChoice:
    win mainPostMessageW,,111h,rbx,rax
closeMenu:
    win DestroyMenu,activeMenu
    and activeMenu,0
    win mainPostMessageW,,0,0,0
trayReturn:
finish trayMenu

; Some Windows installations provide the shell dialog only in the system language.
routine browseProc,32,rsi
    cmp edx,1                        ; BFFM_INITIALIZED
    jne browseEventDone
    mov rsi,rcx
    win SetWindowTextW,rsi,OFFSET titleText
    win SetDlgItemTextW,rsi,3748h,OFFSET folderLabel
    win SetDlgItemTextW,rsi,3749h,OFFSET folderHint
    win SetDlgItemTextW,rsi,3746h,OFFSET newFolderText
    win SetDlgItemTextW,rsi,2,OFFSET cancelText
browseEventDone:
    xor eax,eax
finish browseProc

routine chooseFolder,40,rsi,rdi
    mov rax,mainWindow
    mov browseInfo,rax
    mov editing,1
    win SHBrowseForFolderW,OFFSET browseInfo
    mov editing,0
    test rax,rax
    jz browseReturn
    mov rsi,rax
    win SHGetPathFromIDListW,rsi,OFFSET uiText
    mov edi,eax
    win CoTaskMemFree,rsi
    test edi,edi
    jz browseReturn
    win lstrcpynW,OFFSET cfgFolder,OFFSET uiText,260
    call savePreferences
browseReturn:
finish chooseFolder

routine initDialog,40
    mov mainWindow,rcx
    lea rdx,notifyData
    mov dword ptr [rdx],976
    mov [rdx+8],rcx
    mov dword ptr [rdx+16],1         ; uID
    mov dword ptr [rdx+20],7         ; callback, tooltip and icon
    mov dword ptr [rdx+24],8001h
    win lstrcpynW,OFFSET notifyData+40,OFFSET idleTip,128
    win updateTray,0
    mov trayReady,eax
    mov ecx,cfgHot
    call registerKey
    test eax,eax
    jnz initDone
    win warn,OFFSET hotkeyText
initDone:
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
    jz trayUnavailable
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
    dw 7bh,contextMenu-messageTable
    dw 10h,hideWindow-messageTable
    dw 11h,allowShutdown-messageTable
    dw 16h,endSession-messageTable
    dw 2,dialogDestroy-messageTable
messageTableEnd LABEL BYTE
dialogInit:
    call initDialog
    jmp handled
command:
    cmp r8w,210
    je quitWindow
    cmp r8w,208
    je toggle
    cmp r8w,2
    je hideWindow
    cmp uiState,0
    jne handled
    cmp editing,2
    je shortcutCommand
    cmp editing,0
    jne handled
    cmp r8w,204
    je editShortcut
    cmp r8w,206
    je browseFolder
    movzx esi,r8w
    cmp esi,monitorCommand
    jae monitorChanged
    lea eax,[rsi-rateCommand]
    cmp eax,fpsCount
    jb rateChanged
    sub esi,sizeCommand
    cmp esi,resCount
    jae unhandled
    mov cfgRes,esi
    jmp persist
rateChanged:
    mov cfgFps,eax
    jmp persist
monitorChanged:
    je automaticMonitor
    win readMonitorInfo,r9
    test eax,eax
    jz handled
    call describeMonitor
    win lstrcpynW,OFFSET cfgMonitor,rax,128
    jmp persist
automaticMonitor:
    mov cfgMonitor,0
persist:
    call savePreferences
    jmp handled
editShortcut:
    mov editing,2
    mov eax,cfgHot
    win SendDlgItemMessageW,mainWindow,204,401h,rax,0
    win mainShowWindow,,5
    win SetForegroundWindow,mainWindow
    jmp handled
shortcutCommand:
    cmp r8w,1
    jne unhandled
    win SendDlgItemMessageW,mainWindow,204,402h,0,0
    test al,al
    jz handled
    mov esi,eax
    win UnregisterHotKey,mainWindow,1
    win registerKey,rsi
    test eax,eax
    jnz saveShortcut
    mov ecx,cfgHot
    call registerKey
    win warn,OFFSET hotkeyText
    jmp handled
saveShortcut:
    mov cfgHot,esi
    call savePreferences
hideWindow:
    mov editing,0
    win mainShowWindow,,0
    jmp handled
browseFolder:
    call chooseFolder
    jmp handled
toggle:
    cmp activeMenu,0
    je toggleNow
    call EndMenu
toggleNow:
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
    cmp activeMenu,0
    je checkRecording
    call EndMenu
checkRecording:
    cmp uiState,0
    jne toggleNow
    jmp handled
trayEvent:
    cmp r9w,205h                     ; WM_RBUTTONUP
    je contextMenu
    cmp r9w,7bh
    jne unhandled
contextMenu:
    call trayMenu
    jmp handled
trayUnavailable:
    win warn,OFFSET trayError
    jmp quitWindow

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
    mov editing,0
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
    win SetProcessPreferredUILanguages,8,OFFSET englishUI,0 ; MUI_LANGUAGE_NAME
    lea rsi,asciiStrings
    lea rdi,uiStrings
    xor eax,eax
loadStrings:
    mov rdx,rdi
nextChar:
    lodsb
    stosw
    test al,al
    jnz nextChar
    lea rdi,[rdx+256]                ; each UTF-16 buffer holds 128 characters
    cmp byte ptr [rsi],0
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
    jne messageLoop
    win warn,OFFSET trayError
    win DestroyWindow,mainWindow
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
