// build: /EHs-c-
// ecg.obj: ECGUpdateConstructorVftableCallTargets - walks the constructor/vftable call
// targets of a call-graph node, marking the nodes it has seen this pass with a generation
// number and handing each one to ECGUpdateVirtualCallTargets.
//
// The pieces of <list> the function uses are written out here, with the library's names. The members that the original
// inlines are __forceinline: with a profile forced, c2 leaves the library's own inline members as calls.
template <int Pool, class T> class UTCPoolAllocator { };

namespace std {

struct _Iterator_base0 { };

template <class T> struct _List_node {
    _List_node *_Next;          // 0x00
    _List_node *_Prev;          // 0x04
    T _Myval;                   // 0x08
};

template <class T> struct _List_simple_types {
    typedef T value_type;
    typedef _List_node<T> *_Nodeptr;
};

template <class Types> class _List_val {
public:
    typedef typename Types::value_type value_type;
    typedef typename Types::_Nodeptr _Nodeptr;
    _Nodeptr _Myhead;           // 0x00
    unsigned _Mysize;           // 0x04
};

template <class List, class Base = _Iterator_base0> class _List_unchecked_const_iterator {
public:
    typedef typename List::_Nodeptr _Nodeptr;
    __forceinline _List_unchecked_const_iterator(_Nodeptr node) : _Ptr(node) { }
    _Nodeptr _Ptr;
};

template <class List> class _List_const_iterator : public _List_unchecked_const_iterator<List> {
public:
    typedef typename List::_Nodeptr _Nodeptr;
    __forceinline _List_const_iterator(_Nodeptr node) : _List_unchecked_const_iterator<List>(node) { }
    __forceinline const typename List::value_type &operator*() const { return this->_Ptr->_Myval; }
    __forceinline _List_const_iterator &operator++() { this->_Ptr = this->_Ptr->_Next; return *this; }
    __declspec(noinline) bool operator!=(const _List_const_iterator &right) const { return this->_Ptr != right._Ptr; }
};

template <class List> class _List_iterator : public _List_const_iterator<List> {
public:
    typedef typename List::_Nodeptr _Nodeptr;
    __forceinline _List_iterator(_Nodeptr node) : _List_const_iterator<List>(node) { }
};

template <class T, class Alloc> class list : public _List_val<_List_simple_types<T> > {
public:
    typedef _List_val<_List_simple_types<T> > _Mybase;
    typedef _List_unchecked_const_iterator<_Mybase> _Unchecked_const_iterator;
    typedef _List_const_iterator<_Mybase> const_iterator;
    typedef _List_iterator<_Mybase> iterator;
    __forceinline iterator begin() { return iterator(this->_Myhead->_Next); }
    __forceinline iterator end() { return iterator(this->_Myhead); }
    __forceinline void push_back(const T &value) { _Insert<const T &>(_Unchecked_const_iterator(this->_Myhead), value); }
    __declspec(noinline) bool empty() const { return this->_Mysize == 0; }
    iterator erase(const_iterator);
    template <class Value> void _Insert(_Unchecked_const_iterator, Value);
};

} // namespace std

struct tagRICHTYPE;
struct tagCALLGRAPHNODE;

template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<unsigned, ValidateNoWorkerWrite> g_103e72b0;      // generation counter

struct CallSite {
    CallSite *next;             // 0x00
    char field_4[8];            // 0x04
    tagCALLGRAPHNODE *target;   // 0x0c
    char field_10[4];           // 0x10
    unsigned char flags_14;     // 0x14
};

struct CalleeLink {
    CalleeLink *next;           // 0x00
    tagCALLGRAPHNODE *target;   // 0x04
};

struct SiteEntry {
    char field_0[0x10];         // 0x00
    CalleeLink *callees;        // 0x10
    char field_14[4];           // 0x14
};

#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[0xc];
    CallSite *calls;            // 0x0c
    char field_10[0x80];        // 0x10
    unsigned mark : 31;         // 0x90
    unsigned field_93_7 : 1;
    char field_94[0x1f];        // 0x94
    unsigned char flags;        // 0xb3
    char field_b4[0x40];        // 0xb4
    unsigned short firstSite;   // 0xf4
    unsigned short endSite;     // 0xf6
    SiteEntry *sites;           // 0xf8
};
#pragma pack(pop)

typedef std::list<tagCALLGRAPHNODE *, UTCPoolAllocator<8, tagCALLGRAPHNODE *> > NodeList;

template <int Pool, class T> T *Allocate();
void ECGUpdateVirtualCallTargets(tagCALLGRAPHNODE *, tagRICHTYPE *);

// The node goes through one variable of the caller, whose address the list takes.
static __forceinline void AddUnmarked(NodeList *work, tagCALLGRAPHNODE *&item, tagCALLGRAPHNODE *target)
{
    item = target;
    if (target->mark != g_103e72b0.value) {
        target->mark = g_103e72b0.value;
        work->push_back(item);
    }
}

// @ 0x10190010 forced 0,15,16,17,18,1,2,3,4,5,6,10,11,12,13,21,22,24,25,26,27,7,8,9,14,19,20,23; counts entry=1000 bi@29.0=0:0:0 bi@85.0=0:0:0 fill; speed off; frame align pad; reg ?g_103e72b0.value@@3IA$2 eax; reg ?g_103e72b0.value@@3IA$3 eax; reg t520 eax; reg t493 ecx; reg t494 ecx; reg t515 ecx; reg t499 ecx; reg t500 ecx; reg t510 ecx; reg t504 ecx; reg t505 ecx; reg t502 ecx; reg s302 edx; reg s301 edx; reg _entry$1 edx; reg s304 edx; corder _item$ < _work$ < _seen$
void __fastcall ECGUpdateConstructorVftableCallTargets(tagCALLGRAPHNODE *node, tagRICHTYPE *type)
{
    tagCALLGRAPHNODE *item = node;
    NodeList *work = Allocate<8, NodeList>();
    NodeList *seen = Allocate<8, NodeList>();

    node->mark = ++g_103e72b0.value;
    seen->push_back(item);

    for (CallSite *site = node->calls; site; site = site->next) {
        if (site->flags_14 & 8)
            AddUnmarked(work, item, site->target);
    }

    while (!work->empty()) {
        NodeList::iterator top = work->begin();
        tagCALLGRAPHNODE *current = *top;
        item = current;
        work->erase(top);
        seen->push_back(item);

        for (CallSite *site = current->calls; site; site = site->next)
            AddUnmarked(work, item, site->target);

        if (current->flags & 2) {
            for (unsigned short i = current->firstSite; i < current->endSite; i++) {
                SiteEntry *entry = &current->sites[i - current->firstSite];
                __assume(entry != 0);
                for (CalleeLink *link = entry->callees; link; link = link->next)
                    AddUnmarked(work, item, link->target);
            }
        }
    }

    for (NodeList::iterator it = seen->begin(); it != seen->end(); ++it)
        ECGUpdateVirtualCallTargets(*it, type);
}
