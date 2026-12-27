// Shared declarations for the error-reporting object (17.00.61030).
#pragma once

// A global that worker threads may not write, used for the reporting flags.
class ValidateNoWorkerWrite {};
template<typename T, typename V> class AccessControlled {
public:
    int value;
};

extern AccessControlled<int, ValidateNoWorkerWrite> ErrorReportingQueueFlag;
extern AccessControlled<int, ValidateNoWorkerWrite> ErrorReportingPromptFlag;
extern AccessControlled<int, ValidateNoWorkerWrite> ErrorReportingSendFlag;
extern AccessControlled<int, ValidateNoWorkerWrite> ErrorReportingNoneFlag;

// An interlocked counter (Nerrors).
template<class T> class InterlockedCounter { public: volatile T value; };
extern InterlockedCounter<long> Nerrors;

// The current reporting mode: 0 none, 1 prompt, 2 queue, 3 send.
extern int g_103fba44;
extern void *g_103f9890;
extern int ___security_cookie;

extern "C" {
void __cdecl __security_check_cookie(void *);
long _InterlockedIncrement(volatile long *);
__declspec(dllimport) void __stdcall ReleaseMutex(void *);
__declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void *, unsigned long);
__declspec(dllimport) unsigned long __stdcall GetModuleFileNameW(void *, unsigned short *, unsigned long);
__declspec(dllimport) int __cdecl _wcserror_s(unsigned short *, unsigned int, int);
void *__cdecl memset(void *, int, unsigned int);
__declspec(noreturn) void __cdecl fatal(int, ...);
void __cdecl print(const unsigned short *, ...);
}

// Helpers, whose decorated names are cdecl but whose code passes its first arguments in registers
// (the DLL was built with whole-program optimisation).
void * __fastcall get_err(int, int);
unsigned short * __fastcall get_msg(int, int);
void __fastcall message(int, int, unsigned short *, int, char *);
void __fastcall do_format(unsigned short *, int, const unsigned short *, int, char *);
void __fastcall check_filename(unsigned short *, int);
void __fastcall OutputToStdErr(const unsigned short *);
void __fastcall ExitP2(unsigned int);
