// Builds the HLSL debug information from the PDB part of the shader blob.
#include <map>
#include "pool.h"
struct LocalSymInfo;
class CompareUTFStrings {
public:
    bool operator()(const unsigned char *, const unsigned char *);
};
typedef std::map<const unsigned char *, LocalSymInfo, CompareUTFStrings,
                 UTCPoolAllocator<8, std::pair<const unsigned char *, LocalSymInfo> > > LocalSymMap;
typedef std::map<unsigned, long, std::less<unsigned>,
                 UTCPoolAllocator<8, std::pair<unsigned, long> > > TagMap;
template <int Pool, class T> T *__fastcall Allocate();
struct IBlob {
    virtual long __stdcall QueryInterface(const void *, void **);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual void *__stdcall GetBufferPointer();
    virtual unsigned long __stdcall GetBufferSize();
};
struct DPCState { char field_0[0x58]; IBlob *shader; };
extern "C" DPCState *__fastcall sub_102342d0();
class rwlock;
extern rwlock *global_symtab_lock;
struct D3DCompilerBlobFuncsHandle {
    long (__stdcall *getBlobPart)(const void *, unsigned long, int, unsigned, IBlob **);
};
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
unsigned short *__fastcall GetDPCallSiteInfoStr();
__declspec(noreturn) void __cdecl fatal(int, ...);
namespace DebugInfoClasses {
class HLSLDbgInfo {
    void *field_0;
    void *field_4;
    void *field_8;
    void *field_c;
    void *field_10;
    void *field_14;
    void *field_18;
    void *field_1c;
    LocalSymMap *locals;
    TagMap *tags;
    bool ReadHLSLDebugInfoFromPDB(void *, unsigned);
public:
    HLSLDbgInfo();
};
// @ 0x1023dc60 forced conv ??B?$SingletonPtr@PAUD3DCompilerHandle@@$E?global_symtab_lock@@3PAVrwlock@@AUInitD3DCompilerHandle@@@@QAEPAUD3DCompilerHandle@@XZ dead=0
HLSLDbgInfo::HLSLDbgInfo()
    : field_0(0), field_4(0), field_8(0), field_c(0), field_10(0), field_14(0), field_18(0), field_1c(0),
      locals(0), tags(0)
{
    locals = Allocate<8, LocalSymMap>();
    tags = Allocate<8, TagMap>();
    IBlob *shader = sub_102342d0()->shader;
    unsigned long size = shader->GetBufferSize();
    void *bytes = shader->GetBufferPointer();
    IBlob *pdb = 0;
    D3DCompilerHandle *compiler = d3dCompilerHandle;
    D3DCompilerBlobFuncsHandle *funcs = compiler->blobFuncs;
    if (funcs->getBlobPart(bytes, size, 9, 0, &pdb) || !pdb
        || !ReadHLSLDebugInfoFromPDB(pdb->GetBufferPointer(), pdb->GetBufferSize()))
        fatal(0x1c3, GetDPCallSiteInfoStr());
}
}
