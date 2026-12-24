// build: ltcg /GS /Zc:wchar_t-
// TypeSystem::Builder::ReadTypeInfo (typeSysBuild.obj): reads which type indexes a module uses, and which were merged,
// from its IL, finds the provider of its type records (a PDB, or the IL itself) and creates the types.
#include "inline_hash_b269.h"

struct tagILMAP {
    const unsigned char *next;
};
struct tagMOD;
enum tagMEMPOOL { POOL_38 = 38 };

typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
    unsigned char pool;
};
tagBV *BvAllocPbv(tagMEMPOOL pool);
tagSBV *SbvAlloc(tagBV *);
tagSBV *SbvGetOrAddNode(tagBV *, unsigned long bit);
void SbvOr(tagBV *, tagBV *);
long loread(tagILMAP *);
unsigned long tiread(tagILMAP *);

struct _GUID {
    unsigned long Data1;
    unsigned short Data2, Data3;
    unsigned char Data4[8];
};
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned page, unsigned long flags, const char *text,
    int length, unsigned short *wide, int size);

extern std::_Nil g_103fa94e;                    // the library's _Nil_obj

namespace std {
template<class _Val_types> class _Vector_val {
public:
    typedef typename _Val_types::value_type value_type;
    };
template<class _Myvec> class _Vector_const_iterator {
public:
    typedef typename _Myvec::value_type value_type;
    __forceinline explicit _Vector_const_iterator(value_type *_Where) : _Ptr(_Where) { }
    bool operator==(const _Vector_const_iterator &) const;
    value_type *_Ptr;
    };
template<class _Myvec> class _Vector_iterator : public _Vector_const_iterator<_Myvec> {
public:
    __forceinline explicit _Vector_iterator(value_type *_Where) : _Vector_const_iterator<_Myvec>(_Where) { }
    };
template<class _Ty, class _Alloc> class vector {
public:
    typedef _Vector_iterator<_Vector_val<_Simple_types<_Ty> > > iterator;
    __forceinline iterator begin() { return (iterator(_Myfirst)); }
    __forceinline iterator end() { return (iterator(_Mylast)); }
    __forceinline _Ty &front() { return (*_Myfirst); }
    void push_back(const _Ty &);
    _Ty *_Myfirst;
    _Ty *_Mylast;
    _Ty *_Myend;
    };
}

template<int Pool, class T> T *Allocate();
template<int Pool, class T, class Arg> T *Allocate(Arg &&);

static __forceinline unsigned long ReadTypeIndex(tagILMAP *il)      // tiread
{
    unsigned long value = 0;
    int shift = 0;
    unsigned char byte;
    do {
        byte = *il->next++;
        value |= (byte & 0x7f) << shift;
        shift += 7;
    } while (byte & 0x80);
    return value;
}

static __forceinline void SetBit(tagBV *set, unsigned long bit)
{
    unsigned long base = bit & ~0x3f;
    tagSBV **link = &set->head;
    tagSBV *node;
    for (node = *link; node; node = *link) {
        if (node->firstBit >= base)
            break;
        link = &node->next;
    }
    if (!node || node->firstBit != base) {
        node = SbvAlloc(set);
        node->firstBit = base;
        node->next = *link;
        *link = node;
    }
    node->bits |= BIT_masks[bit & 0x3f];
}

static __forceinline void SetBitByCall(tagBV *set, unsigned long bit)
{
    SbvGetOrAddNode(set, bit)->bits |= BIT_masks[bit & 0x3f];
}

namespace TypeSystem {

#pragma pack(push, 1)
struct lfTypeServer2 {                          // LF_TYPESERVER2, after its length
    unsigned short leaf;
    _GUID signature;                            // 2
    unsigned age;                               // 12
    char name[1];                               // 16
};
#pragma pack(pop)
struct OriginalTR {
    const lfTypeServer2 *record;
    int length;
};
typedef std::vector<OriginalTR, UTCPoolAllocator<38, OriginalTR> > OriginalTRVec;
typedef std::unordered_map<unsigned int, unsigned int, std::hash<unsigned int>,
    std::equal_to<unsigned int>, UTCPoolAllocator<35, std::pair<unsigned int, unsigned int> > > Uu35;
typedef std::unordered_map<unsigned int, unsigned int, std::hash<unsigned int>,
    std::equal_to<unsigned int>, UTCPoolAllocator<38, std::pair<unsigned int, unsigned int> > > Uu38;
typedef std::unordered_map<unsigned int, std::pair<int, long>, std::hash<unsigned int>,
    std::equal_to<unsigned int>, UTCPoolAllocator<36, std::pair<unsigned int, std::pair<int, long> > > > PchMap;

class TRP {
public:
    int field_0;
    int field_4;
    tagBV *indices;                             // 8: the type indexes in use
    int field_c;
    Uu35 *merged;                               // 10
};
class ILTRP : public TRP {
public:
    static ILTRP *New(OriginalTRVec *, PchMap *, tagBV *, int, int, tagMOD *);
};
class Merger {
public:
    static Merger *New();
};
typedef std::vector<TRP *, UTCPoolAllocator<36, TRP *> > TRPVec;

class Builder {
public:
    int field_0;
    Merger *merger;                             // 4
    int field_8;
    TRPVec *providers;                          // c
    TRP *GetPdb(tagMOD *, unsigned short *, _GUID, unsigned, int);
    void MergeAndCreateTypes(Uu38 *, Uu35 *, tagBV *, TRP *, tagMOD *);
    int ReadTypeInfo(tagILMAP *, tagMOD *, OriginalTRVec *, Uu35 *, PchMap *, tagBV *, int, int);
};

}
template<> TypeSystem::TRPVec::iterator std::find(TypeSystem::TRPVec::iterator, TypeSystem::TRPVec::iterator,
    TypeSystem::TRP *const &);                  // a call
namespace TypeSystem {

static __forceinline int IsTypeServer(OriginalTRVec *records)
{
    return records->front().record->leaf == 0x1515 ? 1 : 0;
}

TRP *OpenPdb(unsigned short *path, _GUID signature, unsigned age);
void FullPath(unsigned short *path, const unsigned short *name);

// Stand-ins with the original's unread arguments, which the link then does not pass.
__declspec(noinline) TRP *Builder::GetPdb(tagMOD *, unsigned short *name, _GUID signature, unsigned age, int)
{
    unsigned short path[0x104];
    FullPath(path, name);
    _GUID guid = signature;
    if (!field_0)
        field_0 = 0x11;
    return OpenPdb(path, guid, age);
}
__declspec(noinline) void Builder::MergeAndCreateTypes(Uu38 *forward, Uu35 *, tagBV *types, TRP *provider, tagMOD *mod)
{
    provider->field_4 = (int)forward + (int)types;
    provider->field_c = (int)mod;
}

// @ 0x10133650 open 87% other: with `speed on` nearly every instruction is there (registers aside); left: the call of GetPdb passes the GUID as the last stack argument (GetPdb, 0x1013beb0, reads it at ebp+0x18, after the age and the int), and ours in the declared place whatever the stand-in's body; and the original has one exit and one `return 0`, ours two copies
int Builder::ReadTypeInfo(tagILMAP *il, tagMOD *mod, OriginalTRVec *records, Uu35 *merged, PchMap *pch, tagBV *used,
    int first, int count)
{
    if (!merger)
        merger = Merger::New();
    int n = loread(il);
    Uu38 *forward = Allocate<38, Uu38>(17);
    Uu38 *backward = Allocate<38, Uu38>(17);
    for (int i = 0; i < n; i++) {
        unsigned from = tiread(il);
        unsigned to = tiread(il);
        if (to != from) {
            forward->_Insert(std::pair<const unsigned, unsigned>(from, to), g_103fa94e);
            backward->_Insert(std::pair<const unsigned, unsigned>(to, from), g_103fa94e);
        }
    }

    TRP *provider;
    if (IsTypeServer(records)) {
        OriginalTR record = records->front();
        unsigned short name[0x104];
        MultiByteToWideChar(0, 1, record.record->name, -1, name, 0x104);
        provider = GetPdb(mod, name, record.record->signature, record.record->age, first);
        if (!provider)
            return 0;
        if (provider->indices)
            SbvOr(provider->indices, used);
        else
            provider->indices = used;
    } else {
        provider = ILTRP::New(records, pch, used, first, count, mod);
        if (!provider)
            return 0;
    }
    provider->merged = merged;

    n = loread(il);
    tagBV *types = BvAllocPbv(POOL_38);
    types->pool = POOL_38;
    for (int i = 0; i < n; i++) {
        unsigned type = ReadTypeIndex(il);
        SetBit(types, type);
        Uu38::iterator it = backward->lower_bound_keyeq(type);
        if (!(it == backward->end()))
            SetBitByCall(types, it._Ptr->_Myval.second);
    }
    MergeAndCreateTypes(forward, merged, types, provider, mod);

    if (!providers)
        providers = Allocate<36, TRPVec>();
    TRPVec *all = providers;
    if (std::find(all->begin(), all->end(), provider) == all->end())
        all->push_back(provider);
    return 1;
}
}
