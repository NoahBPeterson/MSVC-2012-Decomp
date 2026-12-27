// build: /GS
// Reads back what the compiled shader needs: feature flags, interface slots and the kind of every buffer.
#include <stdio.h>
template<int Pool, class T> class UTCPoolAllocator {
};
struct ptrInfo {
    int isBuffer;
    int mode;                            // 0x4
    int field_8;
    int unused, readOnly;                // 0xc, 0x10
    int field_14[4];
};
// The map's tree with the declarations of the compiler's own <xtree>, cut down to what is used here. The profile that
// stands in the marker changes what is inlined, so the pieces that are always inlined are __forceinline or plain fields.
namespace std {
template<class T> struct less {
};
template<class A, class B> struct pair {
    A first;
    B second;
};
template<class T> struct _Tree_simple_types {
    typedef T value_type;
};
template<class Traits> class _Tree_val {
public:
    struct Node {
        Node *left, *parent, *right;
        unsigned flags;
        typename Traits::value_type value;
    };
};
struct _Iterator_base0 {
};
template<class Tree, class Base> class _Tree_unchecked_const_iterator {
public:
    typename Tree::Node *node;
    _Tree_unchecked_const_iterator &operator++();
};
template<class Tree> class _Tree_const_iterator : public _Tree_unchecked_const_iterator<Tree, _Iterator_base0> {
public:
    __declspec(noinline) bool operator!=(const _Tree_const_iterator &other) const
    {
        return this->node != other.node;
    }
};
template<class Tree> class _Tree_iterator : public _Tree_const_iterator<Tree> {
public:
    __forceinline _Tree_iterator() {}
    __forceinline _Tree_iterator(const _Tree_iterator &other) { this->node = other.node; }
};
template<class K, class V, class L, class A, bool M> class _Tmap_traits {
};
template<class T> class _Tree;
template<class K, class V, class L, class A, bool M> class _Tree<_Tmap_traits<K, V, L, A, M> > {
public:
    typedef _Tree_val<_Tree_simple_types<pair<const K, V> > > Tree;
    typedef _Tree_iterator<Tree> iterator;
    typename Tree::Node *head;
    iterator find(const K &);
    __forceinline iterator begin()
    {
        iterator first;
        first.node = head->left;
        return first;
    }
    __forceinline iterator end()
    {
        iterator last;
        last.node = head;
        return last;
    }
};
}
typedef std::_Tree<std::_Tmap_traits<unsigned, ptrInfo, std::less<unsigned>,
                   UTCPoolAllocator<0, std::pair<unsigned, ptrInfo> >, false> > TagInfoMap;
struct callStubInfo {
    char field_0[0x20];
    int numberedBuffers;                 // 0x20
    char field_24[0x28];
    int field_4c;
    int field_50;
    TagInfoMap *tagInfo;                 // 0x54
};
callStubInfo *sub_102342d0();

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

struct ShaderDescriptor {
private:
    char field_0[0x1c];
    unsigned flags;                      // 0x1c
    unsigned bufferCount;                // 0x20
    int bufferInfo[1];                   // 0x24: a kind per buffer tag, then an interface slot per buffer
    void SetShaderProperties(ID3D10Blob *code);
};


// @ 0x10236d50 forced 0,1,2,3,4,5,6,7,8,17,18,19,22,20,21,9,10,12,13,14,23,25,26,24,15,16,11; conv ??B?$SingletonPtr@PAUD3DCompilerHandle@@$E?global_symtab_lock@@3PAVrwlock@@AUInitD3DCompilerHandle@@@@QAEPAUD3DCompilerHandle@@XZ dead=0; counts entry=1000 bi@113.0=0:0:0 fill; speed off; reg t381 esi
// Reads the compiled shader's requirements and the interface slot and kind of every buffer.
void ShaderDescriptor::SetShaderProperties(ID3D10Blob *code)
{
    ID3D11ShaderReflection *reflection = 0;
    D3DCompilerHandle *compiler = d3dCompilerHandle;
    compiler->reflect(code->GetBufferPointer(), code->GetBufferSize(),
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
            if (sub_102342d0()->tagInfo->find(tag).node->value.second.isBuffer) {
                char name[64];
                sprintf_s(name, "%s%u", "Buffer_", i);
                bufferInfo[bufferCount + i] = reflection->GetVariableByName(name)->GetInterfaceSlot(0);
            } else {
                bufferInfo[bufferCount + i] = -1;
            }
        }
    }
    for (TagInfoMap::iterator it = sub_102342d0()->tagInfo->begin();; ++it) {
        TagInfoMap::Tree::Node *node = it.node;
        TagInfoMap::iterator end;
        end.node = sub_102342d0()->tagInfo->head;
        if (!(it != end))
            break;
        unsigned tag = node->value.first;
        const ptrInfo &info = node->value.second;
        if (tag <= bufferCount) {
            if (info.unused)
                bufferInfo[tag - 1] = (info.mode != 0) + 3;
            else if (info.readOnly && info.mode == 1)
                bufferInfo[tag - 1] = 5;
            else
                bufferInfo[tag - 1] = info.mode;
        }
    }
}
