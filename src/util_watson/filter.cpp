// build: ltcg /GS
// The exception filter that has dw20.exe report an internal error.
struct _EXCEPTION_RECORD {
    unsigned long ExceptionCode;
    unsigned long ExceptionFlags;
    _EXCEPTION_RECORD *ExceptionRecord;
    void *ExceptionAddress;
};
struct _EXCEPTION_POINTERS {
    _EXCEPTION_RECORD *ExceptionRecord;
    void *ContextRecord;
};

struct SecurityAttributes { unsigned length; void *descriptor; int inherit; };
struct StartupInfo { unsigned size; char field_4[0x40]; };
struct ProcessInformation { void *process, *thread; unsigned processId, threadId; };

extern "C" {
__declspec(dllimport) void *__stdcall CreateEventW(SecurityAttributes *, int, int, const wchar_t *);
__declspec(dllimport) void *__stdcall CreateMutexW(SecurityAttributes *, int, const wchar_t *);
__declspec(dllimport) void *__stdcall GetCurrentProcess();
__declspec(dllimport) unsigned long __stdcall GetCurrentProcessId();
__declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
__declspec(dllimport) unsigned long __stdcall GetVersion();
__declspec(dllimport) int __stdcall DuplicateHandle(void *, void *, void *, void **, unsigned, int, unsigned);
__declspec(dllimport) int __stdcall CloseHandle(void *);
__declspec(dllimport) int __stdcall SetEvent(void *);
__declspec(dllimport) int __stdcall ReleaseMutex(void *);
__declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void *, unsigned);
__declspec(dllimport) int __stdcall UnmapViewOfFile(void *);
__declspec(dllimport) int __stdcall CreateProcessW(const wchar_t *, wchar_t *, void *, void *, int, unsigned, void *,
                                                   const wchar_t *, StartupInfo *, ProcessInformation *);
__declspec(dllimport) int __cdecl wcsncpy_s(wchar_t *, unsigned, const wchar_t *, unsigned);
__declspec(dllimport) int __cdecl memcpy_s(void *, unsigned, const void *, unsigned);
__declspec(dllimport) int __cdecl swprintf_s(wchar_t *, unsigned, const wchar_t *, ...);
__declspec(dllimport) extern wchar_t *_wpgmptr;
__declspec(dllimport) __declspec(noreturn) void __cdecl exit(int);
void *__cdecl memset(void *, int, unsigned);
}

const unsigned MAX_PATH = 0x104, TRUNCATE = 0xffffffff;
const unsigned PROCESS_ALL_ACCESS = 0x1fffff, WAIT_ABANDONED = 0x80, WAIT_TIMEOUT = 0x102;

// What the error reporting program, dw20.exe, reads from the memory shared with it.
struct WatsonShared {
    unsigned size;                      // 0x00
    unsigned version;                   // 0x04
    unsigned long processId;            // 0x08
    unsigned long threadId;             // 0x0c
    void *exceptionAddress;             // 0x10
    _EXCEPTION_POINTERS *exception;     // 0x14
    void *aliveEvent;                   // 0x18
    int field_1c;
    void *doneEvent;                    // 0x20
    void *mutex;                        // 0x24
    void *process;                      // 0x28
    unsigned field_2c;
    unsigned field_30;
    unsigned field_34;
    unsigned field_38;
    unsigned field_3c;
    int field_40;
    unsigned field_44;
    int field_48;
    unsigned field_4c;
    char field_50[0x208];
    wchar_t module[MAX_PATH];           // 0x258
    char registrationKey[0x104];        // 0x460
    char field_564[0x240];
    wchar_t field_7a4[MAX_PATH];
    char field_9ac[0x1800];
    wchar_t field_21ac[0x38];
    char field_221c[0x9c9c - 0x221c];
};

extern const wchar_t g_100163bc[];      // L""
extern void *g_103fba38;                // the event that dw20.exe sets when it is done
extern void *g_103fba3c;                // the file mapping
extern WatsonShared *g_103fba40;        // its view
extern int g_103fba44;                  // the error-reporting mode switch
extern bool g_103fba48;                 // no type yet
extern SecurityAttributes g_103fba50;
extern StartupInfo g_103fba60;
extern ProcessInformation g_103fbaa4;
extern wchar_t g_103fbab8[MAX_PATH];    // the path of the error reporting program
extern wchar_t g_103fbcc0[MAX_PATH];    // its command line

bool __fastcall ErrorReportingDisabled();
bool sub_10224020();                    // finds the path of the program
bool sub_102240c0();                    // makes the shared memory

// Fills in the shared memory, starts dw20.exe and waits for it as long as it shows that it is alive.
static __forceinline void ReportError(_EXCEPTION_POINTERS *ep, void *alive, void *mutex, void *&process)
{
    WatsonShared *shared = g_103fba40;
    memset(shared, 0, sizeof(WatsonShared));
    shared->process = process;
    g_103fba40->processId = GetCurrentProcessId();
    g_103fba40->threadId = GetCurrentThreadId();
    g_103fba40->doneEvent = g_103fba38;
    g_103fba40->aliveEvent = alive;
    g_103fba40->mutex = mutex;
    g_103fba40->size = sizeof(WatsonShared);
    g_103fba40->version = 0x20000;
    g_103fba40->exception = ep;
    g_103fba40->exceptionAddress = ep->ExceptionRecord->ExceptionAddress;

    bool vista = (unsigned char)GetVersion() >= 6;
    switch (g_103fba44) {
    case 1:
        g_103fba40->field_2c = 0;
        g_103fba40->field_30 = 0;
        break;
    case 2:
        g_103fba40->field_2c = 8;
        g_103fba40->field_30 = !vista;
        break;
    case 3:
        g_103fba40->field_2c = 0;
        g_103fba40->field_30 = !vista;
        break;
    default:
        return;
    }
    g_103fba40->field_34 = 0;
    unsigned bits;                      // an `if`: as a conditional expression it compiles without the branch
    if (g_103fba48)
        bits = 0;
    else
        bits = 0x10;
    g_103fba40->field_38 = bits | 4;
    g_103fba40->field_3c = 0;
    g_103fba40->field_44 = 1;
    g_103fba40->field_4c = (g_103fba48 ? 0x10 : 0) | 1;
    wcsncpy_s(g_103fba40->field_21ac, 0x38, g_100163bc, TRUNCATE);
    wcsncpy_s(g_103fba40->module, MAX_PATH, _wpgmptr, TRUNCATE);
    char key[] = "HKLM\\Software\\Microsoft\\Internet Explorer\\Registration\\DigitalProductID";
    memcpy_s(g_103fba40->registrationKey, sizeof(g_103fba40->registrationKey), key, sizeof(key));
    wcsncpy_s(g_103fba40->field_7a4, MAX_PATH, g_100163bc, TRUNCATE);
    swprintf_s(g_103fbcc0, MAX_PATH, L"dw20.exe -x -s %u", g_103fba3c);

    memset(&g_103fba60, 0, sizeof(g_103fba60));
    g_103fba60.size = sizeof(g_103fba60);
    if (!CreateProcessW(g_103fbab8, g_103fbcc0, 0, 0, 1, 0x4000020, 0, 0, &g_103fba60, &g_103fbaa4))
        return;
    CloseHandle(g_103fbaa4.process);
    CloseHandle(g_103fbaa4.thread);
    bool running = true;
    while (running) {
        if (WaitForSingleObject(g_103fba38, 20000) == 0) {
            if (WaitForSingleObject(alive, 1) == 0)
                running = false;
        } else {
            unsigned long wait = WaitForSingleObject(mutex, 20000);
            if (wait == WAIT_TIMEOUT)
                break;
            if (wait == WAIT_ABANDONED) {
                ReleaseMutex(mutex);
                break;
            }
            if (WaitForSingleObject(g_103fba38, 1) != 0) {
                SetEvent(alive);
                running = false;
            } else if (WaitForSingleObject(alive, 1) == 0) {
                running = false;
            }
            ReleaseMutex(mutex);
        }
    }
}

// Reports the exception once and ends the compiler; 1 when there is no reporting.
// @ 0x10223c60 exact
long __cdecl ErrorReportingFilter(_EXCEPTION_POINTERS *ep)
{
    void *process = 0;
    if (g_103fba38)
        return 1;
    if (ErrorReportingDisabled())
        return 1;
    g_103fba50.length = sizeof(g_103fba50);
    g_103fba50.descriptor = 0;
    g_103fba50.inherit = 1;
    if (!g_103fba40 && !sub_102240c0())
        return 1;
    if (!sub_10224020())
        return 1;
    g_103fba38 = CreateEventW(&g_103fba50, 0, 0, 0);
    void *alive = CreateEventW(&g_103fba50, 0, 0, 0);
    void *mutex = CreateMutexW(&g_103fba50, 0, 0);
    void *self = GetCurrentProcess();
    if (DuplicateHandle(self, self, self, &process, PROCESS_ALL_ACCESS, 1, 0) && g_103fba38 && alive && mutex &&
        process)
        ReportError(ep, alive, mutex, process);
    if (alive)
        CloseHandle(alive);
    if (mutex)
        CloseHandle(mutex);
    if (process)
        CloseHandle(process);
    if (g_103fba38) {
        CloseHandle(g_103fba38);
        g_103fba38 = 0;
    }
    if (g_103fba40) {
        UnmapViewOfFile(g_103fba40);
        g_103fba40 = 0;
    }
    if (g_103fba3c) {
        CloseHandle(g_103fba3c);
        g_103fba3c = 0;
    }
    exit(1);
}
