// build: ltcg
// Delay-load functors that resolve through the mscoree DLL (imeta.obj).
// The whole-program link is needed for the dead name argument below.
struct HINSTANCE__;
extern "C" __declspec(dllimport) void *__stdcall GetProcAddress(void *, const char *);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();

namespace LegacyActivationShim { namespace Util {

long GetMSCOREE(HINSTANCE__ **);
template <class T> const char *delayFuncName();
template <> const char *delayFuncName<int __stdcall(unsigned char *, unsigned long, unsigned char **, unsigned long *)>() { return "StrongNameTokenFromPublicKey"; }
template <> const char *delayFuncName<void __stdcall(unsigned char *)>() { return "StrongNameFreeBuffer"; }

template <class T> struct DelayLoadFunctor {
    void *field_0;
    void *field_4;
    void *field_8;
    long Init(HINSTANCE__ *h, const char *name);
};
template <class T>
long DelayLoadFunctor<T>::Init(HINSTANCE__ *h, const char *)
{
    field_8 = GetProcAddress(h, delayFuncName<T>());
    if (!field_8) {
        unsigned long e = GetLastError();
        if ((long)e > 0) field_8 = (void *)((e & 0xffff) | 0x80070000);
        else field_8 = (void *)e;
    }
    return 0;
}

template <class T> struct MscoreeFunctor {
    void *field_0;
    void *field_4;
    void *field_8;
    long Init(const char *name);
};
template <class T>
long MscoreeFunctor<T>::Init(const char *name)
{
    HINSTANCE__ *h = 0;
    int r = GetMSCOREE(&h);
    if (r >= 0) { return ((DelayLoadFunctor<T> *)this)->Init(h, name); }
    return r;
}
// @ 0x101f1cf0 exact
template struct MscoreeFunctor<int __stdcall(unsigned char *, unsigned long, unsigned char **, unsigned long *)>;
// @ 0x101f1d20 exact
template struct MscoreeFunctor<void __stdcall(unsigned char *)>;

}}
