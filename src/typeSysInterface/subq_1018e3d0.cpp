// build: ltcg
// TypeSystem::ComputeTypeDerivedSizes (typeSysInterface.obj): how many types derive from each class, itself included,
// worked out from the leaves of the class graph up.
// The library's list and vector are declared by hand, with what the original inlines and nothing else: a c2force
// `counts` line keeps c2 from inlining anything but __forceinline functions.
#include "pool.h"

struct tagRICHTYPE;

struct TypeList {
    tagRICHTYPE *type;
    TypeList *next;
};

struct tagRICHTYPE {
    unsigned id;                 // 0
    unsigned kind : 8;           // 4: 3 and 4 are classes, 5 is a qualified type
    unsigned : 24;
    char field_8[8];
    TypeList *bases;             // 0x10
    union {
        TypeList *derived;       // 0x14
        tagRICHTYPE *unqualified;
    };
    char field_18[0xc];
    unsigned derivedSize;        // 0x24
};

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled {
public:
    __forceinline T Get() const { __assume(this != 0); return value; }
    T value;
};

namespace std {
struct _Iterator_base0 {};
template <class T> struct _Simple_types {
    typedef T value_type;
    typedef T *pointer;
};
template <class Types> class _Vector_val {
public:
    typedef typename Types::pointer pointer;
    typedef typename Types::value_type value_type;
};
template <class Vector> class _Vector_const_iterator {
public:
    __forceinline _Vector_const_iterator(typename Vector::pointer p) : _Ptr(p) {}
    __forceinline const typename Vector::value_type &operator*() const { return *_Ptr; }
    __forceinline _Vector_const_iterator &operator++() { ++_Ptr; return *this; }
    __declspec(noinline) bool operator!=(const _Vector_const_iterator &other) const { return _Ptr != other._Ptr; }
    typename Vector::pointer _Ptr;
};
template <class T, class A> class vector {
public:
    typedef _Vector_const_iterator<_Vector_val<_Simple_types<T> > > const_iterator;
    __forceinline unsigned size() const { return _Mylast - _Myfirst; }
    __forceinline const_iterator begin() { return const_iterator(_Myfirst); }
    __forceinline const_iterator end() { return const_iterator(_Mylast); }
    __forceinline T &operator[](unsigned i) { return _Myfirst[i]; }
    vector(unsigned count)
    {
        _Myfirst = _Mylast = (T *)getmem(8, count * sizeof(T));
        _Myend = _Myfirst + count;
        for (; count; --count)
            *_Mylast++ = T();
    }
    T *_Myfirst, *_Mylast, *_Myend;
};
template <class T> struct _List_node {
    _List_node *_Next, *_Prev;
    T _Myval;
};
template <class T> struct _List_simple_types {
    typedef _List_node<T> *_Nodeptr;
};
template <class Types> class _List_val {
public:
    typedef typename Types::_Nodeptr _Nodeptr;
};
template <class List, class Base> class _List_unchecked_const_iterator {
public:
    __forceinline _List_unchecked_const_iterator(typename List::_Nodeptr p) : _Ptr(p) {}
    typename List::_Nodeptr _Ptr;
};
template <class List> class _List_const_iterator {
public:
    __forceinline _List_const_iterator(typename List::_Nodeptr p) : _Ptr(p) {}
    typename List::_Nodeptr _Ptr;
};
template <class List> class _List_iterator : public _List_const_iterator<List> {
public:
    __forceinline _List_iterator(typename List::_Nodeptr p) : _List_const_iterator<List>(p) {}
};
template <class T, class A> class list {
public:
    typedef _List_val<_List_simple_types<T> > _Myt;
    typedef _List_iterator<_Myt> iterator;
    typedef _List_const_iterator<_Myt> const_iterator;
    typedef _List_unchecked_const_iterator<_Myt, _Iterator_base0> _Unchecked_const_iterator;
    __declspec(noinline) bool empty() const { return _Mysize == 0; }
    __declspec(noinline) iterator erase(const_iterator where)
    {
        _List_node<T> *node = where._Ptr;
        _List_node<T> *next = node->_Next;
        node->_Prev->_Next = next;
        next->_Prev = node->_Prev;
        --_Mysize;
        return iterator(next);
    }
    template <class V> __declspec(noinline) void _Insert(_Unchecked_const_iterator where, V &&value)
    {
        _List_node<T> *next = where._Ptr;
        _List_node<T> *node = (_List_node<T> *)getmem(8, sizeof(_List_node<T>));
        node->_Myval = value;
        node->_Next = next;
        node->_Prev = next->_Prev;
        ++_Mysize;
        next->_Prev = node;
        node->_Prev->_Next = node;
    }
    __forceinline iterator begin() { return iterator(_Myhead->_Next); }
    __forceinline T &front() { return begin()._Ptr->_Myval; }
    __forceinline void pop_front() { erase(begin()); }
    __forceinline void push_back(const T &value) { _Insert(_Unchecked_const_iterator(_Myhead), value); }
    _List_node<T> *_Myhead;
    unsigned _Mysize;
};
}

typedef std::vector<tagRICHTYPE *, UTCPoolAllocator<34, tagRICHTYPE *> > TypeTable;
typedef std::vector<unsigned, UTCPoolAllocator<8, unsigned> > CountVector;
typedef std::list<tagRICHTYPE *, UTCPoolAllocator<8, tagRICHTYPE *> > WorkList;

template <int Pool, class T> T *Allocate();
template <int Pool, class T, class A> __declspec(noinline) T *Allocate(A &&argument)
{
    void *storage = getmem(Pool, sizeof(T));
    return storage ? new (storage) T(argument) : 0;
}
enum tagMEMPOOL;
void freemem(tagMEMPOOL pool);

static __forceinline tagRICHTYPE *Unqualified(tagRICHTYPE *type)
{
    while (type->kind == 5)
        type = type->unqualified;
    return type;
}

namespace TypeSystem {
extern AccessControlled<TypeTable *, ValidateNoWorkerWrite> typeTable;

// @ 0x1018e3d0 forced 0,1,2,3,11,4,6,7,8,9,10,12,13,14,16,17,18,19,21,22,23,24,25,26,27,20/5,15; speed off; counts entry=1000 fill bi@41.0=0:0:0 bi@81.0=0:0:0 bi@105.0=0:0:0 L5=1/1000 L7#1=500/500 L7#2=10/490 L16=1/1000 L23=1/5 L26=9/1; reg _base$1 edx
void ComputeTypeDerivedSizes()
{
    WorkList *worklist = Allocate<8, WorkList>();
    CountVector *counts = Allocate<8, CountVector>(typeTable.Get()->size() + 1);

    for (TypeTable::const_iterator it = typeTable.Get()->begin(); it != typeTable.Get()->end(); ++it) {
        tagRICHTYPE *type = *it;
        if (type->kind == 4 || type->kind == 3) {
            unsigned count = 0;
            for (TypeList *d = Unqualified(type)->derived; d; d = d->next)
                ++count;
            (*counts)[type->id] = count;
            if (count == 0)
                worklist->push_back(type);
        }
    }
    while (!worklist->empty()) {
        tagRICHTYPE *type = worklist->front();
        worklist->pop_front();
        unsigned size = 1;
        for (TypeList *d = Unqualified(type)->derived; d; d = d->next)
            size += d->type->derivedSize;
        type->derivedSize = size;
        for (TypeList *b = Unqualified(type)->bases; b; b = b->next) {
            tagRICHTYPE *base = b->type;
            --(*counts)[base->id];
            if ((*counts)[base->id] == 0)
                worklist->push_back(base);
        }
    }
    freemem((tagMEMPOOL)8);
}
} // namespace TypeSystem
