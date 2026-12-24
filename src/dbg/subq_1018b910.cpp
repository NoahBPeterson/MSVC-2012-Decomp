// build: ltcg /EHs-c-
// IdScopeManager::EncodeIdCrossScope from dbg.obj: the cross-scope id of a module/id pair,
// cached in the ids map and allocated per module when first seen. The original calls every library
// member out of line. The bodies of find, insert and the iterator comparisons below, and that of
// AutoWriteLock's constructor, are stand-ins, simpler than the library's: they are only here so that
// the link sees what the callees keep of their arguments, which decides the stack slots.
char *getmem(unsigned pool, unsigned size);

class rwlock {
public:
    void AcquireExclusive();
    void Release();
};
class AutoWriteLock {
    rwlock *lock;                  // 0x00
    bool held;                     // 0x04
public:
    AutoWriteLock(rwlock *, char *, int);
    ~AutoWriteLock() { if (held) lock->Release(); }
};

__declspec(noinline) AutoWriteLock::AutoWriteLock(rwlock *l, char *, int) : lock(l), held(false)
{
    lock->AcquireExclusive();
    held = true;
}

namespace CodeViewInfo {
class DecoratedItemId {
    unsigned long id;
public:
    DecoratedItemId(bool, unsigned long);
    operator unsigned long() const { return id; }
};
struct CrossScopeId {
    unsigned long id;
    explicit CrossScopeId(unsigned long v) : id(v) {}
    bool operator!=(int v) const { return id != v; }
};
}
using CodeViewInfo::DecoratedItemId;
using CodeViewInfo::CrossScopeId;

template<int Pool, class T> class UTCPoolAllocator;

namespace std {
template<class A, class B> struct pair {
    A first;
    B second;
    pair() {}
    pair(const A &a, const B &b) : first(a), second(b) {}
};
template<class A, class B> bool operator==(const pair<A, B> &a, const pair<A, B> &b) { return a.first == b.first && a.second == b.second; }
template<class A, class B> bool operator<(const pair<A, B> &a, const pair<A, B> &b) { return a.first < b.first || a.first == b.first && a.second < b.second; }
template<class T> struct less;
template<class T> struct _Tree_simple_types { typedef T value_type; };
template<class T> struct _Tree_node {
    _Tree_node *left, *parent, *right;
    char color, isNil;
    T value;                       // 0x10
};
template<class Types> class _Tree_val {
public:
    typedef typename Types::value_type value_type;
    typedef _Tree_node<value_type> Node;
};
template<class Val> class _Tree_const_iterator {
public:
    typename Val::Node *node;
    _Tree_const_iterator() {}
    _Tree_const_iterator(typename Val::Node *n) : node(n) {}
    __declspec(noinline) bool operator==(const _Tree_const_iterator &o) const { return node == o.node; }
    __declspec(noinline) bool operator!=(const _Tree_const_iterator &o) const { return !(*this == o); }
};
template<class Val> class _Tree_iterator : public _Tree_const_iterator<Val> {
public:
    _Tree_iterator() {}
    _Tree_iterator(typename Val::Node *n) : _Tree_const_iterator<Val>(n) {}
    typename Val::value_type *operator->() const { return &this->node->value; }
};
template<class K, class T, class Less, class Alloc, bool Multi> class _Tmap_traits {
public:
    typedef K key_type;
    typedef pair<const K, T> value_type;
};
template<class Traits> class _Tree {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef _Tree_val<_Tree_simple_types<value_type> > Val;
    typedef _Tree_iterator<Val> iterator;
    typename Val::Node *head;
    unsigned size;
    iterator end() { return iterator(head); }
    __declspec(noinline) iterator find(const key_type &key)
    {
        typename Val::Node *n = head->parent;
        while (!n->isNil && !(key == n->value.first))
            n = key < n->value.first ? n->left : n->right;
        return iterator(n->isNil ? head : n);
    }
    template<class V> __declspec(noinline) pair<iterator, bool> insert(V &&v)
    {
        pair<iterator, bool> r;
        typename Val::Node *n = (typename Val::Node *)getmem(4, sizeof(typename Val::Node));
        n->left = n->right = head;
        n->parent = head->parent;
        n->color = 0;
        n->isNil = 0;
        ((key_type &)n->value.first) = v.first;
        n->value.second = (unsigned long &)v.second;
        head->parent = n;
        ++size;
        r.first = iterator(n);
        r.second = true;
        return r;
    }
};
template<class K, class Less, class Alloc> class set {
public:
    typedef _Tree_const_iterator<_Tree_val<_Tree_simple_types<K> > > iterator;
    void *head;
    unsigned size;
    pair<iterator, bool> insert(const K &);
};
template<class T, class Alloc> class vector {
public:
    T *first, *last, *end;
    unsigned size() const { return last - first; }
    T &operator[](unsigned i) { return first[i]; }
    void push_back(const T &);
    void resize(unsigned);
};
}

struct tagMOD;
typedef unsigned long Id;
typedef std::pair<tagMOD *, Id> ModuleId;
typedef std::vector<Id, UTCPoolAllocator<4, Id> > IdList;

class IdScopeManager {
public:
    tagMOD *module;                                                                                 // 0x00
    std::_Tree<std::_Tmap_traits<ModuleId, Id, std::less<ModuleId>,
        UTCPoolAllocator<4, std::pair<ModuleId, Id> >, false> > ids;                                // 0x04
    std::set<Id, std::less<Id>, UTCPoolAllocator<4, Id> > used;                                     // 0x0c
    std::_Tree<std::_Tmap_traits<tagMOD *, Id, std::less<tagMOD *>,
        UTCPoolAllocator<4, std::pair<tagMOD *, Id> >, false> > modules;                            // 0x14
    std::vector<tagMOD *, UTCPoolAllocator<4, tagMOD *> > moduleList;                               // 0x1c
    std::vector<IdList, UTCPoolAllocator<4, IdList> > moduleIds;                                    // 0x28
    char field_34[0x14];                                                                            // 0x34
    int moduleCount;                                                                                // 0x48
    char field_4c[4];                                                                               // 0x4c
    Id firstLocalId;                                                                                // 0x50
    tagMOD *importedModule;                                                                         // 0x54

    bool IsIdCrossScope(tagMOD *, Id);
    Id EncodeIdCrossScope(tagMOD *, bool, Id);
};

struct tagMOD {
    char field_0[0x2c8];
    IdScopeManager *scope;         // 0x2c8
    rwlock *lock;                  // 0x2cc
};

// @ 0x1018b910 forced 0,10,11,1,2,3,4,5,7,8,9,6; frame align on; order 3 7 < 8
Id IdScopeManager::EncodeIdCrossScope(tagMOD *source, bool flag, Id id)
{
    if (!IsIdCrossScope(source, id))
        return id;
    if (id < source->scope->firstLocalId)
        source = source->scope->importedModule;

    tagMOD *mod = source;
    Id item = DecoratedItemId(flag, id);
    Id member = item;
    rwlock *lock;
    {
        ModuleId key(source, item);
        lock = module->lock;
        lock->AcquireExclusive();
        auto known = ids.find(key);
        if (known != ids.end()) {
            Id result = known->second;
            lock->Release();
            return result;
        }
    }

    unsigned index;
    {
        auto entry = modules.find(mod);
        if (entry == modules.end()) {
            modules.insert(std::pair<tagMOD *, int>(source, moduleCount));
            index = moduleCount;
            moduleList.push_back(mod);
            ++moduleCount;
            moduleIds.resize(moduleCount);
        } else
            index = entry->second;
    }

    unsigned n;
    {
        IdList &list = moduleIds[index];
        n = list.size();
        list.push_back(member);
    }
    index = ((unsigned short)index | 0xfffff800) << 20 | n;
    ids.insert(std::pair<ModuleId, CrossScopeId>(ModuleId(source, item), CrossScopeId(index)));
    lock->Release();

    tagMOD *owner = mod;
    AutoWriteLock guard(owner->lock, 0, 0);
    owner->scope->used.insert(member);
    return index;
}
