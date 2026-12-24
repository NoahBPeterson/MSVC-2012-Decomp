// build: ltcg /GS /EHs-c- /Ob1
// LegacyActivationShim::StrongNameTokenFromPublicKey from imeta.obj.
// New activation APIs: ICLRStrongName::StrongNameTokenFromPublicKey (vtable +0x6c);
// old ones: the mscoree delay-load functor.

struct HINSTANCE__;
extern "C" __declspec(dllimport) void *__stdcall GetProcAddress(HINSTANCE__ *, const char *);

struct ICLRStrongName;

namespace LegacyActivationShim {

namespace Util {
bool HasNewActivationAPIs();
long GetCLRStrongName(ICLRStrongName **);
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

extern "C" char g_1003a80c[];
template <class T> const char *delayFuncName();
template <> const char *delayFuncName<int __stdcall(
    unsigned char *, unsigned long, unsigned char **, unsigned long *)>() { return g_1003a80c; }

template<class Fn> struct DelayLoadFunctor {
    Holder<HINSTANCE__ *, DoNothingHelper<HINSTANCE__ *>, FreeLibraryHelper> library;
    Fn *invoke;
    long Init(HINSTANCE__ *, const char *);
};
template<class Fn> struct MscoreeFunctor : DelayLoadFunctor<Fn> {
    long Init(const char *name);
};

template<class Fn>
__declspec(noinline) long DelayLoadFunctor<Fn>::Init(HINSTANCE__ *module, const char *)
{
    Fn *proc = (Fn *)GetProcAddress(module, delayFuncName<Fn>());
    if (!proc)
        return -1;
    this->invoke = proc;
    return 0;
}

template<class Fn>
__declspec(noinline) long MscoreeFunctor<Fn>::Init(const char *name)
{
    HINSTANCE__ *module = 0;
    long hr = GetMSCOREE(&module);
    if (hr < 0)
        return hr;
    return DelayLoadFunctor<Fn>::Init(module, name);
}
} // namespace Util

// The ICLRStrongName vtable as far as this shim reaches: the token method is at +0x6c.
struct ICLRStrongNameVtbl {
    void *slots[27];                            // 0x00 .. 0x68
    long (__stdcall *StrongNameTokenFromPublicKey)(
        ICLRStrongName *, unsigned char *, unsigned long, unsigned char **, unsigned long *);
};

typedef int __stdcall StrongNameTokenFn(
    unsigned char *, unsigned long, unsigned char **, unsigned long *);

// @ 0x1013dbe0 forced 0,1,2,8/3,4,5,6,7
int StrongNameTokenFromPublicKey(unsigned char *key, unsigned long cbKey,
                                 unsigned char **token, unsigned long *cbToken)
{
    if (Util::HasNewActivationAPIs()) {
        ICLRStrongName *name = 0;
        long hr = Util::GetCLRStrongName(&name);
        if (hr >= 0) {
            hr = (*(ICLRStrongNameVtbl **)name)->StrongNameTokenFromPublicKey(
                name, key, cbKey, token, cbToken);
            return hr >= 0;
        }
        return 0;
    } else {
        long hr;
        int result = 1;
        {
            Util::MscoreeFunctor<StrongNameTokenFn> functor;
            hr = functor.Init("StrongNameTokenFromPublicKey");
            if (hr >= 0)
                result = functor.invoke(key, cbKey, token, cbToken);
        }
        if (hr < 0)
            return 0;
        return result;
    }
}

} // namespace LegacyActivationShim
