// build: ltcg /GS /Zc:wchar_t- /EHs-c- /Ob1
#include "activation.h"
extern "C" __declspec(dllimport) long __stdcall LoadLibraryShim(const unsigned short *,
    const unsigned short *, void *, HINSTANCE__ **);

namespace LegacyActivationShim {
namespace Util {
// The two flags as an array: the original protects a local of this class with a /GS cookie and puts it next to the
// cookie, above the other local. With two bools it does neither.
template<> class Holder<HINSTANCE__ *, DoNothingHelper<HINSTANCE__ *>, FreeLibraryHelper> {
public:
    HINSTANCE__ *value;
    bool state[2];                              // assigned, suppressed
    Holder() { state[0] = false; state[1] = false; }
    ~Holder() { Release(); }
    void Release();
};
template<class Fn> struct DelayLoadFunctor {
    Holder<HINSTANCE__ *, DoNothingHelper<HINSTANCE__ *>, FreeLibraryHelper> library;
    Fn *invoke;
    long Init(HINSTANCE__ *, const char *);
};
template<class Fn> struct MscoreeFunctor : DelayLoadFunctor<Fn> {
    __declspec(noinline) long Init(const char *name)
    {
        HINSTANCE__ *module = 0;
        long hr = GetMSCOREE(&module);
        if (hr < 0)
            return hr;
        return DelayLoadFunctor<Fn>::Init(module, name);
    }
};
typedef void __stdcall FreeBuffer(unsigned char *);
template<> long DelayLoadFunctor<FreeBuffer>::Init(HINSTANCE__ *module, const char *)
{
    FreeBuffer *fn = (FreeBuffer *)GetProcAddress(module, "StrongNameFreeBuffer");
    if (!fn) {
        long error = GetLastError();
        return error <= 0 ? error : 0x80070000 | (error & 0xffff);
    }
    invoke = fn;
    return 0;
}
}

// @ 0x1013db90 forced 0,1,2,6/3,4,5
void StrongNameFreeBuffer(unsigned char *buffer)
{
    if (Util::HasNewActivationAPIs()) {
        ICLRStrongName *name = 0;
        if (Util::GetCLRStrongName(&name) >= 0)
            name->StrongNameFreeBuffer(buffer);
    } else {
        Util::MscoreeFunctor<Util::FreeBuffer> freeBuffer;
        if (freeBuffer.Init("StrongNameFreeBuffer") >= 0)
            freeBuffer.invoke(buffer);
    }
}

#pragma strict_gs_check(on)     // for `guard`, whose flags are two bools here
// @ 0x1013dd90 forced 0,1,2,3,5/4
long LoadLibraryShim(const unsigned short *file, const unsigned short *version,
                     void *reserved, HINSTANCE__ **module)
{
    long hr;
    if (Util::HasNewActivationAPIs()) {
        Util::Holder<ICLRRuntimeInfo *, Util::DoNothingHelper<ICLRRuntimeInfo *>,
                     Util::ReleaseHelper<ICLRRuntimeInfo *> > guard;
        ICLRRuntimeInfo *runtime = 0;
        hr = Util::GetCLRRuntimeInfo(&runtime, version, 0, 0, 0);
        if (hr >= 0)
            hr = runtime->LoadLibrary(file, module);
    } else {
        hr = ::LoadLibraryShim(file, version, reserved, module);
    }
    return hr;
}

// Keep the output slot variable while specializing the other arguments to ALink.
long LoadALinkLibrary(HINSTANCE__ **module)
{
    return LegacyActivationShim::LoadLibraryShim(L"alink.dll", 0, 0, module);
}
}

struct IALink : ClrUnknown {
    virtual long __stdcall Init(ClrUnknown *, void *) = 0;
};
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<IALink *, ValidateNoWorkerWrite> g_103f9984;
extern AccessControlled<HINSTANCE__ *, ValidateNoWorkerWrite> g_103f9988;
struct IMetaUnknown;
extern IMetaUnknown *g_103fa950;
__declspec(noreturn) void __cdecl fatal(int, ...);
void IMetaUnloadALink();

// @ 0x1013dd20 forced 0,3,6,8,1,5,4,2,7; shrinkwrap off
void IMetaLoadALink()
{
    if (LegacyActivationShim::LoadLibraryShim(L"alink.dll", 0, 0, &g_103f9988.value) < 0)
        fatal(108, L"alink.dll");
    typedef long (__stdcall *Create)(const _GUID &, IALink **);
    Create create = (Create)GetProcAddress(g_103f9988.value, "CreateALink");
    long hr = create(IID_IALink, &g_103f9984.value);
    if (hr < 0)
        fatal(102, hr);
    hr = g_103f9984.value->Init(((ClrUnknown *)g_103fa950), 0);
    if (hr < 0) {
        IMetaUnloadALink();
        fatal(102, hr);
    }
}
