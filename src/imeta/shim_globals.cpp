// build: ltcg
// The state of the shim that finds the .NET runtime: mscoree.dll, the interfaces got from it, and holders that let go of
// them at the end, with the functions that register that and those that run then.
#include "startup.h"
#include "our_at_exit.h"

struct HINSTANCE__;
struct ICLRRuntimeInfo;
struct Interface {
    virtual long __stdcall QueryInterface(const struct _GUID &, void **) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};
struct ICLRMetaHost : Interface {};
struct ICLRMetaHostPolicy : Interface {};
struct ICLRStrongName : Interface {};
extern "C" __declspec(dllimport) int __stdcall FreeLibrary(HINSTANCE__ *);

namespace LegacyActivationShim { namespace Util {
struct RuntimeInfo {
    ICLRRuntimeInfo *runtime;
    unsigned long versionLength;        // the room for the version, then its length
    unsigned short version[512];
    void Release();
};

template <class T> void DoNothingHelper(T &);
template <class T> __forceinline void ReleaseHelper(T &value) { value->Release(); }
__forceinline void FreeLibraryHelper(HINSTANCE__ *&module) { FreeLibrary(module); }

// Without a constructor: a global object is zero at the start.
template <class T, void (*Acquire)(T &), void (*Drop)(T &)> class ZeroInitGlobalHolder {
public:
    T value;
    bool assigned;
    __forceinline void Release()
    {
        if (assigned) {
            Drop(value);
            assigned = false;
        }
    }
};
template <class T> class ZeroInitGlobalReleaseHolder : public ZeroInitGlobalHolder<T, DoNothingHelper<T>, ReleaseHelper<T> > {
public:
    __declspec(noinline) ~ZeroInitGlobalReleaseHolder() { this->Release(); }
};
class ZeroInitGlobalHMODULEHolder : public ZeroInitGlobalHolder<HINSTANCE__ *, DoNothingHelper<HINSTANCE__ *>, FreeLibraryHelper> {
public:
    __forceinline ~ZeroInitGlobalHMODULEHolder() { Release(); }
};

ICLRMetaHost *g_pCLRMetaHost;
ICLRMetaHostPolicy *g_pCLRMetaHostPolicy;
ICLRStrongName *g_pCLRStrongName;
HINSTANCE__ *g_hModMscoree;
long g_runtimeInfoIsInitialized;
RuntimeInfo g_runtimeInfo;

// @ 0x10295460 exact
// @ 0x10297800 exact
ZeroInitGlobalReleaseHolder<ICLRMetaHost *> g_hCLRMetaHost;

// @ 0x10295470 exact
// @ 0x10297810 exact
ZeroInitGlobalReleaseHolder<ICLRMetaHostPolicy *> g_hCLRMetaHostPolicy;

// @ 0x10295480 exact
// @ 0x10297820 exact
ZeroInitGlobalReleaseHolder<ICLRStrongName *> g_hCLRStrongName;

// @ 0x10295490 exact
// @ 0x10297830 exact
ZeroInitGlobalHMODULEHolder g_hModMscoreeHolder;

// @ 0x102954a0 exact
// @ 0x10297850 exact
ZeroInitGlobalReleaseHolder<RuntimeInfo *> g_hRuntimeInfo;
} }

// The program registers more functions than these. A call with another has to be here, or the link puts the only address
// into OurAtExit itself.
void ImetaRegister(ExitFunction fn)
{
    OurAtExit(fn);
}
