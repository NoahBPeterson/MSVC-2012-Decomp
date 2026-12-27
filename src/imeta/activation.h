#pragma once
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
// The linked wrapper in shim.cpp ignores the optional arguments in these callers.
long GetCLRRuntimeInfo(ICLRRuntimeInfo **out, const unsigned short *, IStream *,
                       unsigned short *, unsigned long *)
{
    RuntimeInfo *info = 0;
    long hr = GetRuntimeInfo(&info, 0, 0, 0, 0);
    if (hr >= 0)
        *out = info->runtime;
    return hr;
}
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
