// The check of the stack cookie at the end of a function built with /GS.
// build: /O2

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" unsigned __security_cookie;
extern "C" void __cdecl __report_gsfailure();

// @ 0x101b523c open 50% other: the original returns with `rep ret`, the only one in the DLL: hand-written assembly, most likely. With layout:0,2,1 forced that prefix is all that differs
extern "C" void __fastcall __security_check_cookie(unsigned cookie)
{
    if (cookie == __security_cookie)
        return;
    _ReadWriteBarrier();                 // keeps the call from becoming the target of the conditional jump
    __report_gsfailure();
}
