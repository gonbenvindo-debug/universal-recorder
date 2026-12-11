#define COBJMACROS
#define UNICODE
#include <windows.h>
#include <commctrl.h>
#include <mfapi.h>
#include <mfidl.h>
#include <assert.h>

typedef struct {
    HMONITOR handle;
    WCHAR path[256], name[128];
    UINT numerator, denominator;
} RecorderMonitor;

extern HDSA gMonitors;
extern WCHAR monitorPath[];
void MonitorMenu(HMENU parent);
RecorderMonitor* SelectedMonitor(HMONITOR automatic);
void Microphone_Store(const short* samples, DWORD count, LONGLONG start);
void Microphone_Mix(IMFSample* sample, LONGLONG time, DWORD rate, DWORD channels);
void Microphone_Stop(void);

static void checkMonitors(void)
{
    RecorderMonitor a = { (HMONITOR)1, L"target-a", L"Display A" };
    RecorderMonitor b = { (HMONITOR)2, L"target-b", L"Display B" };
    gMonitors = DSA_Create(sizeof(RecorderMonitor), 2);
    HMENU root = CreatePopupMenu();
    assert(root && gMonitors);
    DSA_AppendItem(gMonitors, &a);
    MonitorMenu(root);
    assert(GetMenuItemCount(root) == 0);

    DSA_AppendItem(gMonitors, &b);
    lstrcpyW(monitorPath, b.path);
    MonitorMenu(root);
    HMENU menu = GetSubMenu(root, 0);
    WCHAR text[128];
    assert(menu && GetMenuItemCount(menu) == 3);
    GetMenuStringW(menu, 0, text, ARRAYSIZE(text), MF_BYPOSITION);
    assert(!lstrcmpW(text, L"Automatic (monitor under the pointer)"));
    GetMenuStringW(menu, 2, text, ARRAYSIZE(text), MF_BYPOSITION);
    assert(!lstrcmpW(text, b.name) && (GetMenuState(menu, 2, MF_BYPOSITION) & MF_CHECKED));
    assert(SelectedMonitor(a.handle)->handle == b.handle);
    DSA_DeleteItem(gMonitors, 1);
    assert(SelectedMonitor(a.handle)->handle == a.handle);
    DSA_AppendItem(gMonitors, &b);
    assert(SelectedMonitor(a.handle)->handle == b.handle);
    monitorPath[0] = 0;
    assert(SelectedMonitor(a.handle)->handle == a.handle);
    DestroyMenu(root);
    DSA_Destroy(gMonitors);
}

static void checkMix(void)
{
    const short playback[] = {100,-100,100,-100,32760,-100,10,-10,10,-10};
    const short expected[] = {100,-100,1100,900,32767,1900,10,-10,-990,-1010};
    IMFSample* sample;
    IMFMediaBuffer* buffer;
    BYTE* bytes;
    assert(SUCCEEDED(CoInitializeEx(NULL, COINIT_MULTITHREADED)));
    assert(SUCCEEDED(MFStartup(MF_VERSION, MFSTARTUP_LITE)));
    assert(SUCCEEDED(MFCreateSample(&sample)));
    assert(SUCCEEDED(MFCreateMemoryBuffer(sizeof(playback), &buffer)));
    assert(SUCCEEDED(IMFMediaBuffer_Lock(buffer, &bytes, NULL, NULL)));
    memcpy(bytes, playback, sizeof(playback));
    IMFMediaBuffer_Unlock(buffer);
    IMFMediaBuffer_SetCurrentLength(buffer, sizeof(playback));
    IMFSample_AddBuffer(sample, buffer);
    IMFSample_SetSampleTime(sample, 0);
    Microphone_Store((short[]){1000, 2000}, 2, 16001);
    Microphone_Store((short[]){0, -1000}, 2, 16003);
    Microphone_Mix(sample, 10000000, 16000, 2);
    assert(SUCCEEDED(IMFMediaBuffer_Lock(buffer, &bytes, NULL, NULL)));
    assert(!memcmp(bytes, expected, sizeof(expected)));
    IMFMediaBuffer_Unlock(buffer);
    Microphone_Stop();
    IMFMediaBuffer_Release(buffer);
    IMFSample_Release(sample);
    MFShutdown();
    CoUninitialize();
}

int main(void)
{
    checkMonitors();
    checkMix();
    return 0;
}
