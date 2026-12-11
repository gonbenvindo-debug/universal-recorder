option casemap:none
EXTERN mixPacket:PROC, mixRing:DWORD, recordWorker:PROC
EXTERN ExitProcess:PROC, RtlLookupFunctionEntry:PROC
EXTERN MonitorFromPoint:PROC, readMonitorInfo:PROC

.const
systemAudio dw 30000,-30000,100,-100
microphone  dw  4000, -4000, 20, -20

.code
check PROC FRAME
    sub rsp,40
    .allocstack 40
    .endprolog

    ; The OS must still find the worker's unwind record after section merging.
    lea rcx,recordWorker
    lea rdx,[rsp+32]
    xor r8d,r8d
    call RtlLookupFunctionEntry
    test rax,rax
    jz failed

    ; GetMonitorInfoW requires a properly aligned MONITORINFOEXW.
    xor ecx,ecx
    mov edx,1                       ; MONITOR_DEFAULTTOPRIMARY
    call MonitorFromPoint
    test rax,rax
    jz mix
    mov rcx,rax
    call readMonitorInfo
    test eax,eax
    jz failed
mix:
    lea rcx,systemAudio
    mov edx,2
    mov r8d,1
    call mixPacket
    lea rcx,microphone
    mov edx,2
    mov r8d,1
    call mixPacket
    cmp mixRing,0                    ; the input starts one frame late
    jne failed
    cmp mixRing[4],80007fffh         ; positive and negative saturation
    jne failed
    cmp mixRing[8],0ff880078h        ; +120 / -120
    jne failed
    xor ecx,ecx
    call ExitProcess
failed:
    mov ecx,1
    call ExitProcess
check ENDP
END
