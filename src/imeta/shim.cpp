// imeta.obj: COM start-up for the metadata reader and the CLR activation shim wrapper.
// build: ltcg

struct _GUID;
struct IUnknown;
struct ICLRRuntimeInfo;
struct IStream;

extern "C" __declspec(dllimport) long __stdcall CoInitialize(void *reserved);
__declspec(noreturn) void __cdecl fatal(int error, ...);

// The class and interface of the metadata dispenser, and the dispenser itself.
extern "C" const _GUID CLSID_CorMetaDataDispenser;
extern "C" const _GUID IID_IMetaDataDispenserEx;
struct IMetaUnknown;
extern IMetaUnknown *g_103fa950;

namespace LegacyActivationShim {
    namespace Util {
        // What the runtime info starts as: the interface, one reference of it.
        struct RuntimeInfo {
            IMetaUnknown *runtime;
        };
        long __fastcall GetRuntimeInfo(RuntimeInfo **ppInfo, const unsigned short *version,
                                       IStream *pStream, unsigned short *pVersionDir, unsigned long *pFlags);
        long __fastcall GetCLRRuntimeInfo(ICLRRuntimeInfo **ppInfo, const unsigned short *version,
                                          IStream *pStream, unsigned short *pVersionDir, unsigned long *pFlags);
    }
    long __fastcall ClrCoCreateInstance(const _GUID &clsid, IUnknown *outer, unsigned long context,
                                        const _GUID &iid, void **out);
}

// A stand-in for IMetaInit's sake with the callee's meaning, not the original's code (64 bytes; the real one is
// open in imeta.obj). What matters is that it reads none of its arguments, so the whole-program build lets the
// call in IMetaInit skip all of them: the original passes nothing but the argument space.
__declspec(noinline) long __fastcall LegacyActivationShim::ClrCoCreateInstance(const _GUID &, IUnknown *,
                                                                               unsigned long, const _GUID &, void **)
{
    return -1;
}

// A stand-in for GetCLRRuntimeInfo's sake with the callee's meaning, not the original's code (183 bytes; the real
// one is open in imeta.obj). What matters is that it reads its first two arguments and none of the rest, so the
// whole-program build lets the call below pass only the info pointer and the version string.
__declspec(noinline) long __fastcall LegacyActivationShim::Util::GetRuntimeInfo(
    LegacyActivationShim::Util::RuntimeInfo **ppInfo, const unsigned short *, IStream *, unsigned short *, unsigned long *)
{
    *ppInfo = 0;
    return -1;
}

// Initializes COM and creates the metadata dispenser. Throws a compiler fatal error when either step fails.
// @ 0x1013def0 exact
void IMetaInit()
{
    if (CoInitialize(0) < 0 ||
        LegacyActivationShim::ClrCoCreateInstance(CLSID_CorMetaDataDispenser, 0, 1, IID_IMetaDataDispenserEx,
                                                  (void **)&g_103fa950) < 0)
        fatal(0x161);
}

// Returns the runtime info interface for a version string; the interface starts one reference that the caller
// takes over.
// @ 0x1013dfb0 exact
long __fastcall LegacyActivationShim::Util::GetCLRRuntimeInfo(ICLRRuntimeInfo **ppInfo, const unsigned short *version,
                                                              IStream *pStream, unsigned short *pVersionDir,
                                                              unsigned long *pFlags)
{
    LegacyActivationShim::Util::RuntimeInfo *info = 0;
    long hr = LegacyActivationShim::Util::GetRuntimeInfo(&info, version, pStream, pVersionDir, pFlags);
    if (hr < 0)
        return hr;
    *ppInfo = (ICLRRuntimeInfo *)info->runtime;
    return hr;
}
