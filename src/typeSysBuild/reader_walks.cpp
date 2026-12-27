#include "type_builder.h"
#include "type_iterators.h"

struct tagBV;
struct tagSBVNEXTPOS { int fields[3]; };
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
enum tagMEMPOOL { Pool36 = 36, Pool37, RecordPool };
void freemem(tagMEMPOOL);

namespace std {
template<class K, class V> struct pair { K first; V second; };
template<class T> struct _List_simple_types { typedef T value_type; };
template<class Traits> class _List_val : public Traits {};
template<class V> class _List_const_iterator {
public:
    struct Node {
        Node *next, *prev;
        typename V::value_type value;
    };
    Node *ptr;
    bool operator!=(const _List_const_iterator &) const;
};
template<class V> class _List_iterator : public _List_const_iterator<V> {};
template<class T> struct hash;
template<class T> struct equal_to;
template<class K, class H, class E> class _Uhash_compare;
template<class K, class T, class H, class A, bool Multi> class _Umap_traits {
public:
    typedef K key_type;
    typedef pair<const K, T> value_type;
};
template<class Traits> class _Hash {
public:
    typedef _List_val<_List_simple_types<typename Traits::value_type> > List;
    typedef _List_const_iterator<List> const_iterator;
    typename const_iterator::Node *head;
    _List_iterator<List> lower_bound(const typename Traits::key_type &);
};
}

struct lfEasy;
struct lfVftable;
namespace TypeSystem {
typedef std::pair<tagMOD *, tagSYMBOL *> ModuleSymbol;
typedef std::_Uhash_compare<unsigned long, std::hash<unsigned long>, std::equal_to<unsigned long> > KeyCompare;
typedef UTCPoolAllocator<34, std::pair<unsigned long, ModuleSymbol> > MapAllocator;
struct SymbolMap : std::_Hash<std::_Umap_traits<unsigned long, ModuleSymbol, KeyCompare, MapAllocator, true> > {};

// @ 0x10134bd0 forced 0,3,4,5,8,9,7,2,10,1,6; counts entry=1000 bi@13.0=0:0:0 fill; speed off; reg _map$1 edi; reg _module$1 edi
tagSYMBOL *Builder::LookUpSymbolInSSRMap(unsigned long key, tagMOD *mod)
{
    SymbolMap *map = ssrMap;
    if (!map)
        return 0;
    std::_List_iterator<SymbolMap::List> it = map->lower_bound(key);
    SymbolMap::const_iterator end = { map->head };
    // the volatile reads keep the loads in the original's order: node, module, key
    SymbolMap::const_iterator::Node *p = *(SymbolMap::const_iterator::Node *volatile *)&it.ptr;
    tagMOD *module = *(tagMOD *volatile *)&mod;
    unsigned long wanted = key;
    for (;;) {
        it.ptr = p;
        if (!(it != end) || p->value.first != wanted)
            return 0;
        if (p->value.second.first == module)
            return p->value.second.second;
        p = p->next;
    }
}

class PdbTRP {
public:
    void Delete();
};
struct ReaderMap {
    typedef std::pair<unsigned short *const, PdbTRP *> Entry;
    typedef std::_List_const_iterator<std::_List_val<std::_List_simple_types<Entry> > > Iterator;
    Iterator::Node *head;
};

// @ 0x1013b180 forced counts entry=1000 bi@9.0=0:0:0 fill; speed off; reg _this$1 edi; slot _end$2965 -8; slot _it$2966 -4
void Builder::DestroyIntermediateDataStructures()
{
    if (readers) {
        for (ReaderMap::Iterator::Node *p = readers->head; ; ) {
            p = p->next;
            ReaderMap::Iterator end = { readers->head }, it = { p };
            if (!(it != end))
                break;
            p->value.second->Delete();
        }
    }
    readers = 0;
    field_4 = 0;
    records = 0;
    freemem(Pool36);
    freemem(Pool37);
    freemem(RecordPool);
}

class TRP {
public:
    virtual const lfEasy *GetTypeRecord(unsigned, int *) = 0;
    virtual void StartReadingVftableRecords() = 0;
    virtual const lfVftable *GetVftableRecord(unsigned) = 0;
    virtual void EndReadingVftableRecords() = 0;
    void *merged;
    tagBV *indices;
};
struct ReaderVector : std::vector<TRP *, UTCPoolAllocator<34, TRP *> > {};

// @ 0x101349c0 forced 0,2,3,4,5,6,7,1; counts entry=1000 bi@9.0=0:0:0 fill; speed off; shrinkwrap off; reg reader ebx; reg t183 esi; slot _it$3043 -4; slot _end$3042 -8
void Builder::ConnectVftablesWithTypes()
{
    if (!field_0)
        return;
    for (TRP **p = records->first; ; ++p) {
        ReaderVector::const_iterator end = { records->last }, it = { p };
        if (!(it != end))
            break;
        TRP *reader = *p;
        reader->StartReadingVftableRecords();
        tagSBVNEXTPOS pos;
        for (tagBV *indices = reader->indices; ; indices = 0) {
            unsigned long i = SbvNextEx(indices, &pos);
            if (i == -1)
                break;
            CreateVftable(0, 0, i, reader);
        }
        reader->EndReadingVftableRecords();
        freemem(RecordPool);
    }
}
}
