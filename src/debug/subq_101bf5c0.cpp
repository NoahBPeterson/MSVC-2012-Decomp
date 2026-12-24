// @ 0x101bf5c0 forced conv ??$_Fn@V?$UTCPoolAllocator@$0DA@U?$_Tree_node@U?$pair@QAU_iobuf@@V?$basic_stringstream@GU?$char_traits@G@std@@V?$UTCPoolAllocator@$0DA@G@@@std@@@std@@PAX@std@@@@U?$pair@QAU_iobuf@@V?$basic_stringstream@GU?$char_traits@G@std@@V?$UTCPoolAllocator@$0DA@G@@@std@@@std@@U?$pair@PAU_iobuf@@V?$basic_stringstream@GU?$char_traits@G@std@@V?$UTCPoolAllocator@$0DA@G@@@std@@@3@@_Alloc_construct@std@@SIXU_Wrap_int@1@AAV?$UTCPoolAllocator@$0DA@U?$_Tree_node@U?$pair@QAU_iobuf@@V?$basic_stringstream@GU?$char_traits@G@std@@V?$UTCPoolAllocator@$0DA@G@@@std@@@std@@PAX@std@@@@PAU?$pair@QAU_iobuf@@V?$basic_stringstream@GU?$char_traits@G@std@@V?$UTCPoolAllocator@$0DA@G@@@std@@@1@$$QAU?$pair@PAU_iobuf@@V?$basic_stringstream@GU?$char_traits@G@std@@V?$UTCPoolAllocator@$0DA@G@@@std@@@1@@Z dead=0
// _Tree_buy::_Buynode(pair<_iobuf *, WStream>&&) from debug.obj: allocate a map
// node and construct the mapped stream in it.
// Hand-declared std pieces: the original calls the _Wrap_int overload of
// _Alloc_construct::_Fn out of line, while the toolchain headers pick the
// int-tagged overload and inline it.
// build: ltcg /Zc:wchar_t-
#include "pool.h"

struct _iobuf;

namespace std {

// Declared here only: this function never constructs the stream, the
// out-of-line _Alloc_construct::_Fn does.
template<class _Elem, class _Traits, class _Alloc>
class basic_stringstream {
};

typedef basic_stringstream<unsigned short, char_traits<unsigned short>,
    UTCPoolAllocator<48, unsigned short> > WStream;

template<class _Value_type, class _Voidptr>
struct _Tree_node {
public:
    _Tree_node *_Left;
    _Tree_node *_Parent;
    _Tree_node *_Right;
    char _Color;
    bool _Isnil;
    char _Pad[2];
    _Value_type _Myval;
};

struct _Alloc_construct {
    template<class _Ty, class _Objty, class _C0>
    static void _Fn(_Wrap_int, _Ty &, _Objty *, _C0 &&);
};

// The construct itself is opaque: the original's _Fn stays a call.
extern "C" void opaque_construct(void *, const void *);

template<class _Ty, class _Objty, class _C0>
__declspec(noinline)
void _Alloc_construct::_Fn(_Wrap_int, _Ty &, _Objty *_Ptr, _C0 &&_Val)
{
    if (_Ptr != 0)
        opaque_construct(_Ptr, &_Val);
}

template<class _Value_type, class _Alloc>
class _Tree_buy {
public:
    typedef _Tree_node<_Value_type, void *> *_Nodeptr;
    typedef typename _Alloc::template rebind<_Tree_node<_Value_type, void *> >::other _Alty;

    enum { _Red = 0 };

    _Nodeptr _Buynode0();
    _Alty _Getal() const { return _Alty(); }
    char &_Color(_Nodeptr _Pnode) { return _Pnode->_Color; }
    bool &_Isnil(_Nodeptr _Pnode) { return _Pnode->_Isnil; }
    _Value_type &_Myval(_Nodeptr _Pnode) { return _Pnode->_Myval; }

    template<class _Valty> _Nodeptr _Buynode(_Valty &&_Val);
};

template<class _Value_type, class _Alloc>
template<class _Valty>
typename _Tree_buy<_Value_type, _Alloc>::_Nodeptr
_Tree_buy<_Value_type, _Alloc>::_Buynode(_Valty &&_Val)
{
    _Nodeptr _Pnode = this->_Buynode0();
    _Value_type *_Ptr = &this->_Myval(_Pnode);
    this->_Color(_Pnode) = this->_Red;
    this->_Isnil(_Pnode) = false;
    _Alloc_construct::_Fn(_Wrap_int(0), this->_Getal(),
        _Ptr, std::forward<_Valty>(_Val));
    return (_Pnode);
}

template std::_Tree_node<std::pair<_iobuf *const, WStream>, void *> *
_Tree_buy<std::pair<_iobuf *const, WStream>, UTCPoolAllocator<48, std::pair<_iobuf *, WStream> > >::_Buynode<std::pair<_iobuf *, WStream> >(std::pair<_iobuf *, WStream> &&);

}
