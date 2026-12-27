// build: /GS /Zc:wchar_t- /EHs-c- /Ob1
// Loads the runtime's start-up library once and keeps its handle for the whole process.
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
extern "C" __declspec(dllimport) HINSTANCE__ *__stdcall LoadLibraryW(const unsigned short *);
namespace LegacyActivationShim { namespace Util {
extern HINSTANCE__ *g_hModMscoree;
class ZeroInitGlobalHMODULEHolder :
    public ZeroInitGlobalHolder<HINSTANCE__ *, DoNothingHelper<HINSTANCE__ *>, FreeLibraryHelper> {};
extern ZeroInitGlobalHMODULEHolder g_hModMscoreeHolder;
extern "C" __declspec(dllimport) int __stdcall FreeLibrary(HINSTANCE__ *);
// @ 0x1013e5f0 forced 0,1,4,5,6,7,8/2,3; conv ?Assign@?$ZeroInitGlobalHolder@PAUHINSTANCE__@@$1??$DoNothingHelper@PAUHINSTANCE__@@@Util@LegacyActivationShim@@YIXAAPAU1@@Z$1?FreeLibraryHelper@23@YIX0@Z@Util@LegacyActivationShim@@QAEXABQAUHINSTANCE__@@@Z dead=0,1
long GetMSCOREE(HINSTANCE__ **out)
{
    if (!g_hModMscoree) {
        HINSTANCE__ *module = LoadLibraryW(L"mscoree.dll");
        if (!module) {
            long error = GetLastError();
            return error <= 0 ? error : 0x80070000 | (error & 0xffff);
        }
        HINSTANCE__ *held = module;
        Holder<HINSTANCE__ *, DoNothingHelper<HINSTANCE__ *>, FreeLibraryHelper> guard(held);
        if (!InterlockedCompareExchange((volatile long *)&g_hModMscoree, (long)module, 0)) {
            g_hModMscoreeHolder.assigned = false;
            g_hModMscoreeHolder.Assign(g_hModMscoree);
            guard.suppressed = guard.assigned;
        }
    }
    *out = g_hModMscoree;
    return 0;
}
} }
