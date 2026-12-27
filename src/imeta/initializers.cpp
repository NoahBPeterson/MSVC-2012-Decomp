// One-word global initialisers from imeta.obj. Neither the functions nor
// their globals have public names, so both carry their addresses.
// build: ltcg
#include "startup.h"

struct HINSTANCE__;
struct IALink;

#include "our_at_exit.h"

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
AccessControlled<unsigned, ValidateNoWorkerWrite> g_103f998c;

// @ 0x10295430 exact
AccessControlled<IALink *, ValidateNoWorkerWrite> g_103f9984;

// @ 0x10295440 exact
AccessControlled<HINSTANCE__ *, ValidateNoWorkerWrite> g_103f9988;

// @ 0x10295450 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103f9990;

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
AccessControlled<unsigned short *, ValidateNoWorkerWrite> g_103f9994;

// @ 0x102954c0 exact
AccessControlled<unsigned, ValidateNoWorkerWrite> g_103f9998;
