// build: /GS /Zc:wchar_t- /EHs-c- /Ob1
// Finds the runtime once under a lock and gives the process's record of it.
#pragma strict_gs_check(on)
struct HINSTANCE__;
struct IStream;
struct _GUID;
extern "C" __declspec(dllimport) void * __stdcall GetProcAddress(HINSTANCE__ *, const char *);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" __declspec(dllimport) long __stdcall InterlockedCompareExchange(volatile long *, long, long);
extern "C" const _GUID CLSID_CLRMetaHost, IID_ICLRMetaHost, CLSID_CLRMetaHostPolicy,
    IID_ICLRMetaHostPolicy, CLSID_CLRStrongName, IID_ICLRStrongName, IID_IALink;

struct ClrUnknown {
    virtual void __stdcall slot0() = 0;
    virtual void __stdcall slot1() = 0;
    virtual void __stdcall Release() = 0;
};
struct ICLRMetaHost : ClrUnknown {};
struct ICLRMetaHostPolicy : ClrUnknown {};
struct ICLRRuntimeInfo : ClrUnknown {
    virtual void __stdcall slot3() = 0;
    virtual void __stdcall slot4() = 0;
    virtual void __stdcall slot5() = 0;
    virtual void __stdcall slot6() = 0;
    virtual long __stdcall LoadLibrary(const unsigned short *, HINSTANCE__ **) = 0;
    virtual void __stdcall slot8() = 0;
    virtual long __stdcall GetInterface(const _GUID &, const _GUID &, void **) = 0;
};
struct ICLRStrongName : ClrUnknown {
    // Slots 3 to 26.
    virtual void __stdcall method3() = 0;
    virtual void __stdcall method4() = 0;
    virtual void __stdcall method5() = 0;
    virtual void __stdcall method6() = 0;
    virtual void __stdcall method7() = 0;
    virtual void __stdcall method8() = 0;
    virtual void __stdcall method9() = 0;
    virtual void __stdcall method10() = 0;
    virtual void __stdcall method11() = 0;
    virtual void __stdcall method12() = 0;
    virtual void __stdcall method13() = 0;
    virtual void __stdcall method14() = 0;
    virtual void __stdcall method15() = 0;
    virtual void __stdcall method16() = 0;
    virtual void __stdcall method17() = 0;
    virtual void __stdcall method18() = 0;
    virtual void __stdcall method19() = 0;
    virtual void __stdcall method20() = 0;
    virtual void __stdcall method21() = 0;
    virtual void __stdcall method22() = 0;
    virtual void __stdcall method23() = 0;
    virtual void __stdcall method24() = 0;
    virtual void __stdcall method25() = 0;
    virtual void __stdcall method26() = 0;
    virtual long __stdcall TokenFromPublicKey(unsigned char *, unsigned long, unsigned char **, unsigned long *) = 0;
};
struct StrongNameFree : ClrUnknown {
    virtual void __stdcall slot3() = 0;
    virtual void __stdcall slot4() = 0;
    virtual void __stdcall slot5() = 0;
    virtual void __stdcall slot6() = 0;
    virtual void __stdcall slot7() = 0;
    virtual void __stdcall slot8() = 0;
    virtual void __stdcall slot9() = 0;
    virtual void __stdcall StrongNameFreeBuffer(unsigned char *) = 0;
};
namespace LegacyActivationShim { namespace Util {
bool HasNewActivationAPIs();
long GetMSCOREE(HINSTANCE__ **);
long GetCLRStrongName(ICLRStrongName **);
struct RuntimeInfo {
    ICLRRuntimeInfo *runtime;
    unsigned long versionLength;        // the room for the version, then its length
    unsigned short version[512];
};
long GetRuntimeInfo(RuntimeInfo **, const unsigned short *, IStream *, unsigned short *, unsigned long *);
template<class T> void DoNothingHelper(T &);
template<class T> void ReleaseHelper(T &);
void FreeLibraryHelper(HINSTANCE__ *&);
template<class T, void (*Acquire)(T &), void (*Drop)(T &)>
class Holder {
public:
    T value;
    bool assigned, suppressed;
    Holder() : assigned(false), suppressed(false) {}
    Holder(const T &);
    ~Holder() { Release(); }
    void Release();
};
template<class T, void (*Acquire)(T &), void (*Drop)(T &)>
class ZeroInitGlobalHolder {
public:
    T value;
    bool assigned;
    void Assign(const T &);
};
template<class T> class ZeroInitGlobalReleaseHolder :
    public ZeroInitGlobalHolder<T, DoNothingHelper<T>, ReleaseHelper<T> > {};
} }
extern "C" __declspec(dllimport) long __stdcall InterlockedExchange(volatile long *, long);
namespace LegacyActivationShim { namespace Util {
class ZeroInitGlobalSpinLock {
    volatile long state;
    static void Lock(ZeroInitGlobalSpinLock *&lock);
    static void Unlock(ZeroInitGlobalSpinLock *&lock);
public:
    typedef Holder<ZeroInitGlobalSpinLock *, Lock, Unlock> Guard;
};
ZeroInitGlobalSpinLock g_runtimeInfoLock;
extern long g_runtimeInfoIsInitialized;
extern RuntimeInfo g_runtimeInfo;
extern ZeroInitGlobalReleaseHolder<RuntimeInfo *> g_hRuntimeInfo;
long GetCLRRuntimeInfoHelper(ICLRRuntimeInfo **, const unsigned short *, IStream *, unsigned short *, unsigned long *,
                             unsigned short *, unsigned long *);
// @ 0x1013dff0 forced 0,6,7,1,2,4,5/3; conv ?GetCLRRuntimeInfoHelper@Util@LegacyActivationShim@@YIJPAPAUICLRRuntimeInfo@@PBGPAUIStream@@PAGPAK34@Z dead=1,2,3,4; conv ?Assign@?$ZeroInitGlobalHolder@PAURuntimeInfo@Util@LegacyActivationShim@@$1??$DoNothingHelper@PAURuntimeInfo@Util@LegacyActivationShim@@@23@YIXAAPAU123@@Z$1??$ReleaseHelper@PAURuntimeInfo@Util@LegacyActivationShim@@@23@YIX0@Z@Util@LegacyActivationShim@@QAEXABQAURuntimeInfo@23@@Z dead=0
long GetRuntimeInfo(RuntimeInfo **out, const unsigned short *version, IStream *stream, unsigned short *file, unsigned long *size)
{
    long hr = 0;
    if (!g_runtimeInfoIsInitialized) {
        ZeroInitGlobalSpinLock::Guard guard(&g_runtimeInfoLock);
        if (!g_runtimeInfoIsInitialized) {
            g_runtimeInfo.runtime = 0;
            g_runtimeInfo.versionLength = 0x200;
            g_runtimeInfo.version[0] = 0;
            hr = GetCLRRuntimeInfoHelper(&g_runtimeInfo.runtime, version, stream, file, size, g_runtimeInfo.version, &g_runtimeInfo.versionLength);
            if (hr < 0)
                return hr;
            g_hRuntimeInfo.assigned = false;
            g_hRuntimeInfo.Assign(&g_runtimeInfo);
            InterlockedExchange(&g_runtimeInfoIsInitialized, 1);
        }
    }
    *out = &g_runtimeInfo;
    return hr;
}
} }
