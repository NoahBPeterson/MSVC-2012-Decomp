// The value the stack check compares with is made unpredictable when the DLL is loaded.
#define DEFAULT_COOKIE 0xbb40e64eu

union FileTime {
    struct { unsigned long low, high; } part;
    unsigned __int64 whole;
};
union Counter {
    struct { unsigned long low; long high; } part;
    __int64 whole;
};

extern "C" {
extern unsigned int __security_cookie, __security_cookie_complement;
__declspec(dllimport) void __stdcall GetSystemTimeAsFileTime(FileTime *);
__declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
__declspec(dllimport) unsigned long __stdcall GetCurrentProcessId();
__declspec(dllimport) int __stdcall QueryPerformanceCounter(Counter *);

// @ 0x101b5b81 exact
void __cdecl __security_init_cookie()
{
    unsigned int cookie;
    FileTime now = { 0 };
    Counter ticks;

    if (__security_cookie != DEFAULT_COOKIE && (__security_cookie & 0xffff0000) != 0) {
        __security_cookie_complement = ~__security_cookie;
        return;
    }

    GetSystemTimeAsFileTime(&now);
    cookie = now.part.low;
    cookie ^= now.part.high;
    cookie ^= GetCurrentThreadId();
    cookie ^= GetCurrentProcessId();
    QueryPerformanceCounter(&ticks);
    cookie ^= ticks.part.low;
    cookie ^= ticks.part.high;
    cookie ^= (unsigned int)&cookie;

    if (cookie == DEFAULT_COOKIE)
        cookie = DEFAULT_COOKIE + 1;
    else if ((cookie & 0xffff0000) == 0)
        cookie |= (cookie | 0x4711) << 16;

    __security_cookie = cookie;
    __security_cookie_complement = ~cookie;
}
}
