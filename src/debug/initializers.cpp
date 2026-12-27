// One-word global initialisers from debug.obj: each clears the wrapped
// global it names. The functions carry their addresses. The std object
// initialiser stores its vftable and registers what is to run at the end.
// build: ltcg
#include "our_at_exit.h"

extern char g_100279e8[], g_10027974[];
void __cdecl sub_102977f0();
namespace std {
class _Iostream_error_category {};
template <class T> class _Error_objects {
public:
    static _Iostream_error_category _Iostream_object;
};
} // namespace std
class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
public:
    volatile T value;
};
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> DbLogFilename;
extern volatile int g_103e707c;

// @ 0x102561f0 exact
void sub_102561f0()
{
    // The std iostream error object gets its derived vftable; the thunk
    // at 0x102977f0 restores the base vftable at exit.
    *(void **)&std::_Error_objects<int>::_Iostream_object = g_100279e8;
    OurAtExit(sub_102977f0);
}

// @ 0x10256210 exact
void sub_10256210()
{
    DbLogFilename.value = 0;
}

// @ 0x10256220 exact
void sub_10256220()
{
    g_103e707c = 0;
}

// @ 0x102977f0 exact
void __cdecl sub_102977f0()
{
    *(void **)&std::_Error_objects<int>::_Iostream_object = g_10027974;
}

// The program registers more functions than this one. A call with another has to be here, or the link puts the only address
// into OurAtExit itself.
void DebugRegister(ExitFunction fn)
{
    OurAtExit(fn);
}
