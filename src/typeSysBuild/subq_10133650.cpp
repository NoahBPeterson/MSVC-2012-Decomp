// build: /GS /Zc:wchar_t-
// TypeSystem::Builder::ReadTypeInfo (typeSysBuild.obj): reads which type indexes a module uses, and which were merged,
// from its IL, finds the provider of its type records (a PDB, or the IL itself) and creates the types.
//
// Not a whole-program build, because c2force's `conv ... params` (GetPdb's _GUID goes behind the 4-byte arguments) is
// refused in one. So __declspec(noalias) below stands for what the original's link knew: that those callees keep no
// address they are given and change none of this function's locals. Their matched bodies agree: std::find (0x1019dac0)
// only reads, push_back (0x101a8cd0) stores the value, Allocate (0x1012ece0) reads the count once. push_back and Allocate
// do write memory of their own, which noalias in the strict sense excludes. The stack slots need it.
#include <intrin.h>
#include "inline_hash_b269.h"

// The two maps from type index to type index. The shared header declares _Insert public; in the original it is
// protected, as its mangled name says. So these maps have a class of their own here, with what this function needs.
typedef std::_Umap_traits<unsigned int, unsigned int,
    std::_Uhash_compare<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int> >,
    UTCPoolAllocator<38, std::pair<unsigned int, unsigned int> >, false> IndexTraits;
extern std::_Nil g_103fa94e;                    // the library's _Nil_obj

template<> class std::_Hash<IndexTraits> : public IndexTraits {
public:
    typedef _List_val<_List_simple_types<value_type> > _Mylist;
    typedef _List_unchecked_iterator<_Mylist> _Unchecked_iterator;
    typedef _List_iterator<_Mylist> iterator;

    __forceinline void Add(value_type &&value) { _Insert((value_type &&)value, g_103fa94e); }
    __forceinline iterator end() { return iterator(_List._Myhead, &_List); }

    // The hash is a loop over the key's bytes, and the mask is read once, after it.
    __forceinline static unsigned HashKey(const unsigned &key)
    {
        const unsigned char *bytes = (const unsigned char *)&key;
        unsigned hash = 2166136261U;
        for (unsigned i = 0; i < sizeof(key); ++i)
            hash = (hash ^ bytes[i]) * 16777619U;
        return hash;
    }
    __forceinline unsigned BucketOf(const unsigned &key) const
    {
        unsigned bucket = HashKey(key);
        unsigned mask = _Mask;
        bucket &= mask;
        if (_Maxidx <= bucket)
            bucket -= (mask >> 1) + 1;
        return bucket;
    }
    __forceinline iterator FindFirst(const unsigned &key)
    {
        unsigned bucket = BucketOf(key);
        for (_Unchecked_iterator where = _Begin(bucket); !(where == _End(bucket)); ++where)
            if (!_Differ(_Kfn(*where), key))
                return !std::equal_to<unsigned>()(key, _Kfn(*where)) ? end() : iterator(where._Ptr, &_List);
        return end();
    }

protected:
    list<value_type, allocator_type> _List;
    _Hash_vec<_Unchecked_iterator> _Vec;        // two for each bucket: its first element and its last
    unsigned _Mask, _Maxidx;
    float _Max_bucket_size;

    __forceinline _Unchecked_iterator _Begin(unsigned bucket) { return _Vec[2 * bucket]; }
    __forceinline _Unchecked_iterator _Unchecked_end() { return _Unchecked_iterator(_List._Myhead, &_List); }
    __forceinline _Unchecked_iterator _End(unsigned bucket)
    {
        if (_Vec[2 * bucket] == _Unchecked_end())
            return _Unchecked_end();
        _Unchecked_iterator last = _Vec[2 * bucket + 1];
        return ++last;
    }
    template<class _Valty, class _Nodety>
    pair<iterator, bool> _Insert(_Valty &&, _Nodety);       // a call
};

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
    __declspec(noalias) void push_back(const _Ty &);
    _Ty *_Myfirst;
    _Ty *_Mylast;
    _Ty *_Myend;
    };
}

template<int Pool, class T> T *Allocate();
template<int Pool, class T, class Arg> __declspec(noalias) T *Allocate(Arg &&);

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

static __forceinline void SetBitByCall(tagBV *set, unsigned long bit)
{
    tagSBV *node = SbvGetOrAddNode(set, bit);
    node->bits |= BIT_masks[bit & 0x3f];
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
template<> __declspec(noalias) TypeSystem::TRPVec::iterator std::find(TypeSystem::TRPVec::iterator,
    TypeSystem::TRPVec::iterator, TypeSystem::TRP *const &);    // a call
namespace TypeSystem {

// The original sets 1 or 0 in two branches and tests that again. The two barriers, which give no code, are invented:
// without them the compiler folds the branches into one test.
static __forceinline int IsTypeServer(OriginalTR &tr)
{
    int isTypeServer;
    if (tr.record->leaf == 0x1515) {            // LF_TYPESERVER2
        _ReadWriteBarrier();
        isTypeServer = 1;
    } else {
        isTypeServer = 0;
    }
    _ReadWriteBarrier();
    return isTypeServer;
}

// A stand-in for 0x101357e0 (subq_101357e0.cpp): like the original it does not read its second argument, and the
// compiler has to see that here. The rest of the body is invented.
__declspec(noinline) void Builder::MergeAndCreateTypes(Uu38 *forward, Uu35 *, tagBV *types, TRP *provider, tagMOD *mod)
{
    provider->field_4 = (int)forward + (int)types;
    provider->field_c = (int)mod;
}

// @ 0x10133650 forced 0,1,2,3,4,5,6,43,8,9,10,11,12,13,14,15,16,17,37,18,19,20,21,27,23,28,29,31,32,33,34,35,36,22,24,39,25,26,42,41,30,44,45,7,46,47,48,49/38,40,50; conv ?GetPdb@Builder@TypeSystem@@QAEPAVTRP@2@PAUtagMOD@@PAGU_GUID@@IH@Z dead=1,4 params; conv ??R?$equal_to@I@std@@QBE_NABI0@Z dead=0; conv ?MergeAndCreateTypes@Builder@TypeSystem@@QAEXPAV?$unordered_map@IIU?$hash@I@std@@U?$equal_to@I@2@V?$UTCPoolAllocator@$0CG@U?$pair@II@std@@@@@std@@PAV?$unordered_map@IIU?$hash@I@std@@U?$equal_to@I@2@V?$UTCPoolAllocator@$0CD@U?$pair@II@std@@@@@4@PAUtagBV@@PAVTRP@2@PAUtagMOD@@@Z dead=2; counts entry=1000000 fill @1=884684 @2=115316 @21=1000000 @22=5945685 @61=994964 @62=5036 @73=0 @74=5036 @77=4864 @78=171 @89=1000000 @90=0 @101=1000000 @102=7647065 @109=163104 @110=7991772 @113=7483961 @114=507811 @117=163104 @118=7483961 @121=5641806 @122=1842155 @153=994473 @154=5527 @181=76789 @182=923211; reg _provider$1 edx; frame align pad; prio _used$GSCopy$1 50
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
        if (to != from)
            forward->Add(std::pair<const unsigned, unsigned>(from, to));
        backward->Add(std::pair<const unsigned, unsigned>(to, from));
    }

    TRP *provider;
    OriginalTR &tr = records->front();
    if (IsTypeServer(tr)) {
        OriginalTR record = tr;
        unsigned short name[0x104];
        MultiByteToWideChar(0, 1, record.record->name, -1, name, 0x104);
        provider = GetPdb(mod, name, record.record->signature, record.record->age, first);
        if (provider) {
            if (provider->indices)
                SbvOr(provider->indices, used);
            else
                provider->indices = used;
        }
    } else {
        provider = ILTRP::New(records, pch, used, first, count, mod);
    }
    if (!provider)
        return 0;
    provider->merged = merged;

    n = loread(il);
    tagBV *types = BvAllocPbv(POOL_38);
    types->pool = POOL_38;
    for (int i = 0; i < n; i++) {
        unsigned type = ReadTypeIndex(il);
        // SbvSetBit, inline. It stands here because it is used once and its branches need counts of their own.
        unsigned long base = type & ~0x3f;
        tagSBV **link = &types->head;
        tagSBV *node;
        for (node = *link; node; node = *link) {
            if (node->firstBit >= base)
                break;
            link = &node->next;
        }
        if (!node || node->firstBit != base) {
            node = SbvAlloc(types);
            node->firstBit = base;
            node->next = *link;
            *link = node;
        }
        node->bits |= BIT_masks[type & 0x3f];
        Uu38::iterator it = backward->FindFirst(type);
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
