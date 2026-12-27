// build: ltcg /GS /Zc:wchar_t-
// Reporting a fatal failure with the module name.
extern "C" {
__declspec(dllimport) unsigned long __stdcall GetModuleFileNameW(void *, unsigned short *, unsigned long);
void *__cdecl memset(void *, int, unsigned int);
extern int ___security_cookie;
void __cdecl __security_check_cookie(void *);
}
void __cdecl print(const unsigned short *, ...);

extern int g_103fba44;

// The real resource lookup lives in another object.  Defining it here under
// whole-program optimisation gives the call the register-passed convention that
// the original build used, while keeping the cdecl-decorated public name.
static volatile long g_msg_sink;
__declspec(noinline) unsigned short * __fastcall get_msg(int a, int b)
{
    g_msg_sink = a + b;
    return (unsigned short *)&g_msg_sink;
}

// @ 0x101edb00 exact
void __fastcall report_failure()
{
    unsigned short buf[0x104];
    unsigned short *msg;
    switch (g_103fba44) {
    case 0:  msg = get_msg(0x1f5e, 0); break;
    case 2:  msg = get_msg(0x8a, 0); break;
    case 3:  msg = get_msg(0x89, 0); break;
    default: return;
    }
    if (!msg)
        return;
    memset(buf, 0, 0x208);
    GetModuleFileNameW(0, buf, 0x104);
    print(msg, buf);
    print(L"\n");
}
