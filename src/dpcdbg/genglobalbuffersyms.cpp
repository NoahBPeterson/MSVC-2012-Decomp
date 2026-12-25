// build: /GS
// dpcdbg.obj: the debug records of the global buffers and of the other global symbols.
// The map's classes are declared here with the members this function uses. The original calls find and the iterators'
// comparison and expands the rest, so the rest is __forceinline.
#include <stdio.h>

template<int Pool, class T> class UTCPoolAllocator;

namespace std {
template<class T> struct less;
template<class T> struct _Tree_simple_types;
template<class Types> class _Tree_val;

template<class T1, class T2> struct pair {
    T1 first;
    T2 second;
};
template<class T> struct _Tree_node {
    _Tree_node *_Left, *_Parent, *_Right;
    char _Color, _Isnil;
    T _Myval;
};
template<class Val> class _Tree_const_iterator;
template<class T> class _Tree_const_iterator<_Tree_val<_Tree_simple_types<T> > > {
public:
    _Tree_node<T> *_Ptr;
    __declspec(noinline) bool operator==(const _Tree_const_iterator &right) const { return _Ptr == right._Ptr; }
    __forceinline const T *operator->() const { return &_Ptr->_Myval; }
};
template<class Val> class _Tree_iterator;
template<class T> class _Tree_iterator<_Tree_val<_Tree_simple_types<T> > >
    : public _Tree_const_iterator<_Tree_val<_Tree_simple_types<T> > > {
};

template<class K, class V, class Less, class A, bool Multi> class _Tmap_traits;
template<class Traits> class _Tree;
template<class K, class V, class Less, class A> class _Tree<_Tmap_traits<K, V, Less, A, false> > {
public:
    typedef _Tree_const_iterator<_Tree_val<_Tree_simple_types<pair<K const, V> > > > const_iterator;
    typedef _Tree_iterator<_Tree_val<_Tree_simple_types<pair<K const, V> > > > iterator;
    _Tree_node<pair<K const, V> > *_Myhead;
    unsigned _Mysize;
    iterator find(K const &key);
    __forceinline iterator end()
    {
        iterator it;
        it._Ptr = _Myhead;
        return it;
    }
};
template<class K, class V, class Less, class A> class map : public _Tree<_Tmap_traits<K, V, Less, A, false> > {};
}

struct tagSYMBOL { char field_0[4]; unsigned char *name; };
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;                              // +4
    char field_8[0x30];
    unsigned tagKey;                                // +0x38
    char field_3c[0x14];
    unsigned char flags;                            // +0x50
};
struct tagLOCBLK;
struct tagFUNC { char field_0[0x28]; tagLOCBLK *blocks; };
struct tagBV;
// No pointer in it: /GS then counts it as a buffer and puts it above the ptrInfo, as in the original.
struct tagSBVNEXTPOS { unsigned state[3]; };
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
tagSYM *SymKeyToSym(unsigned long);
struct DPCState { char field_0[0x60]; tagBV *globals; };
extern "C" DPCState *__fastcall sub_102342d0();
struct SYMTYPE;
struct DATASYMHLSL;

// What the module knows of a buffer or texture, by its number.
struct ptrInfo {
    int isBuffer;                                   // or a texture
    int isWritten;                                  // or read only
    unsigned slot;
    int field_c;
    int field_10;
    unsigned dimension;
    int type;
    unsigned count;
    tagSYM *symbol;
};
typedef std::map<unsigned, ptrInfo, std::less<unsigned>,
                 UTCPoolAllocator<0, std::pair<unsigned, ptrInfo> > > BufferMap;

namespace DebugInfoClasses {
class HLSLDbgInfo {
public:
    const DATASYMHLSL *GetGlobalSymInfo(const unsigned char *name);
};
struct DPCDebugSSymbols { char field_0[0x534]; long currentTag; };

class CDPCDbgInfoGenerator {
    void *vtable;
    char field_4[0x10];
    tagFUNC *func;                                  // +0x14
    char field_18[0x28];
    DPCDebugSSymbols *dpcSymbols;                   // +0x40
    unsigned field_44;
    HLSLDbgInfo *hlsl;                              // +0x48
    unsigned field_4c;
    BufferMap *buffers;                             // +0x50
    unsigned bufferCount;                           // +0x54
    void AddSymTagMapping(unsigned, long);
    bool SymTagMappingExists(unsigned);
    void GenerateSymbolRecord(tagSYMBOL *, tagSYM *, tagLOCBLK *, bool, bool);
protected:
    void GenerateSym(unsigned short, const SYMTYPE *);
    void GenGlobalBufferSyms();
};

// @ 0x1023e740 forced frame align on; conv ?GenerateSym@CDPCDbgInfoGenerator@DebugInfoClasses@@IAEXGPBUSYMTYPE@@@Z dead=1; counts entry=0 fill; speed off
void CDPCDbgInfoGenerator::GenGlobalBufferSyms()
{
    for (unsigned i = 1; i <= bufferCount; ++i) {
        BufferMap *map = buffers;                   // kept over the call of find
        BufferMap::const_iterator found = map->find(i);
        if (found == map->end())
            continue;
        ptrInfo info = found->second;
        const char *kind;                           // set first and replaced: ?: gives other branches
        if (info.isBuffer) {
            kind = "_GV_buffer_rw_";
            if (!info.isWritten)
                kind = "_GV_buffer_ro_";
        } else {
            kind = "_GV_texture_rw_";
            if (!info.isWritten)
                kind = "_GV_texture_ro_";
        }
        char name[1024];
        sprintf_s(name, "%s%u", kind, info.slot);
        const DATASYMHLSL *sym = hlsl->GetGlobalSymInfo(reinterpret_cast<const unsigned char *>(name));
        if (sym) {
            AddSymTagMapping(i, dpcSymbols->currentTag);
            GenerateSym(0, reinterpret_cast<const SYMTYPE *>(sym));
        }
    }
    tagSBVNEXTPOS pos;
    tagBV *globals = sub_102342d0()->globals;
    unsigned long key;
    while ((key = SbvNextEx(globals, &pos)) != (unsigned long)-1) {
        tagSYM *sym = SymKeyToSym(key);
        if ((sym->flags & 8) && !SymTagMappingExists(sym->tagKey))
            GenerateSymbolRecord(sym->symbol, sym, func->blocks, false, sym->symbol->name == 0);
        globals = 0;                                // the next bits of the same vector
    }
}

} // namespace DebugInfoClasses
