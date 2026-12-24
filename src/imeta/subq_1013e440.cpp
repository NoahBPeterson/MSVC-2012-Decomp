// build: ltcg /GS /Zc:wchar_t- /EHs-c- /Ob1
// LegacyActivationShim::Util::GetCLRRuntimeInfoHelper (imeta.obj).
struct IStream;
struct _GUID;
struct HINSTANCE__;
extern "C" __declspec(dllimport) int __cdecl wcscpy_s(unsigned short *, unsigned, const unsigned short *);
extern "C" __declspec(dllimport) int __cdecl wcsncpy_s(unsigned short *, unsigned, const unsigned short *, unsigned);
extern "C" __declspec(dllimport) void *__stdcall GetProcAddress(HINSTANCE__ *, const char *);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" const _GUID IID_ICLRRuntimeInfo;

struct ClrUnknown {
    virtual void __stdcall slot0() = 0;
    virtual void __stdcall slot1() = 0;
    virtual void __stdcall Release() = 0;
};
struct ICLRRuntimeInfo : ClrUnknown {
    virtual void __stdcall slot3() = 0;
    virtual void __stdcall slot4() = 0;
    virtual void __stdcall slot5() = 0;
    virtual void __stdcall slot6() = 0;
    virtual void __stdcall slot7() = 0;
    virtual void __stdcall slot8() = 0;
    virtual void __stdcall slot9() = 0;
    virtual void __stdcall slot10() = 0;
    virtual void __stdcall slot11() = 0;
    virtual void __stdcall slot12() = 0;
    virtual long __stdcall BindAsLegacyV2Runtime() = 0;     // 0x34
};
struct ICLRMetaHostPolicy : ClrUnknown {
    virtual long __stdcall GetRequestedRuntime(unsigned policyFlags, const unsigned short *binary, IStream *config,
        unsigned short *version, unsigned long *versionLen, unsigned short *imageVersion,
        unsigned long *imageVersionLen, unsigned long *configFlags, const _GUID &iid, void **runtime) = 0;
};
struct ICLRMetaHost : ClrUnknown {
    virtual long __stdcall GetRuntime(const unsigned short *version, const _GUID &iid, void **runtime) = 0;
};

namespace LegacyActivationShim { namespace Util {

long GetCLRMetaHostPolicy(ICLRMetaHostPolicy **);
long GetCLRMetaHost(ICLRMetaHost **);
long GetMSCOREE(HINSTANCE__ **);

template<class T> void DoNothingHelper(T &);
void FreeLibraryHelper(HINSTANCE__ *&);

template<class T, void (*Acquire)(T &), void (*Drop)(T &)>
class Holder {
public:
    T value;
    // An array, as the original protects a local of this class with a /GS cookie: with two bools it would not.
    bool state[2];          // assigned, suppressed
    Holder() { state[0] = false; state[1] = false; }
    ~Holder() { Release(); }
    void Release();
};

template<class Fn> struct DelayLoadFunctor {
    Holder<HINSTANCE__ *, DoNothingHelper<HINSTANCE__ *>, FreeLibraryHelper> library;
    Fn *invoke;
    long Init(HINSTANCE__ *, const char *);
};

// mscoree's GetRequestedRuntimeInfo.
typedef long __stdcall RuntimeInfoFn(const unsigned short *exe, const unsigned short *version,
    const unsigned short *config, unsigned long startupFlags, unsigned long infoFlags, unsigned short *directory,
    unsigned long directorySize, unsigned long *directoryLen, unsigned short *buffer, unsigned long bufferSize,
    unsigned long *bufferLen);

template<>
__declspec(noinline) long DelayLoadFunctor<RuntimeInfoFn>::Init(HINSTANCE__ *module, const char *)
{
    RuntimeInfoFn *fn = (RuntimeInfoFn *)GetProcAddress(module, "GetRequestedRuntimeInfo");
    if (!fn) {
        long error = GetLastError();
        return error <= 0 ? error : 0x80070000 | (error & 0xffff);
    }
    invoke = fn;
    return 0;
}

// Looks the runtime up through the meta host policy, first the one the process asks for, then one able to run v4.0.0
// images; if both fail, asks mscoree which version it would take. No caller passes the arguments 2 to 5 anything but 0,
// and the whole-program build put the zeros in.
// @ 0x1013e440 forced 0,1,14,16,17/2,3,4,5,6,8,9,10,11,12,7,13,15; reg _policy$1 ecx; reg _policy$2 ecx
long GetCLRRuntimeInfoHelper(ICLRRuntimeInfo **runtime, const unsigned short *, IStream *, unsigned short *,
                             unsigned long *, unsigned short *imageVersion, unsigned long *imageVersionLen)
{
    long hr;
    unsigned long configFlags;
    {
        ICLRMetaHostPolicy *policy = 0;
        hr = GetCLRMetaHostPolicy(&policy);
        if (hr < 0)
            return hr;
        configFlags = 0;
        hr = policy->GetRequestedRuntime(0x40, 0, 0, 0, 0, imageVersion, imageVersionLen, &configFlags,
                                         IID_ICLRRuntimeInfo, (void **)runtime);
        if (hr != 0) {
            unsigned short version[0x100];
            unsigned long versionLen = 0x100;
            wcscpy_s(version, 0x100, L"v4.0.0");
            hr = policy->GetRequestedRuntime(0x48, 0, 0, version, &versionLen, imageVersion, imageVersionLen,
                                             &configFlags, IID_ICLRRuntimeInfo, (void **)runtime);
        }
    }
    if (hr != 0) {
        HINSTANCE__ *module;
        {
            HINSTANCE__ *mscoree = 0;
            hr = GetMSCOREE(&mscoree);
            if (hr < 0)
                return hr;
            module = mscoree;
        }
        DelayLoadFunctor<RuntimeInfoFn> getInfo;
        hr = getInfo.Init(module, "GetRequestedRuntimeInfo");
        if (hr < 0)
            return hr;
        unsigned short directory[0x104];
        unsigned long directoryLen = 0x104;
        unsigned short version[0x104];
        unsigned long versionLen = 0x104;
        hr = getInfo.invoke(0, 0, 0, 0, 0x41, directory, 0x104, &directoryLen, version, 0x104, &versionLen);
        if (hr < 0)
            return hr;
        if (hr != 0)
            return 0x80131700;
        {
            ICLRMetaHost *host = 0;
            hr = GetCLRMetaHost(&host);
            if (hr < 0)
                return hr;
            hr = host->GetRuntime(version, IID_ICLRRuntimeInfo, (void **)runtime);
        }
        if (hr != 0)
            return 0x80131700;
        if (imageVersion) {
            wcsncpy_s(imageVersion, *imageVersionLen, version, versionLen);
            *imageVersionLen = versionLen;
        }
    }
    if ((configFlags & 3) == 1)
        hr = (*runtime)->BindAsLegacyV2Runtime();
    return hr;
}

} }
