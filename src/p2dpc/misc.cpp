// build: /GS
// Miscellaneous p2dpc entry points and the shader-descriptor helper.
#include "tuple.h"
#include "pool.h"
#include <map>
#include <stdio.h>

struct tagBLOCK_ {
    char field_0[0x1c];
    Tuple *first, *last;
};
struct BlockRange { tagBLOCK_ *first, *last; };
struct tagFUNC {
    char field_0[8];
    BlockRange *blocks;
    char field_c[0x3c];
    unsigned lineBase;
};
extern __declspec(thread) tagFUNC *tls_dccc;
extern __declspec(thread) unsigned tls_dcbc, tls_dcb0;

struct ptrInfo {
    int field_0;
    int mode;                            // 0x4
    int field_8;
    int unused, readOnly;                // 0xc, 0x10
    int field_14[3];
    tagSYM *sym;                         // 0x20
};
typedef std::map<unsigned, ptrInfo, std::less<unsigned>,
                 UTCPoolAllocator<0, std::pair<unsigned, ptrInfo> > > TagInfoMap;
typedef std::map<unsigned, unsigned, std::less<unsigned>,
                 UTCPoolAllocator<0, std::pair<unsigned, unsigned> > > TagMap;

namespace std {
// The original calls the iterator comparison out of line; its body is here so that
// the compiler knows it leaves the iterator alone.
template<> __declspec(noinline) bool TagInfoMap::const_iterator::operator!=(const TagInfoMap::const_iterator &right) const
{
    return this->_Ptr != right._Ptr;
}
}

struct ShaderState {
    char field_0[0x1c];
    int field_1c;
    int numberedBuffers;                 // 0x20
    char field_24[0x28];
    int field_4c;
    int field_50;
    TagInfoMap *tagInfo;                 // 0x54
    char field_58[0x28];
    TagMap *tagAliases;                  // 0x80
    Tuple *debugInfoTuple;               // 0x84
};

struct GUID;
struct ID3D10Blob {
    virtual long __stdcall QueryInterface(const GUID &riid, void **object);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual void *__stdcall GetBufferPointer();
    virtual unsigned long __stdcall GetBufferSize();
};
struct ID3D11ShaderReflectionVariable {
    virtual long __stdcall GetDesc(void *desc);
    virtual void *__stdcall GetType();
    virtual void *__stdcall GetBuffer();
    virtual unsigned __stdcall GetInterfaceSlot(unsigned arrayIndex);
};
struct ID3D11ShaderReflection {
    virtual long __stdcall QueryInterface(const GUID &riid, void **object);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual long __stdcall GetDesc(void *desc);
    virtual void *__stdcall GetConstantBufferByIndex(unsigned index);
    virtual void *__stdcall GetConstantBufferByName(const char *name);
    virtual long __stdcall GetResourceBindingDesc(unsigned index, void *desc);
    virtual long __stdcall GetInputParameterDesc(unsigned index, void *desc);
    virtual long __stdcall GetOutputParameterDesc(unsigned index, void *desc);
    virtual long __stdcall GetPatchConstantParameterDesc(unsigned index, void *desc);
    virtual ID3D11ShaderReflectionVariable *__stdcall GetVariableByName(const char *name);
    virtual long __stdcall GetResourceBindingDescByName(const char *name, void *desc);
    virtual unsigned __stdcall GetMovInstructionCount();
    virtual unsigned __stdcall GetMovcInstructionCount();
    virtual unsigned __stdcall GetConversionInstructionCount();
    virtual unsigned __stdcall GetBitwiseInstructionCount();
    virtual int __stdcall GetGSInputPrimitive();
    virtual int __stdcall IsSampleFrequencyShader();
    virtual unsigned __stdcall GetNumInterfaceSlots();
    virtual long __stdcall GetMinFeatureLevel(int *level);
    virtual unsigned __stdcall GetThreadGroupSize(unsigned *x, unsigned *y, unsigned *z);
    virtual unsigned __int64 __stdcall GetRequiresFlags();
};
extern "C" const GUID IID_ID3D11ShaderReflection;

// The D3DCompiler entry points, loaded on first use.
struct D3DCompilerHandle {
    void *module;
    void *compile;
    long (__stdcall *reflect)(const void *data, unsigned long size, const GUID &riid, void **reflector);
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

class ShaderDescriptor {
    char field_0[0x1c];
    unsigned flags;                      // 0x1c
    unsigned bufferCount;                // 0x20
    int bufferInfo[1];                   // 0x24: a kind per buffer tag, then an interface slot per buffer
    void SetShaderProperties(ID3D10Blob *code);
};

template <int N, class T> T *__fastcall Allocate();
ShaderState *sub_102342d0();
int IsDPDebugInfoGenerationEnabled();
extern "C" void sub_1022c1f0(Tuple *operand);
tagSYM *sub_10236040(Tuple *t, int create, TagInfoMap *tags);
void sub_10236160(Tuple *t, TagMap *tags);
void sub_102361d0(Tuple *t);
void sub_10236310(Tuple *t);
void sub_10236360(Tuple *t);
tagSYM *sub_10236440(Tuple *t, int create, TagInfoMap *tags);
void sub_10236640(tagSYM *sym, Tuple *t);

// @ 0x1022cb00 open 86% regalloc: with frame align on the size and blocks match; the map pointers sit in edi/memory and the thread block base in ebx (original: ebx, edi with a spill slot, and edx with a spill slot)
// Collects the buffer intrinsics of the stub into the two tag maps and reports static
// operands until the context check intrinsic says to stop.
void DPProcessStubBufferInfoAndContextErrorCheck(tagFUNC *fn)
{
    TagInfoMap *tagInfo = Allocate<0, TagInfoMap>();
    TagMap *tagAliases = Allocate<0, TagMap>();
    int contextChecked = 0;
    Tuple *end = fn->blocks->last->last;
    for (Tuple *t = fn->blocks->first->first->next; t != end; ) {
        Tuple *next = t->next;
        tls_dcbc = t->line;
        if (t->line)
            tls_dcb0 = tls_dccc->lineBase + t->line;
        if (t->flags & TUPLE_IS_INSTR) {
            if (!contextChecked) {
                Tuple *opnd;
                for (opnd = t->dst; opnd; opnd = opnd->next)
                    sub_1022c1f0(opnd);
                for (opnd = t->src; opnd; opnd = opnd->next)
                    sub_1022c1f0(opnd);
            }
            if (t->kind == 0x12) {
                switch (t->intrinNum) {
                case 0x94b:
                    sub_10236360(t);
                    contextChecked = sub_102342d0()->field_1c;
                    break;
                case 0xb7b: {
                    tagSYM *sym = sub_10236440(t, 1, tagInfo);
                    if (!sub_102342d0()->numberedBuffers)
                        sub_10236640(sym, t);
                    break;
                }
                case 0x94c: {
                    tagSYM *sym = sub_10236040(t, 1, tagInfo);
                    if (!sub_102342d0()->numberedBuffers)
                        sub_10236640(sym, t);
                    break;
                }
                case 0x94d:
                    sub_10236160(t, tagAliases);
                    break;
                case 0x94e:
                    sub_102361d0(t);
                    break;
                case 0x94f:
                    sub_10236310(t);
                    break;
                case 0xb8a:
                    if (IsDPDebugInfoGenerationEnabled())
                        sub_102342d0()->debugInfoTuple = t;
                    break;
                }
            }
        }
        t = next;
    }
    sub_102342d0()->tagInfo = tagInfo;
    sub_102342d0()->tagAliases = tagAliases;
}

// @ 0x10237300 open other: needs the thread-local symbol flags and their exact offsets
void UseDwordAddressingMode(tagFUNC *) {}

// @ 0x10236d50 open 94% layout: the walk over the tag map is rotated (its test copied in front, the original tests at the top and jumps back), and the singleton conversion gets the address of its object (original: dead argument)
// Reads the compiled shader's requirements and the interface slot and kind of every buffer.
void ShaderDescriptor::SetShaderProperties(ID3D10Blob *code)
{
    ID3D11ShaderReflection *reflection = 0;
    ((D3DCompilerHandle *)d3dCompilerHandle)->reflect(code->GetBufferPointer(), code->GetBufferSize(),
        IID_ID3D11ShaderReflection, (void **)&reflection);
    if (sub_102342d0()->field_4c)
        flags |= 4;
    if (reflection->GetRequiresFlags() & 1)          // doubles
        flags |= 1;
    if (reflection->GetRequiresFlags() & 0x20)       // 11.1 double extensions
        flags |= 2;
    if (reflection->GetRequiresFlags() & 8)          // 64 UAVs
        flags |= 8;
    if (sub_102342d0()->numberedBuffers) {
        reflection->GetNumInterfaceSlots();
        for (unsigned i = 0; i < bufferCount; ++i) {
            unsigned tag = i + 1;
            if (sub_102342d0()->tagInfo->find(tag)->second.field_0) {
                char name[64];
                sprintf_s(name, "%s%u", "Buffer_", i);
                bufferInfo[bufferCount + i] = reflection->GetVariableByName(name)->GetInterfaceSlot(0);
            } else {
                bufferInfo[bufferCount + i] = -1;
            }
        }
    }
    for (TagInfoMap::iterator it = sub_102342d0()->tagInfo->begin(); it != sub_102342d0()->tagInfo->end(); ++it) {
        unsigned tag = it->first;
        if (tag <= bufferCount) {
            if (it->second.unused)
                bufferInfo[tag - 1] = (it->second.mode != 0) + 3;
            else if (it->second.readOnly && it->second.mode == 1)
                bufferInfo[tag - 1] = 5;
            else
                bufferInfo[tag - 1] = it->second.mode;
        }
    }
}
