// What a damaged stack cookie or a failed range check ends in: the state of the processor is written down, a debugger
// is told, and the process is terminated.
#define STATUS_STACK_BUFFER_OVERRUN 0xc0000409
#define EXCEPTION_NONCONTINUABLE 1
#define CONTEXT_CONTROL 0x10001
#define PF_FASTFAIL_AVAILABLE 0x17
#define FAST_FAIL_STACK_COOKIE_CHECK_FAILURE 2
#define FAST_FAIL_RANGE_CHECK_FAILURE 8

struct ExceptionRecord {
    unsigned long code, flags;
    ExceptionRecord *next;
    void *address;
    unsigned long parameterCount;
    unsigned long information[15];
};

struct Context {                     // the x86 thread context of Windows
    unsigned long flags;
    unsigned long dr0, dr1, dr2, dr3, dr6, dr7;
    unsigned char floatSave[0x70];
    unsigned long segGs, segFs, segEs, segDs;
    unsigned long edi, esi, ebx, edx, ecx, eax, ebp, eip, segCs, eflags, esp, segSs;
    unsigned char extendedRegisters[0x200];
};

struct ExceptionPointers {
    ExceptionRecord *record;
    Context *context;
};

union StackSpace {                   // room for a record and a context; reading it makes sure the stack is there
    unsigned long words[(sizeof(ExceptionRecord) + sizeof(Context)) / 4];
};

extern "C" {
extern ExceptionRecord g_10304268;
extern Context g_103042b8;
extern int g_10304584;                               // a debugger is attached
extern const ExceptionPointers g_100011a0;           // the record and the context above
extern unsigned int __security_cookie, __security_cookie_complement;

__declspec(dllimport) int __stdcall IsDebuggerPresent();
int __stdcall IsProcessorFeaturePresent(unsigned long);
void __cdecl _crt_debugger_hook(int);
long __cdecl __crtUnhandledException(const ExceptionPointers *);
void __cdecl __crtTerminateProcess(unsigned int);

void __fastfail(unsigned int);
unsigned int __readeflags();
void *_ReturnAddress();
void *_AddressOfReturnAddress();
#pragma intrinsic(__fastfail, __readeflags, _ReturnAddress, _AddressOfReturnAddress)

// @ 0x101b5264 exact
void __cdecl __raise_securityfailure(const ExceptionPointers *pointers)
{
    g_10304584 = IsDebuggerPresent();
    _crt_debugger_hook(1);
    __crtUnhandledException(pointers);
    if (!g_10304584)
        _crt_debugger_hook(1);
    __crtTerminateProcess(STATUS_STACK_BUFFER_OVERRUN);
}

// The code of the next three is not optimised across statements (an index of 0 is still multiplied by 4). With "g" on,
// __report_rangecheckfailure also loses its frame and its return, as the compiler takes the callee not to return.
#pragma optimize("g", off)

// @ 0x101b52a1 open 47% partial: general and segment registers go into the context straight after the __fastfail, which takes inline assembly; no C++ names them (12 stores). Also left: the stack probe keeps its value in a slot (frame 4 bytes larger), pop ecx after the last call
void __cdecl __report_gsfailure()
{
    StackSpace space;
    volatile unsigned int cookies[2];

    if (IsProcessorFeaturePresent(PF_FASTFAIL_AVAILABLE))
        __fastfail(FAST_FAIL_STACK_COOKIE_CHECK_FAILURE);
    g_103042b8.eflags = __readeflags();
    g_103042b8.ebp = *((unsigned long *)_AddressOfReturnAddress() - 1);
    g_103042b8.eip = (unsigned long)_ReturnAddress();
    g_103042b8.esp = (unsigned long)((unsigned long *)_AddressOfReturnAddress() + 1);
    *(volatile unsigned long *)&space;
    g_103042b8.flags = CONTEXT_CONTROL;
    g_10304268.address = (void *)g_103042b8.eip;
    g_10304268.code = STATUS_STACK_BUFFER_OVERRUN;
    g_10304268.flags = EXCEPTION_NONCONTINUABLE;
    g_10304268.parameterCount = 1;
    g_10304268.information[0] = FAST_FAIL_STACK_COOKIE_CHECK_FAILURE;
    cookies[0] = __security_cookie;
    cookies[1] = __security_cookie_complement;
    __raise_securityfailure(&g_100011a0);
}

void __cdecl __report_securityfailure(unsigned long code);

// @ 0x101b539a exact
void __cdecl __report_rangecheckfailure()
{
    __report_securityfailure(FAST_FAIL_RANGE_CHECK_FAILURE);
}

// @ 0x101b53a6 open 43% partial: general and segment registers go into the context straight after the __fastfail, which takes inline assembly; no C++ names them (12 stores). Also left: the stack probe keeps its value in a slot (frame 4 bytes larger), pop ecx after the last call
void __cdecl __report_securityfailure(unsigned long code)
{
    StackSpace space;

    if (IsProcessorFeaturePresent(PF_FASTFAIL_AVAILABLE))
        __fastfail(code);
    g_103042b8.eflags = __readeflags();
    g_103042b8.ebp = *((unsigned long *)_AddressOfReturnAddress() - 1);
    g_103042b8.eip = (unsigned long)_ReturnAddress();
    g_103042b8.esp = (unsigned long)&code;
    *(volatile unsigned long *)&space;
    g_10304268.address = (void *)g_103042b8.eip;
    g_10304268.code = STATUS_STACK_BUFFER_OVERRUN;
    g_10304268.flags = EXCEPTION_NONCONTINUABLE;
    g_10304268.parameterCount = 1;
    g_10304268.information[0] = code;

    __raise_securityfailure(&g_100011a0);
}
#pragma optimize("g", on)
}
