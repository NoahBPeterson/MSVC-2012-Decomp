// build: /Zc:wchar_t-
// Compiles the HLSL text of a function with the D3D compiler and keeps the shader it gives.
#include <string.h>
#pragma intrinsic(strlen)
struct tagBV { unsigned *first; };
struct tagFUNC {
    char field_0[0x20];
    unsigned flags;
};
struct ID3D10Blob {
    virtual long __stdcall QueryInterface(const void *, void **) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual void *__stdcall GetBufferPointer() = 0;
    virtual unsigned long __stdcall GetBufferSize() = 0;
};
struct callStubInfo {
    char field_0[0x50];
    tagBV *mathIncludes;                            // 0x50
    char field_54[4];
    ID3D10Blob *shader;                             // 0x58
};
class IntrinsicsIncludeHandler { public: bool Init(); };
template<int Pool, class T> T *Allocate();

namespace Concurrency {
class __declspec(dllimport) reader_writer_lock {
public:
    void __thiscall lock();
    void __thiscall lock_read();
    void __thiscall unlock();
};
}
extern Concurrency::reader_writer_lock g_103fa564; // held for writing when a compilation has to run alone

struct D3DCompilerHandle {
    void *module;
    long (__stdcall *compile)(const void *source, unsigned size, const char *sourceName, const void *defines,
                              IntrinsicsIncludeHandler *include, const char *entry, const char *target,
                              unsigned flags, unsigned effectFlags, ID3D10Blob **code, ID3D10Blob **messages);
};
class rwlock;
extern rwlock *global_symtab_lock;
struct InitD3DCompilerHandle;
template<class T, rwlock *&Lock, class Init> class SingletonPtr {
    T value;
public:
    operator T();
};
extern SingletonPtr<D3DCompilerHandle *, global_symtab_lock, InitD3DCompilerHandle> d3dCompilerHandle;

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> DumpAmpShaderInfo;
extern __declspec(thread) int tls_dcf4;
extern __declspec(thread) int tls_11598;
int IsDPDebugInfoGenerationEnabled();
extern "C" callStubInfo *sub_102342d0();
extern "C" int sub_1022fb00(tagFUNC *, const char *messages);
extern "C" void sub_1022cd10(ID3D10Blob *);
__declspec(noreturn) void __cdecl fatal(int, ...);

enum {
    COMPILE_DEBUG = 1, COMPILE_SKIP_OPTIMIZATION = 4, COMPILE_IEEE_STRICTNESS = 0x2000,
    COMPILE_OPTIMIZATION_LEVEL2 = 0xc000,
};
const long OutOfMemory = 0x8007000e;

static __forceinline long Compile(const char *source, IntrinsicsIncludeHandler *include, unsigned flags,
                                  ID3D10Blob **code, ID3D10Blob **messages)
{
    D3DCompilerHandle *compiler;
    unsigned length = strlen(source);
    compiler = d3dCompilerHandle;
    return compiler->compile(source, length, "CppAMP_kernel", 0, include, "__kernel_stub", "cs_5_0", flags, 0,
                             code, messages);
}

// @ 0x1022c6f0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24; frame align pad; conv ??B?$SingletonPtr@PAUD3DCompilerHandle@@$E?global_symtab_lock@@3PAVrwlock@@AUInitD3DCompilerHandle@@@@QAEPAUD3DCompilerHandle@@XZ dead=0
extern "C" void sub_1022c6f0(tagFUNC *func, const char *source)
{
    int reported = 0;
    ID3D10Blob *code = 0;
    ID3D10Blob *messages = 0;
    unsigned flags = tls_dcf4 ? COMPILE_OPTIMIZATION_LEVEL2 : COMPILE_SKIP_OPTIMIZATION;
    if (IsDPDebugInfoGenerationEnabled())
        flags |= COMPILE_DEBUG;
    if (func->flags & 0x1000)
        flags |= COMPILE_IEEE_STRICTNESS;
    IntrinsicsIncludeHandler *include = 0;
    if (sub_102342d0()->mathIncludes->first) {
        include = Allocate<8, IntrinsicsIncludeHandler>();
        include->Init();
    }
    g_103fa564.lock_read();
    long result = Compile(source, include, flags, &code, &messages);
    g_103fa564.unlock();
    if (result == OutOfMemory) {
        g_103fa564.lock();
        result = Compile(source, include, flags, &code, &messages);
        g_103fa564.unlock();
        if (result == OutOfMemory)
            fatal(0x3c);
    }
    if (messages)
        reported = sub_1022fb00(func, (const char *)messages->GetBufferPointer());
    if (code) {
        sub_102342d0()->shader = code;
        if (DumpAmpShaderInfo.value)
            sub_1022cd10(code);
    } else {
        if (!reported)
            fatal(1, L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2dpc.cpp", 0x2b3b);
        tls_11598 = 1;
    }
    if (messages)
        messages->Release();
}
