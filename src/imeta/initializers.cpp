// One-word global initialisers from imeta.obj. Neither the functions nor
// their globals have public names, so both carry their addresses.
// build: ltcg
#include "our_at_exit.h"

extern volatile int g_103f998c, g_103f9984, g_103f9988, g_103f9990, g_103f9994, g_103f9998;
// The holders' destructors (thunks.cpp). Each has the address of the only object in it: nobody passes one.
struct ICLRMetaHost;
struct ICLRMetaHostPolicy;
struct ICLRStrongName;
namespace LegacyActivationShim {
namespace Util {
struct RuntimeInfo;
template <class T> class ZeroInitGlobalReleaseHolder;
}
}
using LegacyActivationShim::Util::ZeroInitGlobalReleaseHolder;
void sub_10297800(ZeroInitGlobalReleaseHolder<ICLRMetaHost *> *);
void sub_10297810(ZeroInitGlobalReleaseHolder<ICLRMetaHostPolicy *> *);
void sub_10297820(ZeroInitGlobalReleaseHolder<ICLRStrongName *> *);
void sub_10297830();
void sub_10297850(ZeroInitGlobalReleaseHolder<LegacyActivationShim::Util::RuntimeInfo *> *);

// @ 0x10295420 exact
void sub_10295420()
{
    g_103f998c = 0;
}

// @ 0x10295430 exact
void sub_10295430()
{
    g_103f9984 = 0;
}

// @ 0x10295440 exact
void sub_10295440()
{
    g_103f9988 = 0;
}

// @ 0x10295450 exact
void sub_10295450()
{
    g_103f9990 = 0;
}

// @ 0x10295460 exact
void sub_10295460()
{
    OurAtExit((ExitFunction)sub_10297800);
}

// @ 0x10295470 exact
void sub_10295470()
{
    OurAtExit((ExitFunction)sub_10297810);
}

// @ 0x10295480 exact
void sub_10295480()
{
    OurAtExit((ExitFunction)sub_10297820);
}

// @ 0x10295490 exact
void sub_10295490()
{
    OurAtExit((ExitFunction)sub_10297830);
}

// @ 0x102954a0 exact
void sub_102954a0()
{
    OurAtExit((ExitFunction)sub_10297850);
}

// @ 0x102954b0 exact
void sub_102954b0()
{
    g_103f9994 = 0;
}

// @ 0x102954c0 exact
void sub_102954c0()
{
    g_103f9998 = 0;
}
