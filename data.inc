# Windows identifiers, UTF-16 strings, shader programs and recorder state.
    .macro wstr text
        .irpc char,"\text"
            .ascii "\char\()\000"
        .endr
        .short 0
    .endm
    .section .rdata,"dr"
    .p2align 2, 0x0
IID_IDXGIAdapter:
    .long 605153249
    .short 4780
    .short 19663
    .ascii "\275\024\227\230\350SM\300"
    .p2align 2, 0x0
IID_IDXGIFactory:
    .long 2071029484
    .short 8647
    .short 17582
    .ascii "\262\032\311\2562\032\343i"
    .p2align 2, 0x0
IID_IDXGIDevice:
    .long 1424783354
    .short 4983
    .short 17638
    .ascii "\2142\210\375_D\310L"
    .p2align 2, 0x0
IID_ID3D11Texture2D:
    .long 1863690994
    .short 53768
    .short 20105
    .ascii "\232\264H\2255\323O\234"
    .p2align 4, 0x0
RuntimeClass_Windows_Graphics_Capture_Direct3D11CaptureFramePool:
    wstr "Windows.Graphics.Capture.Direct3D11CaptureFramePool"
    .p2align 4, 0x0
RuntimeClass_Windows_Graphics_Capture_GraphicsCaptureItem:
    wstr "Windows.Graphics.Capture.GraphicsCaptureItem"
    .p2align 2, 0x0
IID_IClosable:
    .long 819308585
    .short 32676
    .short 16422
    .ascii "\203\273\327[\256N\251\236"
    .p2align 2, 0x0
IID_IGraphicsCaptureSession2:
    .long 741977664
    .short 32046
    .short 20548
    .ascii "\200N\213g\231\324\317\236"
    .p2align 2, 0x0
IID_IGraphicsCaptureSession3:
    .long 4073576806
    .short 8878
    .short 24225
    .ascii "\225\226:(\223D\303\276"
    .p2align 2, 0x0
IID_IGraphicsCaptureSession5:
    .long 1740696162
    .short 8069
    .short 20577
    .ascii "\222Z#\233\340\254\t\313"
    .p2align 2, 0x0
IID_IGraphicsCaptureSession6:
    .long 3611398710
    .short 48672
    .short 24223
    .ascii "\274\326\304\351\217\326\257\334"
    .p2align 2, 0x0
IID_IGraphicsCaptureItemInterop:
    .long 908650523
    .short 15532
    .short 19552
    .ascii "\267\364#\316\016\f3V"
    .p2align 2, 0x0
IID_IGraphicsCaptureItem:
    .long 2042886491
    .short 12791
    .short 20162
    .ascii "\244dc.\365\323\007`"
    .p2align 2, 0x0
IID_IGraphicsCaptureItemHandler:
    .long 3922071744
    .short 42636
    .short 23513
    .ascii "\200!\205\2114n\356\342"
    .p2align 2, 0x0
IID_IDirect3D11CaptureFramePoolStatics:
    .long 2005140842
    .short 26538
    .short 19795
    .ascii "\256T\020\210\325\250\312!"
    .p2align 2, 0x0
IID_IDirect3D11CaptureFramePoolHandler:
    .long 1370048503
    .short 31183
    .short 23102
    .ascii "\243\245\022\211\317\246\337\350"
    .p2align 2, 0x0
IID_IDirect3DDxgiInterfaceAccess:
    .long 2847133714
    .short 15858
    .short 20195
    .ascii "\270\321\206\225\364W\323\301"
    .p2align 2, 0x0
MFSampleExtension_Discontinuity:
    .long 2631860697
    .short 41200
    .short 17338
    .ascii "\260w\352\240l\275r\212"
    .p2align 2, 0x0
MFT_CATEGORY_VIDEO_ENCODER:
    .long 4154371197
    .short 58693
    .short 17287
    .ascii "\275\356\326G\327\275\344*"
    .p2align 2, 0x0
MFT_ENUM_ADAPTER_LUID:
    .long 490295692
    .short 57888
    .short 19880
    .ascii "\240\177\272\027%R\326\261"
    .p2align 2, 0x0
MFVideoFormat_NV12:
    .long 842094158
    .short 0
    .short 16
    .ascii "\200\000\000\252\0008\233q"
    .p2align 2, 0x0
MFVideoFormat_H264:
    .long 875967048
    .short 0
    .short 16
    .ascii "\200\000\000\252\0008\233q"
    .p2align 2, 0x0
MFAudioFormat_PCM:
    .long 1
    .short 0
    .short 16
    .ascii "\200\000\000\252\0008\233q"
    .p2align 2, 0x0
MF_MT_MAJOR_TYPE:
    .long 1223401870
    .short 63689
    .short 18055
    .ascii "\277\021\nt\311\371j\217"
    .p2align 2, 0x0
MF_MT_SUBTYPE:
    .long 4158868634
    .short 17128
    .short 18196
    .ascii "\267K\313)\327,5\345"
    .p2align 2, 0x0
MF_MT_AUDIO_NUM_CHANNELS:
    .long 937724917
    .short 25694
    .short 19547
    .ascii "\211\336\255\251\342\233ij"
    .p2align 2, 0x0
MF_MT_AUDIO_SAMPLES_PER_SECOND:
    .long 1605298919
    .short 656
    .short 19505
    .ascii "\236\212\3054\366\215\235\272"
    .p2align 2, 0x0
MF_MT_AUDIO_AVG_BYTES_PER_SECOND:
    .long 447444424
    .short 53231
    .short 17692
    .ascii "\253\225\254\003K\216\0271"
    .p2align 2, 0x0
MF_MT_AUDIO_BITS_PER_SAMPLE:
    .long 4074681727
    .short 16634
    .short 18276
    .ascii "\2523\355O-\037\366i"
    .p2align 2, 0x0
MF_MT_FRAME_SIZE:
    .long 374522685
    .short 54962
    .short 16402
    .ascii "\2704r\003\bI\243}"
    .p2align 2, 0x0
MF_MT_FRAME_RATE:
    .long 3294208744
    .short 15660
    .short 20036
    .ascii "\2612\376\345\025l{\260"
    .p2align 2, 0x0
MF_MT_VIDEO_CHROMA_SITING:
    .long 1709122416
    .short 51059
    .short 19507
    .ascii "\252d\204>\006\216\373\f"
    .p2align 2, 0x0
MF_MT_INTERLACE_MODE:
    .long 3799141304
    .short 58998
    .short 18438
    .ascii "\264\262\250\326\357\264L\315"
    .p2align 2, 0x0
MF_MT_TRANSFER_FUNCTION:
    .long 1605434601
    .short 48732
    .short 18741
    .ascii "\250\021\354\203\217\216\355\223"
    .p2align 2, 0x0
MF_MT_VIDEO_PRIMARIES:
    .long 3690718423
    .short 1856
    .short 20192
    .ascii "\201\222\205\n\260\342\0315"
    .p2align 2, 0x0
MF_MT_YUV_MATRIX:
    .long 1042535504
    .short 11381
    .short 19749
    .ascii "\240\016\271\026p\321#'"
    .p2align 2, 0x0
MF_MT_VIDEO_NOMINAL_RANGE:
    .long 3256585957
    .short 47446
    .short 16497
    .ascii "\215\2572^\337\\\253\021"
    .p2align 2, 0x0
MF_MT_AVG_BITRATE:
    .long 540223012
    .short 64269
    .short 19870
    .ascii "\275\r\313\366xl\020."
    .p2align 2, 0x0
MF_MT_MPEG2_PROFILE:
    .long 2910234635
    .short 11612
    .short 19979
    .ascii "\263ud\345 \023p6"
    .p2align 2, 0x0
MF_VIDEO_MAX_MB_PER_SEC:
    .long 3824345603
    .short 54341
    .short 19340
    .ascii "\222\021\2569\r;\240\027"
    .p2align 2, 0x0
MFMediaType_Audio:
    .long 1935963489
    .short 0
    .short 16
    .ascii "\200\000\000\252\0008\233q"
    .p2align 2, 0x0
MFMediaType_Video:
    .long 1935960438
    .short 0
    .short 16
    .ascii "\200\000\000\252\0008\233q"
    .p2align 2, 0x0
CLSID_MMDeviceEnumerator:
    .long 3168666517
    .short 58671
    .short 18044
    .ascii "\216=\304W\222\221i."
    .p2align 2, 0x0
IID_IMMDeviceEnumerator:
    .long 2841011410
    .short 38420
    .short 20277
    .ascii "\247F\336\215\2666\027\346"
    .p2align 2, 0x0
IID_IAudioClient:
    .long 481930572
    .short 56314
    .short 19506
    .ascii "\261x\302\365h\247\003\262"
    .p2align 2, 0x0
IID_IAudioCaptureClient:
    .long 3366829412
    .short 59166
    .short 18592
    .ascii "\244\336\030\\9\\\323\027"
    .p2align 2, 0x0
FOLDERID_Videos:
    .long 412654365
    .short 39349
    .short 17755
    .ascii "\204\034\253|t\344\335\374"
    .p2align 4, 0x0
ResizePassHShaderBytes:
    .incbin "build/ResizePassH.dcs"
.set ResizePassHLength, . - ResizePassHShaderBytes
    .p2align 4, 0x0
ResizePassVShaderBytes:
    .incbin "build/ResizePassV.dcs"
.set ResizePassVLength, . - ResizePassVShaderBytes
    .p2align 4, 0x0
ConvertSinglePassShaderBytes:
    .incbin "build/ConvertSinglePass.dcs"
.set ConvertSinglePassLength, . - ConvertSinglePassShaderBytes
    .p2align 2, 0x0
IID_ID3D11Multithread:
    .long 2608745984
    .short 13356
    .short 16646
    .ascii "\241\237O'\004\366\211\360"
    .p2align 2, 0x0
MF_TRANSFORM_ASYNC_UNLOCK:
    .long 3848695147
    .short 13346
    .short 20150
    .ascii "\244!\332}\261\370\342\007"
    .p2align 2, 0x0
MF_TRANSCODE_CONTAINERTYPE:
    .long 353366591
    .short 19132
    .short 18315
    .ascii "\254O\341\221o\272\034\312"
    .p2align 2, 0x0
MFTranscodeContainerType_MPEG4:
    .long 3698118749
    .short 47568
    .short 16623
    .ascii "\2755\372b,\032\262\212"
    .p2align 2, 0x0
MF_SINK_WRITER_DISABLE_THROTTLING:
    .long 146294232
    .short 11124
    .short 19198
    .ascii "\235S\276\026\322\325\256O"
    .p2align 2, 0x0
MF_SINK_WRITER_D3D_MANAGER:
    .long 3967954338
    .short 57833
    .short 19241
    .ascii "\240\330V<q\237Ri"
    .p2align 2, 0x0
MF_READWRITE_ENABLE_HARDWARE_TRANSFORMS:
    .long 2788469020
    .short 33323
    .short 16825
    .ascii "\244\224M\344d6\022\260"
    .p2align 2, 0x0
IID_IDXGIFactory6:
    .long 3249957199
    .short 65289
    .short 17577
    .ascii "\260<w\220\n\n\035\027"
    .data
    .globl NvOptimusEnablement
    .p2align 2, 0x0
NvOptimusEnablement:
    .long 1
    .section .rdata,"dr"
    .p2align 1, 0x0
textEnUs:
    wstr "en-US"
    .short 0
    .p2align 1, 0x0
textUniversalrecordertray:
    wstr "UniversalRecorderTray"
    .p2align 1, 0x0
textUniversalRecorder:
    wstr "Universal Recorder"
    .p2align 1, 0x0
textUniversalRecorderRequiresWindows10Version2004:
    wstr "Universal Recorder requires Windows 10 version 2004 or later."
    .lcomm gConfigPath,520,16
    .p2align 1, 0x0
textUniversalRecorderIni:
    wstr "Universal Recorder.ini"
    .bss
    .p2align 2
gConfig:
    .zero 520                         # output folder, MAX_PATH UTF-16 characters
monitorPath:
    .zero 512
maxVideoWidth:
    .zero 4
maxVideoHeight:
    .zero 4
maxVideoFPS:
    .zero 4
recordingShortcut:
    .zero 4
    .zero 4                         # hardware encoder preference
    .section .rdata,"dr"
    .lcomm gCapture,144,8
    .lcomm gEncoder,680,8
    .lcomm gTickFreq,8,8
    .p2align 1, 0x0
textUniversalrecorderdot:
    wstr "UniversalRecorderDot"
    .lcomm gDot,8,8
    .p2align 1, 0x0
textCouldNotHideTheRecordingIndicatorFrom:
    wstr "Could not hide the recording indicator from the video."
    .lcomm gIdleIcon,8,8
    .lcomm gActiveIcon,8,8
    .p2align 1, 0x0
textTaskbarcreated:
    wstr "TaskbarCreated"
    .lcomm WM_TASKBARCREATED,4,4
    .lcomm gWindow,8,8
    .p2align 1, 0x0
textTheRecordingShortcutIsAlreadyInUse:
    wstr "The recording shortcut is already in use. Choose another shortcut from the tray menu."
    .lcomm videoMonitor,8,8
    .lcomm videoSizes,8,8
    .lcomm videoWidth,4,8
    .lcomm videoHeight,4,4
    .lcomm refreshNumerator,4,8
    .lcomm refreshDenominator,4,4
    .lcomm gMenu,8,8
    .lcomm gRecording,1,4
    .lcomm gStarted,8,8
    .lcomm gSeconds,4,4
    .lcomm gRecordingStarted,1,4
    .lcomm gDialogOpen,1,4
    .p2align 1, 0x0
textEmpty:
    .zero 2
    .p2align 1, 0x0
textStopRecording:
    wstr "Stop recording"
    .p2align 1, 0x0
textStartRecording:
    wstr "Start recording"
    .lcomm gRecordingMonitor,8,8
    .p2align 1, 0x0
textChooseRecordingsFolder:
    wstr "Choose recordings folder..."
    .p2align 1, 0x0
textSetKeyboardShortcut:
    wstr "Set keyboard shortcut..."
    .p2align 1, 0x0
textExit:
    wstr "Exit"
    .bss
    .p2align 3
gMonitors:
    .zero 8
    .section .rdata,"dr"
    .p2align 1, 0x0
textMonitor:
    wstr "Monitor"
    .p2align 1, 0x0
textThisSettingCouldNotBeSavedIt:
    wstr "This setting could not be saved. It will apply to this session only."
    .p2align 1, 0x0
textVideosize:
    wstr "VideoSize"
    .p2align 4, 0x0
gFps:
    .long 5
    .long 10
    .long 15
    .long 20
    .long 24
    .long 25
    .long 30
    .long 48
    .long 50
    .long 60
    .long 72
    .long 75
    .long 90
    .long 100
    .long 120
    .long 144
    .long 165
    .long 180
    .long 200
    .long 240
    .long 300
    .long 360
    .long 480
    .long 0
    .p2align 1, 0x0
textVideofps:
    wstr "VideoFPS"
    .lcomm gRecordingState,4,4
    .lcomm gHasPlayback,4,4
    .lcomm gAudio,96,8
    .p2align 1, 0x0
textWindowsCouldNotFinishWritingTheMp4:
    wstr "Windows could not finish writing the MP4 file."
    .lcomm gMic,65568,8
    .p2align 1, 0x0
textTheMicrophoneStoppedSendingAudio:
    wstr "The microphone stopped sending audio."
    .lcomm gNextAudioFrame,8,8
    .data
    .p2align 3, 0x0
EncoderAudioBufferVtbl:
    .quad EncoderAudioBuffer__QueryInterface
    .quad EncoderAudioBuffer__AddRef
    .quad EncoderAudioBuffer__Release
    .quad EncoderAudioBuffer__Lock
    .quad EncoderAudioBuffer__Unlock
    .quad EncoderAudioBuffer__GetCurrentLength
    .quad EncoderAudioBuffer__SetCurrentLength
    .quad EncoderAudioBuffer__GetMaxLength
    .section .rdata,"dr"
    .p2align 1, 0x0
textRecording:
    wstr "Recording"
    .p2align 1, 0x0
textLastRecording:
    wstr "Last recording"
    .p2align 1, 0x0
textLs02u02u02u:
    wstr "%ls  %02u:%02u:%02u"
    .p2align 1, 0x0
textAutomaticMonitorUnderThePointer:
    wstr "Automatic (monitor under the pointer)"
    .p2align 1, 0x0
textD:
    wstr " (%d)"
    .p2align 1, 0x0
textUFps:
    wstr "%u FPS"
    .p2align 1, 0x0
textU02uFpsDisplayRefreshRate:
    wstr "%u.%02u FPS (display refresh rate)"
    .p2align 1, 0x0
textUFpsDisplayRefreshRate:
    wstr "%u FPS (display refresh rate)"
    .p2align 1, 0x0
textUU:
    # "%u × %u"
    .short 37, 117, 32, 215, 32, 37, 117, 0
    .p2align 1, 0x0
textFps:
    wstr "FPS"
    .p2align 1, 0x0
textResolution:
    wstr "Resolution"
    .p2align 4, 0x0
LoadVideoModes.shortEdges:
    .long 240
    .long 360
    .long 480
    .long 540
    .long 720
    .long 900
    .long 1080
    .long 1440
    .long 2160
    .long 4320
    .p2align 1, 0x0
textError:
    wstr "Error"
    .p2align 1, 0x0
textCouldNotCreateTheDirect3d11Device:
    wstr "Could not create the Direct3D 11 device."
    .p2align 1, 0x0
textNoSupportedH264FormatIsAvailable:
    wstr "No supported H.264 format is available for this monitor."
    .p2align 1, 0x0
textCouldNotRecordTheSelectedMonitor:
    wstr "Could not record the selected monitor."
    .p2align 1, 0x0
textCouldNotStartRecording:
    wstr "Could not start recording"
    .p2align 1, 0x0
textCouldNotCreateTheRecordingsFolder:
    wstr "Could not create the recordings folder."
    .p2align 1, 0x0
text04u02u02u02u02u02u03u:
    wstr "%04u%02u%02u_%02u%02u%02u_%03u.mp4"
    .lcomm gRecordingPath,520,16
    .p2align 1, 0x0
textChooseADifferentFolderToSaveThe:
    wstr "Choose a different folder to save the recording."
    .lcomm gRecordingLimitFramerate,4,4
    .p2align 1, 0x0
textNoMicrophoneOrSystemAudioIsAvailable:
    wstr "No microphone or system audio is available."
    .p2align 1, 0x0
textMicrophoneUnavailableRecordingSystemAudioOnly:
    wstr "Microphone unavailable. Recording system audio only."
    .p2align 1, 0x0
textSystemAudioUnavailableRecordingTheMicrophoneOnly:
    wstr "System audio unavailable. Recording the microphone only."
    .lcomm gRecordingNextEncode,8,8
    .lcomm gRecordingLastFrame,8,8
    .p2align 1, 0x0
textProAudio:
    wstr "Pro Audio"
    .p2align 3, 0x0
.L__const.Microphone_Start.mode:
    .short 3
    .short 0
    .short 0
    .short 0
    .long 5
    .zero 12
    .p2align 3, 0x0
.L__const.Microphone_Start.enabled:
    .short 11
    .short 0
    .short 0
    .short 0
    .short 65535
    .zero 14
    .p2align 2, 0x0
MFPKEY_WMAAECMA_SYSTEM_MODE:
    .long 1867695463
    .short 864
    .short 19410
    .ascii "\226\027\314\277\024!\3119"
    .long 2
    .p2align 2, 0x0
MFPKEY_WMAAECMA_DMO_SOURCE_MODE:
    .long 1867695463
    .short 864
    .short 19410
    .ascii "\226\027\314\277\024!\3119"
    .long 3
.L__const.Microphone_Start.format:
    .short 1
    .short 1
    .long 16000
    .long 32000
    .short 2
    .short 16
    .short 0
    .p2align 1, 0x0
textCannotCreateOutputMp4File:
    wstr "Cannot create output mp4 file!"
    .p2align 1, 0x0
textCannotConfigureVideoEncoder:
    wstr "Cannot configure video encoder!"
    .p2align 1, 0x0
textCannotConfigureVideoEncoderInput:
    wstr "Cannot configure video encoder input!"
    .p2align 3, 0x0
.L__const.Encoder_Start.mode:
    .short 19
    .short 0
    .short 0
    .short 0
    .long 3
    .zero 12
    .p2align 3, 0x0
.L__const.Encoder_Start.quality:
    .short 19
    .short 0
    .short 0
    .short 0
    .long 95
    .zero 12
    .p2align 3, 0x0
.L__const.Encoder_Start.LowLatency:
    .short 11
    .short 0
    .short 0
    .short 0
    .zero 16
    .p2align 3, 0x0
.L__const.Encoder_Start.Bframes:
    .short 19
    .short 0
    .short 0
    .short 0
    .long 2
    .zero 12
.L__const.Encoder_Start.Format:
    .short 1
    .short 2
    .long 48000
    .long 0
    .short 0
    .short 16
    .short 0
    .p2align 2, 0x0
.Lconstinit:
    .long 5648
    .short 0
    .short 16
    .ascii "\200\000\000\252\0008\233q"
    .long 61868
    .short 0
    .short 16
    .ascii "\200\000\000\252\0008\233q"
    .p2align 1, 0x0
textCannotConfigureAudioEncoderOutput:
    wstr "Cannot configure audio encoder output!"
    .p2align 1, 0x0
textCannotConfigureAudioEncoderInput:
    wstr "Cannot configure audio encoder input!"
    .p2align 1, 0x0
textCannotStartWritingToMp4File:
    wstr "Cannot start writing to mp4 file!"
    .p2align 2, 0x0
.L__const.Encoder_Start.InputViewDesc:
    .long 87
    .long 4
    .zero 12
    .p2align 2, 0x0
.L__const.TexResize_Create.desc:
    .long 16
    .long 1
    .long 4
    .long 0
    .long 0
    .long 0
    .p2align 2, 0x0
.L__const.TexResize_Create.ViewOutDesc:
    .long 42
    .long 4
    .zero 12
    .p2align 2, 0x0
.L__const.YuvConvert_Create.InputViewDesc:
    .long 87
    .long 4
    .long 0
    .long 4294967295
    .zero 8
    .p2align 4, 0x0
YuvConvert_Create.BT709:
    .long 0x3e59b3d0
    .long 0x3f371759
    .long 0x3d93dd98
    .long 0x00000000
    .long 0xbdeab368
    .long 0xbec55326
    .long 0x3f000000
    .long 0x00000000
    .long 0x3f000000
    .long 0xbee88ce7
    .long 0xbd3b98c8
    .long 0x00000000
    .long 0x3f800000
    .long 0x00000000
    .long 0x3fc9930c
    .long 0x00000000
    .long 0x3f800000
    .long 0xbe3fcb92
    .long 0xbeefaace
    .long 0x00000000
    .long 0x3f800000
    .long 0x3fed844d
    .long 0x00000000
    .long 0x00000000
    .p2align 4, 0x0
YuvConvert_Create.BT601:
    .long 0x3e991687
    .long 0x3f1645a2
    .long 0x3de978d5
    .long 0x00000000
    .long 0xbe2cc921
    .long 0xbea99b6f
    .long 0x3f000000
    .long 0x00000000
    .long 0x3f000000
    .long 0xbed65e46
    .long 0xbda686e8
    .long 0x00000000
    .long 0x3f800000
    .long 0x00000000
    .long 0x3fb374bc
    .long 0x00000000
    .long 0x3f800000
    .long 0xbeb03298
    .long 0xbf36d19e
    .long 0x00000000
    .long 0x3f800000
    .long 0x3fe2d0e5
    .long 0x00000000
    .long 0x00000000
    .p2align 2, 0x0
.L__const.YuvConvert_Create.ConstantBufferDesc:
    .long 96
    .long 1
    .long 4
    .long 0
    .long 0
    .long 0
    .p2align 1, 0x0
textRecordingsFolder:
    wstr "Recordings folder"
    .p2align 1, 0x0
textOutputfolder:
    wstr "OutputFolder"
    .p2align 1, 0x0
textCouldNotSaveTheSelectedFolder:
    wstr "Could not save the selected folder."
    .p2align 1, 0x0
textThatShortcutIsAlreadyInUseChoose:
    wstr "That shortcut is already in use. Choose a different key combination."
    .p2align 1, 0x0
textShortcutmonitor:
    wstr "ShortcutMonitor"
    .p2align 1, 0x0
textThisShortcutCouldNotBeSavedIt:
    wstr "This shortcut could not be saved. It will work for this session only."
    .p2align 1, 0x0
textU:
    wstr "%u"
    .p2align 2, 0x0
.L__const.ScreenCapture_Create.Options:
    .long 12
    .long 2
    .long 0
    .data
    .p2align 3, 0x0
ScreenCapture__OnFrameHandlerVtbl:
    .quad ScreenCapture__FrameQueryInterface
    .quad StaticCallbackRefCount
    .quad StaticCallbackRefCount
    .quad ScreenCapture__FrameInvoke
    .p2align 3, 0x0
ScreenCapture__OnCloseHandlerVtbl:
    .quad ScreenCapture__CloseQueryInterface
    .quad StaticCallbackRefCount
    .quad StaticCallbackRefCount
    .quad ScreenCapture__CloseInvoke
    .p2align 3, 0x0
Encoder__VideoSampleCallbackVtbl:
    .quad Encoder__QueryInterface
    .quad StaticCallbackRefCount
    .quad StaticCallbackRefCount
    .quad Encoder__GetParameters
    .quad Encoder__VideoInvoke
    .p2align 3, 0x0
Encoder__AudioSampleCallbackVtbl:
    .quad Encoder__QueryInterface
    .quad StaticCallbackRefCount
    .quad StaticCallbackRefCount
    .quad Encoder__GetParameters
    .quad Encoder__AudioInvoke
