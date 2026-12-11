; Screen DC and DIB are owned by the recording thread.
.data?
align 8
screenDC dq ?
memoryDC dq ?
screenBitmap dq ?
previousBitmap dq ?
dibPixels dq ?
captureRect dd 4 dup(?)
sourceW dq ?
sourceH dq ?
.data
bitmapInfo dd 40,0,0
    dw 1,32
    dd 0,0,0,0,0,0,0
align 8
cursorInfo dd 24,0
    dq 0
    dd 0,0
.data?
align 8
iconInfo db 32 dup(?)
.data
resLimits dd 0,240,360,480,540,720,900,1080,1440,2160,4320
resCount EQU LENGTHOF resLimits

.code
routine openScreen,48,rbx,rsi,rdi
    mov eax,captureRect[8]
    sub eax,captureRect
    jle screenError
    mov sourceW,rax
    mov rbx,rax
    mov eax,captureRect[12]
    sub eax,captureRect[4]
    jle screenError
    mov sourceH,rax
    cmp rbx,rax
    cmova rbx,rax                   ; shorter edge in either orientation
    mov ecx,cfgRes
    lea rdx,resLimits
    mov esi,[rdx+rcx*4]
    test esi,esi
    jz originalSize
    cmp rsi,rbx
    jb scaleEdges
originalSize:
    mov rsi,rbx
scaleEdges:
    win MulDiv,sourceH,rsi,rbx
    mov rdi,rax
    win MulDiv,sourceW,rsi,rbx
    and eax,-2
    lea edx,[rax-2]
    cmp edx,16382                   ; accept even dimensions from 2 through 16384
    ja screenError
    mov frameW,rax
    mov bitmapInfo[4],eax
    and edi,-2
    lea edx,[rdi-2]
    cmp edx,16382                   ; accept even dimensions from 2 through 16384
    ja screenError
    mov frameH,rdi
    mov bitmapInfo[8],edi
    imul rax,rdi
    shl rax,2
    mov frameBytes,rax
    win GetDC,0
    test rax,rax
    jz screenError
    mov screenDC,rax
    win CreateCompatibleDC,rax
    test rax,rax
    jz screenError
    mov memoryDC,rax
    win CreateDIBSection,screenDC,OFFSET bitmapInfo,0,OFFSET dibPixels,0,0
    test rax,rax
    jz screenError
    mov screenBitmap,rax
    win SelectObject,memoryDC,rax
    test rax,rax
    jz screenError
    mov previousBitmap,rax
    win SetStretchBltMode,memoryDC,4
    xor eax,eax
    jmp openScreenReturn
screenError:
    mov eax,80004005h
openScreenReturn:
finish openScreen

routine closeScreen,40
    mov rdx,previousBitmap
    test rdx,rdx
    je freeBitmap
    win SelectObject,memoryDC,rdx
freeBitmap:
    mov rcx,screenBitmap
    test rcx,rcx
    je freeMemoryDC
    win DeleteObject,rcx
freeMemoryDC:
    mov rcx,memoryDC
    test rcx,rcx
    je freeScreenDC
    win DeleteDC,rcx
freeScreenDC:
    mov rdx,screenDC
    test rdx,rdx
    je closeScreenReturn
    win ReleaseDC,0,rdx
closeScreenReturn:
    xor eax,eax
    mov previousBitmap,rax
    mov screenBitmap,rax
    mov memoryDC,rax
    mov screenDC,rax
finish closeScreen

routine captureFrame,96,rbx,rsi,rdi
    movsxd rsi,captureRect
    movsxd rdi,captureRect[4]
    win StretchBlt,memoryDC,0,0,frameW,frameH,screenDC,rsi,rdi,sourceW,sourceH,40cc0020h
    test eax,eax
    jz frameError
    win GetCursorInfo,OFFSET cursorInfo
    test eax,eax
    jz pixelsReady
    test cursorInfo[4],1
    jz pixelsReady
    win GetIconInfo,qword ptr cursorInfo[8],OFFSET iconInfo
    test eax,eax
    jz pixelsReady
    mov eax,cursorInfo[16]
    sub eax,esi
    sub eax,dword ptr iconInfo[4]
    win MulDiv,rax,frameW,sourceW
    movsxd rsi,eax
    mov eax,cursorInfo[20]
    sub eax,edi
    sub eax,dword ptr iconInfo[8]
    win MulDiv,rax,frameH,sourceH
    movsxd rdi,eax
    win GetSystemMetrics,13
    win MulDiv,rax,frameW,sourceW
    mov ebx,eax
    win GetSystemMetrics,14
    win MulDiv,rax,frameH,sourceH
    win DrawIconEx,memoryDC,rsi,rdi,qword ptr cursorInfo[8],rbx,rax,0,0,3
    win DeleteObject,qword ptr iconInfo[16]
    cmp qword ptr iconInfo[24],0
    je pixelsReady
    win DeleteObject,qword ptr iconInfo[24]
pixelsReady:
    call GdiFlush
    xor eax,eax
    jmp frameReturn
frameError:
    mov eax,80004005h
frameReturn:
finish captureFrame
