// build: /Ob1
#include "imeta_scope.h"

struct ICLRMetaHost : IMetaUnknown {};
struct ICLRRuntimeInfo : IMetaUnknown {};
struct ICLRMetaHostPolicy : IMetaUnknown {};
struct ICLRStrongName : IMetaUnknown {};
struct HINSTANCE__;
extern "C" __declspec(dllimport) int __stdcall FreeLibrary(HINSTANCE__ *);
extern "C" __declspec(dllimport) long __stdcall InterlockedExchange(volatile long *, long);
extern "C" __declspec(dllimport) long __stdcall InterlockedCompareExchange(volatile long *, long, long);
extern "C" __declspec(dllimport) int __stdcall SwitchToThread();

template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
struct IALink;
extern AccessControlled<IALink *, ValidateNoWorkerWrite> g_103f9984;
extern AccessControlled<HINSTANCE__ *, ValidateNoWorkerWrite> g_103f9988;
extern IMetaUnknown *g_103fa950;

// @ 0x101b35a0 exact
void IMetaUnloadALink()
{
    ((IMetaUnknown *)g_103f9984.value)->Release();
    g_103f9984.value = 0;
    FreeLibrary(g_103f9988.value);
}

// @ 0x101b3580 exact
void IMetaReleaseDispenserAndAlink()
{
    IMetaUnloadALink();
    g_103fa950->Release();
    g_103fa950 = 0;
}

namespace LegacyActivationShim {
namespace Util {

struct RuntimeInfo {
    IMetaUnknown *runtime;
    void Release();
};

// @ 0x101adab0 exact
void RuntimeInfo::Release()
{
    if (runtime) {
        runtime->Release();
        runtime = 0;
    }
}

template<class T> __forceinline void DoNothingHelper(T &) {}
template<class T> __forceinline void ReleaseHelper(T &value) { value->Release(); }
__forceinline void FreeLibraryHelper(HINSTANCE__ *&module) { FreeLibrary(module); }

template<class T, void (*Acquire)(T &), void (*Drop)(T &)>
class Holder {
    T value;
    bool assigned;
    bool suppressed;
public:
    Holder(const T &initial);
    void Assign(const T &next);
    void Release();
};

template<class T, void (*Acquire)(T &), void (*Drop)(T &)>
Holder<T, Acquire, Drop>::Holder(const T &initial) : assigned(false), suppressed(false)
{
    Assign(initial);
}

template<class T, void (*Acquire)(T &), void (*Drop)(T &)>
void Holder<T, Acquire, Drop>::Assign(const T &next)
{
    Release();
    value = next;
    assigned = true;
    Acquire(value);
}

template<class T, void (*Acquire)(T &), void (*Drop)(T &)>
void Holder<T, Acquire, Drop>::Release()
{
    if (assigned) {
        if (!suppressed)
            Drop(value);
        assigned = suppressed = false;
    }
}

class ZeroInitGlobalSpinLock {
    volatile long state;
    static void Lock(ZeroInitGlobalSpinLock *&lock);
    static __forceinline void Unlock(ZeroInitGlobalSpinLock *&lock)
    {
        InterlockedExchange(&lock->state, 0);
    }
public:
    typedef Holder<ZeroInitGlobalSpinLock *, Lock, Unlock> Guard;
};

// @ 0x1013dd00 forced 0,2,3,1
void ZeroInitGlobalSpinLock::Lock(ZeroInitGlobalSpinLock *&lock)
{
    while (InterlockedExchange(&lock->state, 1) == 1)
        SwitchToThread();
}

typedef Holder<ICLRMetaHost *, DoNothingHelper<ICLRMetaHost *>, ReleaseHelper<ICLRMetaHost *> > HostHolder;
typedef Holder<HINSTANCE__ *, DoNothingHelper<HINSTANCE__ *>, FreeLibraryHelper> LibraryHolder;

// @ 0x1013e3a0 exact
template HostHolder::Holder(ICLRMetaHost *const &);
// @ 0x1013e3c0 exact
template void HostHolder::Assign(ICLRMetaHost *const &);
// @ 0x1013e3e0 forced 0,1,3,4,2
template void HostHolder::Release();
// The linker keeps one copy for the two interfaces.
typedef Holder<ICLRMetaHostPolicy *, DoNothingHelper<ICLRMetaHostPolicy *>, ReleaseHelper<ICLRMetaHostPolicy *> > PolicyHolder;
template PolicyHolder::Holder(ICLRMetaHostPolicy *const &);
template void PolicyHolder::Assign(ICLRMetaHostPolicy *const &);
template void PolicyHolder::Release();

// @ 0x1013e4e0 exact
template LibraryHolder::Holder(HINSTANCE__ *const &);
// @ 0x1013e500 exact
template void LibraryHolder::Assign(HINSTANCE__ *const &);
// @ 0x1013e680 forced 0,1,3,4,2
template void LibraryHolder::Release();

typedef ZeroInitGlobalSpinLock::Guard LockHolder;
// @ 0x1013e2f0 exact
template LockHolder::Holder(ZeroInitGlobalSpinLock *const &);
// @ 0x1013dcd0 exact
template void ZeroInitGlobalSpinLock::Guard::Assign(ZeroInitGlobalSpinLock *const &);
// @ 0x1013e290 exact
template void ZeroInitGlobalSpinLock::Guard::Release();

typedef Holder<ICLRRuntimeInfo *, DoNothingHelper<ICLRRuntimeInfo *>, ReleaseHelper<ICLRRuntimeInfo *> > RuntimeHolder;
// @ 0x1013de00 forced 0,4/1,2,3
template void RuntimeHolder::Release();

extern unsigned long g_fHasNewActivationAPIs;
long GetCLRMetaHost(ICLRMetaHost **);

// @ 0x1013df60 forced 0,2,1
bool HasNewActivationAPIs()
{
    if (g_fHasNewActivationAPIs == ~0UL) {
        ICLRMetaHost *host = 0;
        long available = GetCLRMetaHost(&host) >= 0;
        InterlockedCompareExchange((volatile long *)&g_fHasNewActivationAPIs, available, -1);
    }
    return g_fHasNewActivationAPIs != 0;
}

template<class T, void (*Acquire)(T &), void (*Drop)(T &)>
class ZeroInitGlobalHolder {
public:
    T value;
    bool assigned;
    void Assign(const T &next);
    __forceinline void Release()
    {
        if (assigned) {
            Drop(value);
            assigned = false;
        }
    }
};

template<class T> class ZeroInitGlobalReleaseHolder :
    public ZeroInitGlobalHolder<T, DoNothingHelper<T>, ReleaseHelper<T> > {
public:
    ~ZeroInitGlobalReleaseHolder();
};

class ZeroInitGlobalHMODULEHolder :
    public ZeroInitGlobalHolder<HINSTANCE__ *, DoNothingHelper<HINSTANCE__ *>, FreeLibraryHelper> {};

extern ZeroInitGlobalReleaseHolder<ICLRMetaHost *> g_hCLRMetaHost;
extern ZeroInitGlobalReleaseHolder<ICLRMetaHostPolicy *> g_hCLRMetaHostPolicy;
extern ZeroInitGlobalReleaseHolder<ICLRStrongName *> g_hCLRStrongName;
extern ZeroInitGlobalReleaseHolder<RuntimeInfo *> g_hRuntimeInfo;
extern ZeroInitGlobalHMODULEHolder g_hModMscoreeHolder;
extern ICLRMetaHost *g_pCLRMetaHost;
extern ICLRMetaHostPolicy *g_pCLRMetaHostPolicy;
extern ICLRStrongName *g_pCLRStrongName;
extern HINSTANCE__ *g_hModMscoree;

// LTCG resolved each receiver to a single global. Only RuntimeInfo still
// takes its replacement from the caller rather than a known global.
// @ 0x101adc60 forced 0,2,1
template<> ZeroInitGlobalReleaseHolder<ICLRMetaHost *>::~ZeroInitGlobalReleaseHolder()
{
    g_hCLRMetaHost.Release();
}

// @ 0x101adc80 forced 0,2,1
template<> ZeroInitGlobalReleaseHolder<ICLRMetaHostPolicy *>::~ZeroInitGlobalReleaseHolder()
{
    g_hCLRMetaHostPolicy.Release();
}

// @ 0x101adcf0 forced 0,2,1
template<> ZeroInitGlobalReleaseHolder<ICLRStrongName *>::~ZeroInitGlobalReleaseHolder()
{
    g_hCLRStrongName.Release();
}

// @ 0x101ada90 forced 0,2,1
template<> ZeroInitGlobalReleaseHolder<RuntimeInfo *>::~ZeroInitGlobalReleaseHolder()
{
    g_hRuntimeInfo.Release();
}

template<class T> __forceinline void ReplaceGlobal(ZeroInitGlobalReleaseHolder<T> &holder, const T &next)
{
    holder.Release();
    holder.value = next;
    holder.assigned = true;
}

// @ 0x1013e410 forced 0,2/1
template<> void ZeroInitGlobalHolder<ICLRMetaHost *, DoNothingHelper<ICLRMetaHost *>,
    ReleaseHelper<ICLRMetaHost *> >::Assign(ICLRMetaHost *const &)
{
    ReplaceGlobal(g_hCLRMetaHost, g_pCLRMetaHost);
}

// @ 0x1013e6b0 forced 0,2/1
template<> void ZeroInitGlobalHolder<ICLRMetaHostPolicy *, DoNothingHelper<ICLRMetaHostPolicy *>,
    ReleaseHelper<ICLRMetaHostPolicy *> >::Assign(ICLRMetaHostPolicy *const &)
{
    ReplaceGlobal(g_hCLRMetaHostPolicy, g_pCLRMetaHostPolicy);
}

// @ 0x1013e710 forced 0,2/1
template<> void ZeroInitGlobalHolder<ICLRStrongName *, DoNothingHelper<ICLRStrongName *>,
    ReleaseHelper<ICLRStrongName *> >::Assign(ICLRStrongName *const &)
{
    ReplaceGlobal(g_hCLRStrongName, g_pCLRStrongName);
}

// @ 0x1013e2c0 forced 0,2/1
template<> void ZeroInitGlobalHolder<RuntimeInfo *, DoNothingHelper<RuntimeInfo *>,
    ReleaseHelper<RuntimeInfo *> >::Assign(RuntimeInfo *const &next)
{
    ReplaceGlobal(g_hRuntimeInfo, next);
}

// @ 0x1013e6e0 forced 0,2/1
template<> void ZeroInitGlobalHolder<HINSTANCE__ *, DoNothingHelper<HINSTANCE__ *>,
    FreeLibraryHelper>::Assign(HINSTANCE__ *const &)
{
    g_hModMscoreeHolder.Release();
    g_hModMscoreeHolder.value = g_hModMscoree;
    g_hModMscoreeHolder.assigned = true;
}

}
}
