// build: ltcg
// @ 0x100f8430 exact
// std::_Tree_buy::_Buynode (lvalue pair) from wpautl.obj.
// The std pieces are declared here by hand so that _Alloc_construct::_Fn stays
// an out-of-line call, as in the original.
#include "pool.h"
#include "warningtable.h"

struct tagMOD;

namespace std {

template<class _Val, class _Void>
struct _Tree_node
{
    _Tree_node *_Left;
    _Tree_node *_Parent;
    _Tree_node *_Right;
    char _Color;
    char _Isnil;
    _Val _Myval;
};

struct _Alloc_construct
{
    template<class _Ty, class _Objty, class _Uty>
    static __declspec(noinline) void _Fn(_Wrap_int, _Ty &, _Objty *, _Uty &&);
};

template<class _Ty, class _Objty, class _Uty>
__declspec(noinline) void _Alloc_construct::_Fn(_Wrap_int, _Ty &, _Objty *_Ptr, _Uty &&_Val)
{
    ::new ((void *)_Ptr) _Objty(static_cast<_Uty &&>(_Val));
}

template<class _Val, class _Alloc>
class _Tree_buy
{
public:
    typedef _Tree_node<_Val, void *> *_Nodeptr;
    typedef typename _Alloc::template rebind<_Tree_node<_Val, void *> >::other _Node_alloc;

    _Nodeptr _Buynode0();

    template<class _Valty>
    _Nodeptr _Buynode(_Valty &&_Val);

    _Node_alloc &_Getal() { return *(_Node_alloc *)this; }
    char &_Color(_Nodeptr _Pnode) { return _Pnode->_Color; }
    char &_Isnil(_Nodeptr _Pnode) { return _Pnode->_Isnil; }
    _Val &_Myval(_Nodeptr _Pnode) { return _Pnode->_Myval; }
    enum { _Red = 0 };
};

} // namespace std

typedef std::pair<tagMOD *, WARNING_TABLE> ModWarning;
typedef std::pair<tagMOD *const, WARNING_TABLE> ModNodeVal;

template<class _Val, class _Alloc>
__declspec(noinline)
typename std::_Tree_buy<_Val, _Alloc>::_Nodeptr
std::_Tree_buy<_Val, _Alloc>::_Buynode0()
{
    _Nodeptr _Pnode = (_Nodeptr)getmem(48, sizeof(*_Pnode));
    _Pnode->_Left = _Pnode;
    _Pnode->_Parent = _Pnode;
    _Pnode->_Right = _Pnode;
    return (_Pnode);
}

template<class _Val, class _Alloc>
template<class _Valty>
typename std::_Tree_buy<_Val, _Alloc>::_Nodeptr
std::_Tree_buy<_Val, _Alloc>::_Buynode(_Valty &&_Val)
{
    _Nodeptr _Pnode = this->_Buynode0();
    this->_Color(_Pnode) = this->_Red;
    this->_Isnil(_Pnode) = false;
    std::_Alloc_construct::_Fn(0, this->_Getal(), &this->_Myval(_Pnode), static_cast<_Valty &&>(_Val));
    return (_Pnode);
}

template std::_Tree_node<ModNodeVal, void *> *
std::_Tree_buy<ModNodeVal,
    UTCPoolAllocator<48, ModWarning> >::_Buynode<ModNodeVal &>(ModNodeVal &);
