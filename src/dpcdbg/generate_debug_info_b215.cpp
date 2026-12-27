// build: ltcg /EHs-c- /GS /Zc:wchar_t-
// dpcdbg.obj: the debug information of a function that is compiled to HLSL.
typedef unsigned short wchar;
struct tagSYMBOL;
struct tagFUNC;
class rwlock;
extern rwlock *global_symtab_lock;

char *getmem(unsigned pool, unsigned size);
extern "C" tagSYMBOL *__fastcall DbgGetDebugSSectionForSymbol(tagSYMBOL *, int);
extern "C" __declspec(dllimport) int __cdecl _ui64tow_s(unsigned long long, wchar *, unsigned, int);
extern "C" __declspec(dllimport) int __cdecl wcscat_s(wchar *, unsigned, const wchar *);
extern "C" unsigned __cdecl wcslen(const wchar *);
#pragma intrinsic(wcslen)

struct tagMOD {
    char field_0[0x394];
    unsigned long flags;                            // +0x394: 0x1000 with debug information
};
struct tagSYMBOL {
    char field_0[8];
    tagMOD *mod;                                    // +8
};
struct tagFUNC {
    tagSYMBOL *symbol;
};

struct IBlob {
    virtual long __stdcall QueryInterface(const void *, void **);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual void *__stdcall GetBufferPointer();
    virtual unsigned long __stdcall GetBufferSize();
};
struct D3DCompilerBlobFuncsHandle {
    long (__stdcall *getBlobPart)(const void *, unsigned long, int, unsigned, IBlob **);
    long (__stdcall *setBlobPart)(const void *, unsigned long, int, unsigned, const void *, unsigned long, IBlob **);
    long (__stdcall *stripShader)(const void *, unsigned long, unsigned, IBlob **);
};
enum { BLOB_PRIVATE_DATA = 10, STRIP_DEBUG_INFO = 2, KERNEL_NAME_ID = 0x8000000d };
struct InitD3DCompilerBlobFuncsHandle;
struct InitD3DCompilerHandle;
template <class T, rwlock *&Lock, class Init> class SingletonPtr {
public:
    operator T();
};
struct D3DCompilerHandle {
    char field_0[0xc];
    SingletonPtr<D3DCompilerBlobFuncsHandle *, global_symtab_lock, InitD3DCompilerBlobFuncsHandle> blobFuncs;
};
extern SingletonPtr<D3DCompilerHandle *, global_symtab_lock, InitD3DCompilerHandle> d3dCompilerHandle;

struct callStubInfo {
    char field_0[0x58];
    IBlob *shader;                                  // +0x58
};
callStubInfo *sub_102342d0();
void sub_1023f8f0(wchar *name);                     // file_line_N
void sub_1023f940(wchar *name);                     // the module's GUID

namespace CPPCollectionClasses {
struct PoolHeader {
    void *next, *previous;
    unsigned char used;                             // +8
    unsigned char field_9;
    unsigned short field_a;
    unsigned size;
};
template <int Pool> struct PooledMemoryAllocator {
    static void Reset();
};
template <class Alloc> struct GrowableBuffer {
    void *data;
    unsigned length;
    unsigned size;
    bool ownsBuffer;                                // +0xc
    __forceinline ~GrowableBuffer()
    {
        if (ownsBuffer && data)
            ((PoolHeader *)data - 1)->used = 0;
    }
};
template <class T, int N, class Alloc> struct Array : GrowableBuffer<Alloc> {
    unsigned char storage[N * sizeof(T)];
    unsigned count;
    __forceinline ~Array() {}
};
}

namespace DebugInfoClasses {
typedef CPPCollectionClasses::PooledMemoryAllocator<0> PoolAlloc0;
struct Relocation {
    int kind;
    unsigned offset;
    tagSYMBOL *symbol, *target;
};
class DebugSSubsection {
    int kind;
    CPPCollectionClasses::Array<unsigned char, 1024, PoolAlloc0> bytes;
    CPPCollectionClasses::Array<Relocation, 16, PoolAlloc0> relocations;
public:
    __forceinline ~DebugSSubsection() {}
};
struct __declspec(novtable) Emitter {
    virtual void f0();
};
class __declspec(novtable) DPCDebugSSymbols : public Emitter, public DebugSSubsection {
    unsigned field_530, field_534, field_538;
public:
    DPCDebugSSymbols();
    __forceinline ~DPCDebugSSymbols() {}
    void db_entry(tagFUNC *);
};
class V7DebugSSectionWriter {
public:
    unsigned long AddSubsection(DebugSSubsection &);
    unsigned AppendWriterToDebugList(tagFUNC *);
};
}
template <int Pool, class T, class A> T *__fastcall Allocate(A);

// @ 0x1023e180 forced counts entry=0 fill; speed off; conv @DbgGetDebugSSectionForSymbol@8 dead=1; conv ??B?$SingletonPtr@PAUD3DCompilerHandle@@$E?global_symtab_lock@@3PAVrwlock@@AUInitD3DCompilerHandle@@@@QAEPAUD3DCompilerHandle@@XZ dead=0
void DPCGenerateDebugInfoForFunc(tagFUNC *func)
{
    CPPCollectionClasses::PooledMemoryAllocator<0>::Reset();
    if (func->symbol->mod->flags & 0x1000) {
        DebugInfoClasses::V7DebugSSectionWriter *writer;
        {
            tagSYMBOL *section = DbgGetDebugSSectionForSymbol(func->symbol, 0);
            writer = Allocate<0, DebugInfoClasses::V7DebugSSectionWriter, tagSYMBOL *&>(section);
        }
        DebugInfoClasses::DPCDebugSSymbols symbols;
        symbols.db_entry(func);
        writer->AddSubsection(symbols);
        writer->AppendWriterToDebugList(func);

        IBlob *stripped, *named;
        // The shader without its own debug information.
        callStubInfo *state = sub_102342d0();
        {
            IBlob *shader = state->shader;
            unsigned long size = shader->GetBufferSize();
            void *bytes = shader->GetBufferPointer();
            stripped = 0;
            D3DCompilerHandle *compiler = d3dCompilerHandle;
            D3DCompilerBlobFuncsHandle *funcs = compiler->blobFuncs;
            funcs->stripShader(bytes, size, STRIP_DEBUG_INFO, &stripped);
            shader->Release();
            state->shader = stripped;
        }

        // A name by which debuggers and profilers find it: GUID;file_line_N;size.
        wchar kernel[1024], module[40], length[260];
        sub_1023f8f0(kernel);
        sub_1023f940(module);
        _ui64tow_s(state->shader->GetBufferSize(), length, 260, 10);
        unsigned nameSize = (wcslen(module) + wcslen(kernel) + wcslen(length)) * sizeof(wchar)
            + sizeof(unsigned long) + 3 * sizeof(wchar);
        wchar *name = (wchar *)getmem(8, nameSize);
        *(unsigned long *)name = KERNEL_NAME_ID;
        name[2] = 0;
        wcscat_s(name, nameSize / sizeof(wchar), module);
        wcscat_s(name, nameSize / sizeof(wchar), L";");
        wcscat_s(name, nameSize / sizeof(wchar), kernel);
        wcscat_s(name, nameSize / sizeof(wchar), L";");
        wcscat_s(name, nameSize / sizeof(wchar), length);
        {
            IBlob *shader = state->shader;
            unsigned long size = shader->GetBufferSize();
            void *bytes = shader->GetBufferPointer();
            named = 0;
            D3DCompilerHandle *compiler = d3dCompilerHandle;
            D3DCompilerBlobFuncsHandle *funcs = compiler->blobFuncs;
            funcs->setBlobPart(bytes, size, BLOB_PRIVATE_DATA, 0, name, nameSize, &named);
            shader->Release();
            state->shader = named;
        }
    }
}
