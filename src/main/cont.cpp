// Main continuation: runs the real continuation under an SEH guard.
// The original's frame comes from SEH_prolog4, which is only used with the security cookie.
// build: /GS
#include <excpt.h>

void __fastcall MainContReal(void);

// @ 0x100f8600 open 87% other: the filter (which says to run the handler) sits between the body and the exit
// here, so the normal exit is jumped to and the handler restores esp first; the original's filter is a function
// apart (sub_102a9194, cold and shared), and its exit follows the call
void __fastcall MainCont(void)
{
    __try {
        MainContReal();
    }
    __except (EXCEPTION_EXECUTE_HANDLER) {
    }
}
