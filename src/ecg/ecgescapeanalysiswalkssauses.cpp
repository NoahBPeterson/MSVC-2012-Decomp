// build: ltcg /EHs-c-
// Escape analysis: follows values from use to use through the SSA form and notes the class types
// that pointers among them let escape.
#include "pool.h"

struct tagFUNC;
struct tagRICHTYPE {
    unsigned id;
    unsigned char kind;
    char field_5[0xb];
    tagRICHTYPE *pointee;
    tagRICHTYPE *base;
};
struct tagBV;
enum tagMEMPOOL { POOL_FUNC = 8 };
class Tuple;
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[0x17];
    int number;
};
// What SSA form knows of one definition.
struct SsaDef {
    char field_0[0x14];
    unsigned field_14;      // its number, above two flags
    Tuple *instruction;     // the instruction it stands in
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind, flags;
    char field_e[0xa];
    SsaDef *definition;
    char field_1c[0xc];
    tagSYM *reg;
    char field_2c[4];
    Tuple *results;
};
struct ThreadState {
    char field_0[8];
    struct SsaState { char field_0[0x114d4]; unsigned definitionCount; } ssa; // at +8
};
__declspec(thread) ThreadState tls_0;
extern const unsigned long RegAttrib[];
tagBV *FbvCreate(tagMEMPOOL, unsigned long);
void FbvSetBit(tagBV *, unsigned long);
unsigned char FbvTestAndSetBit(tagBV *, unsigned long);
void BvFreePbv(tagBV *);
tagRICHTYPE *ECGGetTupleType(Tuple *);
tagRICHTYPE *ECGInvasionAnalysisGetEscapingTypeClosure(tagRICHTYPE *, tagBV *, int);
int sub_1018abd0(Tuple *);
namespace TypeSystem {
// As in typeSysInterface/ptrclass.cpp. It leaves ecx alone, which the function below relies on.
__declspec(noinline) int IsPointerToClassOrStructure(tagRICHTYPE *type)
{
    if (type->kind == 7) {
        tagRICHTYPE *t = type->pointee;
        if (t) {
            while (t->kind == 5)
                t = t->base;
            if (t->kind == 3 || t->kind == 4)
                return 1;
        }
    }
    return 0;
}
}

// The parts of std::list used below, declared by hand (as in the neighbour subq_1018ab10.cpp): the
// profile that the block order is proven with takes in only what is marked __forceinline, and
// the original has all of these inlined but operator!=, clear, erase and _Insert.
namespace std {
struct _Iterator_base0 { };
template<class _Ty> struct _List_simple_types {
    typedef _Ty value_type;
};
template<class _Ty> struct _List_node {
    _List_node *_Next;
    _List_node *_Prev;
    _Ty _Myval;
};
template<class _Val_types> class _List_val {
public:
    typedef typename _Val_types::value_type value_type;
    typedef _List_node<value_type> *_Nodeptr;
};

template<class _Mylist, class _Base = _Iterator_base0> class _List_unchecked_const_iterator : public _Base {
public:
    typedef typename _Mylist::_Nodeptr _Nodeptr;
    __forceinline _List_unchecked_const_iterator(_Nodeptr _Pnode) : _Ptr(_Pnode) { }
    _Nodeptr _Ptr;
};

template<class _Mylist> class _List_const_iterator : public _Iterator_base0 {
public:
    typedef typename _Mylist::_Nodeptr _Nodeptr;
    __forceinline _List_const_iterator(_Nodeptr _Pnode) : _Ptr(_Pnode) { }
    __declspec(noinline) bool operator!=(const _List_const_iterator &_Right) const
        { return (_Ptr != _Right._Ptr); }
    _Nodeptr _Ptr;
};

template<class _Mylist> class _List_iterator : public _List_const_iterator<_Mylist> {
public:
    typedef typename _Mylist::_Nodeptr _Nodeptr;
    __forceinline _List_iterator(_Nodeptr _Pnode) : _List_const_iterator<_Mylist>(_Pnode) { }
    __forceinline typename _Mylist::value_type &operator*() const { return (this->_Ptr->_Myval); }
    __forceinline _List_iterator &operator++() { this->_Ptr = this->_Ptr->_Next; return (*this); }
};

template<class _Ty, class _Alloc> class list {
public:
    typedef _List_val<_List_simple_types<_Ty> > _Mylist;
    typedef typename _Mylist::_Nodeptr _Nodeptr;
    typedef _List_unchecked_const_iterator<_Mylist> _Unchecked_const_iterator;
    typedef _List_const_iterator<_Mylist> const_iterator;
    typedef _List_iterator<_Mylist> iterator;

    __forceinline ~list() { clear(); }
    __forceinline iterator begin() { return (iterator(_Myhead->_Next)); }
    __forceinline iterator end() { return (iterator(_Myhead)); }
    __forceinline bool empty() const { return (_Mysize == 0); }
    __forceinline _Ty &front() { return (*begin()); }
    __forceinline void pop_front() { erase(begin()); }
    __forceinline void push_back(const _Ty &_Val) { _Insert(_Unchecked_const_iterator(_Myhead), _Val); }
    void clear();
    iterator erase(const_iterator _Where);
    template<class _Valty> _Nodeptr _Buynode(_Nodeptr _Next, _Nodeptr _Prev, _Valty &&_Val);
    __declspec(noinline) void _Incsize(unsigned _Count);
    template<class _Valty> void _Insert(_Unchecked_const_iterator _Where, _Valty &&_Val);

private:
    _Nodeptr _Myhead;
    unsigned _Mysize;
};

// The body, so that the link sees that push_back leaves its argument alone.
template<class _Ty, class _Alloc> template<class _Valty> __declspec(noinline)
typename list<_Ty, _Alloc>::_Nodeptr
list<_Ty, _Alloc>::_Buynode(_Nodeptr _Next, _Nodeptr _Prev, _Valty &&_Val)
{
    _Nodeptr _Pnode = (_Nodeptr)getmem(8, sizeof(_List_node<_Ty>));
    _Pnode->_Next = _Next;
    _Pnode->_Prev = _Prev;
    _Alloc().construct(&_Pnode->_Myval, std::forward<_Valty>(_Val));
    return (_Pnode);
}

template<class _Ty, class _Alloc> template<class _Valty> __declspec(noinline)
void list<_Ty, _Alloc>::_Insert(_Unchecked_const_iterator _Where, _Valty &&_Val)
{
    _Nodeptr _Pnode = _Where._Ptr;
    _Nodeptr _Newnode = _Buynode(_Pnode, _Pnode->_Prev, std::forward<_Valty>(_Val));
    _Incsize(1);
    _Pnode->_Prev = _Newnode;
    _Newnode->_Prev->_Next = _Newnode;
}
} // namespace std

typedef std::list<Tuple *, UTCPoolAllocator<8, Tuple *> > TupleList;

static __forceinline unsigned DefinitionCount()
{
    ThreadState::SsaState *state = &tls_0.ssa;
    __assume(state != 0);
    return state->definitionCount;
}

// @ 0x1018a920 forced 0,5,1,2,6,3,7,12,8,9,10,11,15,16,17,25,18,19,20,21,26,14,4,13,22,23/24; counts entry=1000 bi@1.0=0:0:0 bi@2.0=0:0:0 bi@3.0=0:0:0 fill; speed off; frame align pad; reg s484 edx; reg _state$1 edx
void ECGEscapeAnalysisWalkSSAUses(tagFUNC *, TupleList work, tagBV *types)
{
    if (work.empty())
        return;
    tagBV *seen = FbvCreate(POOL_FUNC, DefinitionCount() + 1);
    for (TupleList::iterator i = work.begin(); i != work.end(); ++i)
        FbvSetBit(seen, (*i)->definition->field_14 >> 2);
    while (!work.empty()) {
        Tuple *t = work.front();
        work.pop_front();
        tagRICHTYPE *type = ECGGetTupleType(t);
        if (type && TypeSystem::IsPointerToClassOrStructure(type)) {
            ECGInvasionAnalysisGetEscapingTypeClosure(type, types, 1);
            continue;
        }
        Tuple *instruction = t->definition->instruction;
        if (!instruction || !(instruction->flags & 1) || !sub_1018abd0(instruction))
            continue;
        for (Tuple *result = instruction->results; result; result = result->next) {
            if (!(1 << result->kind & 0x66))
                continue;
            if (result->kind == 1 && result->reg && result->reg->kind == 1 && (RegAttrib[result->reg->number] & 4))
                continue;
            if (result->definition) {
                unsigned number = result->definition->field_14 >> 2;
                if (number && !FbvTestAndSetBit(seen, number))
                    work.push_back(result);
            }
        }
    }
    BvFreePbv(seen);
}
