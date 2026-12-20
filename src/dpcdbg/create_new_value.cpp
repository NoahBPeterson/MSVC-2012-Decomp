// InitD3DCompilerBlobFuncsHandle::create_new_value: resolves the D3D compiler blob entry points.
class rwlock;
extern rwlock *global_symtab_lock;

extern "C" __declspec(dllimport) void *__stdcall GetProcAddress(void *, const char *);
void __stdcall fatal(int, const char *, const char *);
char *__fastcall getmem(unsigned pool, unsigned size);

extern const char g_10022238[];
extern const char g_10022208[];
extern const char g_100221f8[];
extern const char g_10022268[];
extern const char g_10022248[];
extern const char g_10022218[];
extern const char g_100222a0[];

struct D3DCompilerHandle {
    void *hModule;
};
struct InitD3DCompilerHandle;

template <class T, rwlock *&Lock, class Init> struct SingletonPtr {
    operator T();
};

extern SingletonPtr<D3DCompilerHandle *, global_symtab_lock, InitD3DCompilerHandle> D3DCompilerSingleton;

struct D3DCompilerBlobFuncsHandle {
    void *field_0;
    void *field_4;
    void *field_8;
};

struct InitD3DCompilerBlobFuncsHandle {
    static D3DCompilerBlobFuncsHandle *__fastcall create_new_value();
};

// @ 0x10240a00 open 77% other: everything matches except the call of the SingletonPtr conversion: the original leaves ecx untouched (no this), this build loads the singleton's address into ecx (5 bytes); a temporary instead needs a frame. fatal is stdcall + __assume(0) to get the shared fatal tail without stack cleanup.
D3DCompilerBlobFuncsHandle *__fastcall InitD3DCompilerBlobFuncsHandle::create_new_value()
{
    D3DCompilerHandle *compiler = D3DCompilerSingleton;
    D3DCompilerBlobFuncsHandle *h = (D3DCompilerBlobFuncsHandle *)getmem(5, sizeof(D3DCompilerBlobFuncsHandle));
    h->field_0 = GetProcAddress(compiler->hModule, g_10022238);
    if (!h->field_0)
    {
        fatal(0x6d, g_10022268, g_100222a0);
        __assume(0);
    }
    h->field_4 = GetProcAddress(compiler->hModule, g_10022208);
    if (!h->field_4)
    {
        fatal(0x6d, g_10022248, g_100222a0);
        __assume(0);
    }
    h->field_8 = GetProcAddress(compiler->hModule, g_100221f8);
    if (!h->field_8)
    {
        fatal(0x6d, g_10022218, g_100222a0);
        __assume(0);
    }
    return h;
}
