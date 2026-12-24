// build: /GS
// Start and end of the DLL: the entry point, the constructors before DllMain and the exit functions after it.

typedef int (__cdecl *ExitFunction)();
typedef void (__cdecl *PlainFunction)();
typedef int (__cdecl *InitFunction)();
typedef int (__stdcall *DllMainFunction)(void *module, unsigned reason, void *reserved);
typedef void (__stdcall *TlsCallback)(void *module, unsigned reason, void *reserved);

struct ExceptionPointers;

enum { ProcessDetach, ProcessAttach, ThreadAttach, ThreadDetach };
enum { StartupNone, StartupRunning, StartupDone };

extern "C" {
unsigned long __readfsdword(unsigned long offset);
long _InterlockedCompareExchange(volatile long *target, long value, long expected);
long _InterlockedExchange(volatile long *target, long value);
#pragma intrinsic(__readfsdword, _InterlockedCompareExchange, _InterlockedExchange)
unsigned long _exception_code();
ExceptionPointers *_exception_info();

extern ExitFunction *__onexitbegin;
extern ExitFunction *__onexitend;
extern void *volatile __native_startup_lock;
extern volatile int __native_startup_state;
extern volatile unsigned __native_dllmain_reason;
extern const DllMainFunction _pDefaultRawDllMain;
extern const TlsCallback __dyn_tls_init_callback;
extern InitFunction __xi_a[], __xi_z[];
extern PlainFunction __xc_a[], __xc_z[];
extern int g_10304588;          // how often the DLL was attached

__declspec(dllimport) void *__cdecl _malloc_crt(unsigned size);
__declspec(dllimport) void __cdecl free(void *end);
__declspec(dllimport) void *__stdcall EncodePointer(void *end);
__declspec(dllimport) void *__stdcall DecodePointer(void *end);
int __cdecl atexit(PlainFunction f);
void __cdecl _RTC_Initialize();
void __cdecl _RTC_Terminate();
void __cdecl __clean_type_info_names();
void __cdecl _amsg_exit(int message);
int __cdecl _initterm_e(InitFunction *begin, InitFunction *end);
void __cdecl _initterm(PlainFunction *begin, PlainFunction *end);
int __cdecl _IsNonwritableInCurrentImage(const unsigned char *end);
int __cdecl __CppXcptFilter(unsigned code, ExceptionPointers *info);
void __cdecl __security_init_cookie();
int __stdcall DllMain(void *module, unsigned reason, void *reserved);

// @ 0x101b5599 exact
int __cdecl sub_101b5599()
{
    ExitFunction *table = (ExitFunction *)_malloc_crt(32 * sizeof(ExitFunction));
    __onexitend = __onexitbegin = (ExitFunction *)EncodePointer(table);
    if (table == 0)
        return 1;
    *table = 0;
    _RTC_Initialize();
    atexit(_RTC_Terminate);
    atexit(__clean_type_info_names);
    return 0;
}

// An inline function over the intrinsic, not the intrinsic itself.
static __forceinline void *CompareExchangePointer(void *volatile *target, void *value, void *expected)
{
    return (void *)_InterlockedCompareExchange((volatile long *)target, (long)value, (long)expected);
}

// @ 0x101b55e5 exact
int __stdcall _CRT_INIT(void *module, unsigned reason, void *reserved)
{
    if (reason == ProcessDetach) {
        if (g_10304588 > 0)
            g_10304588--;
        else
            return 0;
        void *self = *(void **)(__readfsdword(0x18) + 4);     // the thread's stack base stands for it in the lock
        void *owner;
        int nested = 0;
        while ((owner = CompareExchangePointer(&__native_startup_lock, self, 0)) != 0) {
            if (owner == self) {
                nested = 1;
                break;
            }
        }
        if (__native_startup_state != StartupDone) {
            _amsg_exit(31);
        } else {
            ExitFunction *begin = (ExitFunction *)DecodePointer(__onexitbegin);
            if (begin) {
                ExitFunction *end = (ExitFunction *)DecodePointer(__onexitend);
                ExitFunction *oldBegin = begin;
                ExitFunction *oldEnd = end;
                for (;;) {
                    while (--end >= begin && (*end == 0 || *end == (ExitFunction)EncodePointer(0)))
                        ;
                    if (end < begin)
                        break;
                    ExitFunction f = (ExitFunction)DecodePointer(*end);
                    *end = (ExitFunction)EncodePointer(0);
                    f();
                    // the function may have registered more of them
                    ExitFunction *newBegin = (ExitFunction *)DecodePointer(__onexitbegin);
                    ExitFunction *newEnd = (ExitFunction *)DecodePointer(__onexitend);
                    if (oldBegin != newBegin || oldEnd != newEnd) {
                        begin = oldBegin = newBegin;
                        end = oldEnd = newEnd;
                    }
                }
                if (begin != (ExitFunction *)-1)
                    free(begin);
                __onexitbegin = __onexitend = (ExitFunction *)EncodePointer(0);
            }
            __native_startup_state = StartupNone;
            if (!nested)
                _InterlockedExchange((volatile long *)&__native_startup_lock, 0);
        }
    } else if (reason == ProcessAttach) {
        void *self = *(void **)(__readfsdword(0x18) + 4);
        void *owner;
        int nested = 0;
        while ((owner = CompareExchangePointer(&__native_startup_lock, self, 0)) != 0) {
            if (owner == self) {
                nested = 1;
                break;
            }
        }
        if (__native_startup_state != StartupNone) {
            _amsg_exit(31);
        } else {
            __native_startup_state = StartupRunning;
            if (_initterm_e(__xi_a, __xi_z) != 0)
                return 0;
            _initterm(__xc_a, __xc_z);
            __native_startup_state = StartupDone;
        }
        if (!nested)
            _InterlockedExchange((volatile long *)&__native_startup_lock, 0);
        if (__dyn_tls_init_callback != 0
            && _IsNonwritableInCurrentImage((const unsigned char *)&__dyn_tls_init_callback))
            __dyn_tls_init_callback(module, ThreadAttach, reserved);
        g_10304588++;
    }
    return 1;
}

int __cdecl sub_101b57fd(void *module, unsigned reason, void *reserved);

// @ 0x101b57da exact
int __stdcall _DllMainCRTStartup(void *module, unsigned reason, void *reserved)
{
    if (reason == ProcessAttach)
        __security_init_cookie();
    return sub_101b57fd(module, reason, reserved);
}

// @ 0x101b57fd open 93% other: the code and the scope table are the original's; tools/lib/target.py reads the table's name, __sehtable$_sub_101b57fd, as the address of the function. With such names left out of address_in_name the check says EXACT.
int __cdecl sub_101b57fd(void *module, unsigned reason, void *reserved)
{
    int ok = 1;

    __try {
        __native_dllmain_reason = reason;
        __try {
            if (reason == ProcessDetach && g_10304588 == 0) {
                ok = 0;
                __leave;
            }
            if (reason == ProcessAttach || reason == ThreadAttach) {
                if (_pDefaultRawDllMain)
                    ok = _pDefaultRawDllMain(module, reason, reserved);
                if (ok)
                    ok = _CRT_INIT(module, reason, reserved);
                if (!ok)
                    __leave;
            }
            ok = DllMain(module, reason, reserved);
            if (reason == ProcessAttach && !ok) {
                DllMain(module, ProcessDetach, reserved);
                _CRT_INIT(module, ProcessDetach, reserved);
                if (_pDefaultRawDllMain)
                    _pDefaultRawDllMain(module, ProcessDetach, reserved);
            }
            if (reason == ProcessDetach || reason == ThreadDetach) {
                if (_CRT_INIT(module, reason, reserved) == 0)
                    ok = 0;
                if (ok && _pDefaultRawDllMain)
                    ok = _pDefaultRawDllMain(module, reason, reserved);
            }
        } __except (__CppXcptFilter(_exception_code(), _exception_info())) {
            ok = 0;
        }
    } __finally {
        __native_dllmain_reason = (unsigned)-1;
    }
    return ok;
}
}
