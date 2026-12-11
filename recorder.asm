include win64.inc

.data
fpsTable dd 5,10,15,20,24,25,30,48,50,60,72,75,90,100,120,144,165,180,200,240,300,360,480,0
fpsCount EQU LENGTHOF fpsTable
monitorHz dd 60
.data?
mainWindow dq ?
dotWindow dq ?
workerHandle dq ?
stopEvent dq ?
uiState db ?                 ; 0 idle, 1 starting, 2 recording, 3 stopping
exitPending db ?
align 4
trayReady dd ?
align 8
workerError dd ?
sourceMask dd ?
systemTime dw 8 dup(?)
configBegin LABEL BYTE
cfgRes dd ?
cfgFps dd ?
cfgHot dd ?
cfgMonitor dw 128 dup(?)
cfgFolder dw 260 dup(?)
configBytes EQU (SIZEOF cfgRes + SIZEOF cfgFps + SIZEOF cfgHot + SIZEOF cfgMonitor + SIZEOF cfgFolder)
outputPath dw 350 dup(?)
fileName dw 80 dup(?)

include media.inc
include audio.inc
include capture.inc

.code
routine makeOutputPath,80,rbx,rsi,rdi
    win GetLocalTime,OFFSET systemTime
    movzx esi,systemTime[2]
    movzx edi,systemTime[6]
    movzx ebx,systemTime[8]
    movzx r8d,systemTime[10]
    movzx r9d,systemTime[12]
    movzx edx,systemTime[14]
    movzx eax,systemTime
    win wsprintfW,OFFSET fileName,OFFSET filenamePattern,rax,rsi,rdi,rbx,r8,r9,rdx
    win lstrcpynW,OFFSET outputPath,OFFSET cfgFolder,350
    win PathAppendW,OFFSET outputPath,OFFSET fileName
    test eax,eax
    jnz pathOk
    mov eax,800700ceh
    jmp pathReturn
pathOk:
    xor eax,eax
pathReturn:
finish makeOutputPath

routine recordWorker,48,rbx,rsi,rdi
    xor eax,eax
    mov workerError,eax
    mov fileOwned,al
    mov sinkStarted,al
    xor ebx,ebx                     ; BL becomes 1 after the first written frame
    mov sourceMask,eax
    mov audioCursor,rax
    lea rdi,mixRing
    mov ecx,65536
    rep stosd
    win CoInitializeEx,0,0
    failed comFailed
    win MFStartup,20070h,0
    failed mfFailed
    win QueryPerformanceFrequency,OFFSET clockFreq
    call makeOutputPath
    failed workerFailed
    call openScreen
    failed workerFailed
    mov ecx,cfgFps
    lea rax,fpsTable
    mov eax,[rax+rcx*4]
    test eax,eax
    cmovz eax,monitorHz
    mov frameRate,rax
    mov eax,10000000
    xor edx,edx
    div frameRate
    mov videoDuration,rax
    win CoCreateInstance,OFFSET clsEnumerator,0,1,OFFSET iidEnumerator,OFFSET enumerator
    failed configureSink
    win openEndpoint,OFFSET speakers,0
    mov sourceMask,eax
    win openEndpoint,OFFSET microphone,1
    shl eax,1
    or sourceMask,eax
configureSink:
    release enumerator
    call openWriter
    failed workerFailed
    call clock100ns
    mov epoch,rax
    win SetThreadExecutionState,80000003h
    win mainPostMessageW,,8002h,0,0
    xor edi,edi                     ; next video deadline in 100 ns units
workerLoop:
    call clock100ns
    sub rax,epoch
    mov rsi,rax                     ; elapsed time for this pass
    cmp rax,rdi
    jb pollAudio
    call captureFrame
    failed workerFailed
    xor r8d,r8d
    test bl,bl
    cmovnz r8,rsi
    mov r10d,videoTrack
    win writeSample,dibPixels,frameBytes,r8,videoDuration,r10
    failed workerFailed
    mov bl,1
    mov rax,rsi
    xor edx,edx
    div videoDuration
    inc rax
    imul rax,videoDuration
    mov rdi,rax
pollAudio:
    cmp sourceMask,0
    je workerWait
    call drainInputs
    failed workerFailed
    mov rcx,rsi
    sub rcx,800000                   ; allow for device buffering before committing silence
    jbe workerWait
    call flushAudio
    failed workerFailed
workerWait:
    win WaitForSingleObject,stopEvent,5
    cmp eax,102h
    je workerLoop
    cmp sourceMask,0
    je workerCleanup
    call drainInputs
    failed workerFailed
    call clock100ns
    sub rax,epoch
    win flushAudio,rax
    failed workerFailed
    jmp workerCleanup
workerFailed:
    mov workerError,eax
workerCleanup:
    win closeEndpoint,OFFSET microphone
    win closeEndpoint,OFFSET speakers
    cmp sinkStarted,0
    je releaseSink
    win SetThreadExecutionState,80000000h
    method 11,writer
    test eax,eax
    jns releaseSink
    mov workerError,eax
releaseSink:
    release writer
    release outputStream
    cmp fileOwned,0
    je freeScreen
    test bl,bl
    jne freeScreen
    win DeleteFileW,OFFSET outputPath
freeScreen:
    call closeScreen
    call MFShutdown
    jmp uninitialize
mfFailed:
    mov workerError,eax
uninitialize:
    call CoUninitialize
    jmp notifyDone
comFailed:
    mov workerError,eax
notifyDone:
    win mainPostMessageW,,8003h,0,0
    xor eax,eax
finish recordWorker

include interface.inc
END
