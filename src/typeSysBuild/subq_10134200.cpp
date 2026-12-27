// build: ltcg
// TypeSystem::Builder::CreateVftable: makes the vftable of a rich type, or reuses one.
namespace TypeSystem { struct Vftable; }
struct tagRICHTYPE {
    char field_0[0x20];
    TypeSystem::Vftable *vftables;
};
struct tagMOD {
    tagMOD *next;
    void *symtab;
};
struct tagSYMBOL {
    tagSYMBOL *link;
    char *name;
};
enum tagSSR_TYPE { SSR_1 = 1 };
enum tagMEMPOOL { POOL_27 = 0x27 };
tagSYMBOL *newsym(tagSSR_TYPE, tagMEMPOOL);
char *pstrdup(const char *, tagMEMPOOL);
unsigned long newkey();
unsigned long SSSetKey(tagSYMBOL *, unsigned long);
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
struct ThreadState {
    char field_0[0x850];
    tagMOD *module;
    void *symtab;
};
__declspec(thread) ThreadState tls_0;

char *getmem(unsigned pool, unsigned size);
template<int Pool, class T> class UTCPoolAllocator;
template<int Pool, class T> T *Allocate();

// The library pieces, by hand: the original calls lower_bound, the comparison and push_back.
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
// These two have bodies so that the link sees they do not keep the addresses they get.
template<class V> __declspec(noinline) bool _List_const_iterator<V>::operator!=(const _List_const_iterator &right) const
{
    return ptr != right.ptr;
}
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
    typedef _List_iterator<List> iterator;
    typename iterator::Node *head;
    iterator lower_bound(const typename Traits::key_type &);
};
template<class Traits> __declspec(noinline)
typename _Hash<Traits>::iterator _Hash<Traits>::lower_bound(const typename Traits::key_type &key)
{   // stand-in
    iterator it;
    for (it.ptr = head->next; it.ptr != head && it.ptr->value.first != key; it.ptr = it.ptr->next)
        ;
    return it;
}
template<class T, class A> class vector {
public:
    void push_back(const T &);
};
}

#pragma pack(push, 1)
struct lfVftable {
    unsigned short leaf;
    unsigned type;                              // 2: the class that owns the table
    unsigned baseVftable;                       // 6
    unsigned offsetInObjectLayout;              // a
    unsigned length;
    char names[1];                              // 12: the table's own name first
};
#pragma pack(pop)

namespace TypeSystem {
typedef std::_Hash<std::_Umap_traits<unsigned, tagRICHTYPE *,
    std::_Uhash_compare<unsigned, std::hash<unsigned>, std::equal_to<unsigned> >,
    UTCPoolAllocator<35, std::pair<unsigned, tagRICHTYPE *> >, false> > TypeMap;

struct Vftable {
    typedef std::vector<Vftable *, UTCPoolAllocator<34, Vftable *> > Vftables;

    tagSYMBOL *symbol;                          // 0
    void *slots;                                // 4
    tagRICHTYPE *owner;                         // 8
    Vftable *base;                              // c
    Vftables *derived;                          // 10
    unsigned long offset;                       // 14
    Vftable *next;                              // 18
};
class TRP {
public:
    virtual void slot_0() = 0;
    virtual void Begin() = 0;
    virtual const lfVftable *GetVftableRecord(unsigned id) = 0;
    virtual void End() = 0;
    int field_4;
    void *indices;
    TypeMap *types;
};
Vftable *VftableAtOffset(tagRICHTYPE *type, unsigned long offset);

class Builder {
public:
    tagSYMBOL *GetSymbol(const char *name);
    void UnifyVftableSlots(Vftable *, const lfVftable *, int &);
    void BuildVftableSlots(Vftable *, const lfVftable *);
    void LinkVftableAndOwner(Vftable *, tagRICHTYPE *);
    void MemoizeSymbolInHashTables(tagSYMBOL *);
    void CreateVftable(tagRICHTYPE *derivedType, Vftable *derived, unsigned id, TRP *trp);
};

// Its body (0x10134c60) lets the link see that it does not use this.
__declspec(noinline) void Builder::LinkVftableAndOwner(Vftable *table, tagRICHTYPE *owner)
{
    table->owner = owner;
    Vftable *tail = owner->vftables;
    if (!tail)
        owner->vftables = table;
    else {
        for (; tail->next; tail = tail->next)
            ;
        tail->next = table;
    }
}

// @ 0x10134200 forced 0,2,5,6,7,1,10,11,8,9,15,17,3,4,16,12,13,14; speed off; frame align pad; prio t291 first; reg t291 ebx; reg t282 eax; reg t281 ecx; counts entry=1000 fill
void Builder::CreateVftable(tagRICHTYPE *derivedType, Vftable *derived, unsigned id, TRP *trp)
{
    const lfVftable *record = trp->GetVftableRecord(id);
    TypeMap *types = trp->types;
    unsigned type = record->type;
    TypeMap::iterator it = types->lower_bound(type);
    TypeMap::iterator end;
    end.ptr = types->head;
    if (!(it != end))
        return;
    tagRICHTYPE *owner = it.ptr->value.second;
    tagSYMBOL *symbol = GetSymbol(record->names);
    if (!symbol) {
        tagMOD *module = tls_0.module;
        if (!module) {
            module = ModListHead.value;
            if (module)
                tls_0.symtab = module->symtab;
            tls_0.module = module;
        }
        symbol = newsym(SSR_1, POOL_27);
        symbol->name = pstrdup(record->names, POOL_27);
        SSSetKey(symbol, newkey());
        MemoizeSymbolInHashTables(symbol);
        tls_0.module = module;
    }
    unsigned long offset = record->offsetInObjectLayout;
    Vftable *table = VftableAtOffset(owner, offset);
    if (table) {
        int result;
        UnifyVftableSlots(table, record, result);
    } else {
        table = (Vftable *)getmem(34, sizeof(Vftable));
        table->symbol = symbol;
        table->offset = offset;
        BuildVftableSlots(table, record);
        LinkVftableAndOwner(table, owner);
        if (record->baseVftable)
            CreateVftable(owner, table, record->baseVftable, trp);
    }
    if (derivedType && !derived->base) {
        derived->base = table;
        if (!table->derived)
            table->derived = Allocate<34, Vftable::Vftables>();
        table->derived->push_back(derived);
    }
}
}
