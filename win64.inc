option casemap:none

; Generate matching Win64 unwind information and restore the saved registers in reverse.
routine MACRO name,space,first,second,third
    name PROC FRAME
    frameSpace = space
    returnFirst TEXTEQU <first>
    returnSecond TEXTEQU <second>
    returnThird TEXTEQU <third>
    FOR regName,<first,second,third>
        IFNB <regName>
            push regName
            .pushreg regName
        ENDIF
    ENDM
    sub rsp,space
    .allocstack space
    .endprolog
ENDM

restoreReg MACRO regName
    IFNB <regName>
        pop regName
    ENDIF
ENDM

finish MACRO name
    add rsp,frameSpace
    %restoreReg returnThird
    %restoreReg returnSecond
    %restoreReg returnFirst
    ret
    name ENDP
ENDM

regarg MACRO dest,lowreg,value
    LOCAL addressExpr
    IFB <value>
        EXITM
    ENDIF
    IFIDNI <dest>,<value>
        EXITM
    ENDIF
    IFIDNI <value>,<0>
        xor lowreg,lowreg
    ELSEIF @InStr(1,<value>,<OFFSET >) EQ 1
        addressExpr SUBSTR <value>,8
        lea dest,addressExpr
    ELSEIF (OPATTR (value)) EQ 24h
        IF (@InStr(1,<value>,<->) NE 1) AND ((HIGH32 (value)) EQ 0)
            mov lowreg,value
        ELSE
            mov dest,value
        ENDIF
    ELSE
        mov dest,value
    ENDIF
ENDM

stackarg MACRO displacement,value
    IFNB <value>
        IF (OPATTR (value)) AND 10h     ; register operand
            mov [rsp+displacement],value
        ELSE
            regarg r11,r11d,value
            mov [rsp+displacement],r11
        ENDIF
    ENDIF
ENDM

; Stack arguments must be saved before assigning the four ABI registers.
args MACRO a,b,c,d,e,f,g,h,i,j,k,l
    stackarg 32,e
    stackarg 40,f
    stackarg 48,g
    stackarg 56,h
    stackarg 64,i
    stackarg 72,j
    stackarg 80,k
    stackarg 88,l
    regarg r9,r9d,d
    regarg r8,r8d,c
    regarg rdx,edx,b
    regarg rcx,ecx,a
ENDM

win MACRO target,a,b,c,d,e,f,g,h,i,j,k,l
    args a,b,c,d,e,f,g,h,i,j,k,l
    call target
ENDM

method MACRO slot,object,b,c,d,e,f,g
    args object,b,c,d,e,f,g
    mov rax,[rcx]
    call qword ptr [rax+8*slot]
ENDM

release MACRO object
    lea rcx,object
    call releaseSlot
ENDM

failed MACRO dest
    test eax,eax
    js dest
ENDM


; Frequently used imports can use a shared linker thunk instead.
winImport MACRO api
    EXTERN __imp_&api:QWORD
    api TEXTEQU <qword ptr [__imp_&api]>
ENDM

EXTERN __ImageBase:BYTE
winImport ExitProcess
winImport CreateEventW
winImport SetEvent
winImport ResetEvent
winImport CreateThread
winImport WaitForSingleObject
winImport CloseHandle
winImport QueryPerformanceFrequency
winImport QueryPerformanceCounter
winImport GetLocalTime
winImport GetLastError
winImport DeleteFileW
EXTERN MulDiv:PROC
winImport GetPrivateProfileStructW
winImport WritePrivateProfileStructW
winImport SetThreadExecutionState
winImport CreateMutexW
winImport CreateDialogParamW
winImport GetMessageW
winImport IsDialogMessageW
winImport TranslateMessage
winImport DispatchMessageW
winImport ShowWindow
winImport SetForegroundWindow
winImport SendDlgItemMessageW
winImport SetWindowTextW
winImport SetDlgItemTextW
winImport MessageBoxW
winImport DestroyWindow
winImport PostQuitMessage
winImport PostMessageW
winImport RegisterHotKey
winImport UnregisterHotKey
winImport RegisterWindowMessageW
winImport CreateIcon
winImport DestroyIcon
winImport CreatePopupMenu
winImport CheckMenuItem
winImport InsertMenuItemW
winImport GetMenuItemInfoW
winImport EndMenu
winImport TrackPopupMenu
winImport AppendMenuW
winImport DestroyMenu
winImport GetCursorPos
winImport MonitorFromPoint
winImport EnumDisplayMonitors
winImport GetMonitorInfoW
winImport GetDC
winImport ReleaseDC
winImport GetCursorInfo
winImport GetIconInfo
winImport DrawIconEx
winImport GetSystemMetrics
winImport SetProcessDpiAwarenessContext
winImport SetWindowPos
winImport SetWindowDisplayAffinity
winImport SetTimer
winImport KillTimer
winImport SetWindowRgn
EXTERN wsprintfW:PROC
winImport lstrcmpiW
winImport lstrcpynW
winImport CreateCompatibleDC
winImport CreateDIBSection
winImport SelectObject
winImport SetStretchBltMode
winImport StretchBlt
winImport DeleteDC
winImport DeleteObject
winImport GdiFlush
winImport CreateEllipticRgn
winImport SHGetFolderPathW
winImport SHBrowseForFolderW
winImport SHGetPathFromIDListW
winImport Shell_NotifyIconW
winImport PathAppendW
winImport PathIsDirectoryW
winImport PathIsRelativeW
winImport InitCommonControlsEx
winImport CoInitializeEx
winImport CoUninitialize
winImport CoCreateInstance
winImport CoTaskMemFree
winImport MFStartup
winImport MFShutdown
winImport MFCreateFile
winImport MFCreateSinkWriterFromURL
winImport MFCreateMediaType
winImport MFCreateMemoryBuffer
winImport MFCreateSample

EXTERN MF_MT_MAJOR_TYPE:BYTE
EXTERN MF_MT_SUBTYPE:BYTE
EXTERN MF_MT_AVG_BITRATE:BYTE
EXTERN MF_MT_INTERLACE_MODE:BYTE
EXTERN MF_MT_FRAME_SIZE:BYTE
EXTERN MF_MT_FRAME_RATE:BYTE
EXTERN MF_MT_PIXEL_ASPECT_RATIO:BYTE
EXTERN MF_MT_DEFAULT_STRIDE:BYTE
EXTERN MF_MT_AUDIO_NUM_CHANNELS:BYTE
EXTERN MF_MT_AUDIO_SAMPLES_PER_SECOND:BYTE
EXTERN MF_MT_AUDIO_AVG_BYTES_PER_SECOND:BYTE
EXTERN MF_MT_AUDIO_BLOCK_ALIGNMENT:BYTE
EXTERN MF_MT_AUDIO_BITS_PER_SAMPLE:BYTE
EXTERN MFMediaType_Video:BYTE
EXTERN MFMediaType_Audio:BYTE
EXTERN MFVideoFormat_H264:BYTE
EXTERN MFVideoFormat_RGB32:BYTE
EXTERN MFAudioFormat_PCM:BYTE
EXTERN MFAudioFormat_AAC:BYTE

winImport SetProcessPreferredUILanguages

winImport EnumDisplayDevicesW
winImport EnumDisplaySettingsW
winImport CreateSolidBrush
