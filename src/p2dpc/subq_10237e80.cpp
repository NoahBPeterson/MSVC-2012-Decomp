#include "imports.h"

// @ 0x10237e80 exact
// _Builder<const char *, char, regex_traits<char>>::_Add_class from p2dpc.obj:
// allocates an empty bracket-expression node and links it into the nfa.
// The original is an LTCG build: the _Node_class ctor's arguments are dead in
// the clone the link produced, so c2 pushes a spare register (ecx, still
// holding the allocation size) instead of materializing them.
// build: ltcg

// The operator new import slot of the DLL.

namespace std {

class _Node_base {
public:
    virtual ~_Node_base() throw();
    int _Kind;
    int _Flags;
    _Node_base *_Next;
    _Node_base *_Prev;
};

enum _Node_type {
    _N_class
};

enum _Node_flags {
    _Fl_none
};

template<class _Elem> class regex_traits {
public:
    typedef unsigned int char_class_type;
};

template<class _Elem, class _RxTraits>
class _Node_class : public _Node_base {
public:
    __declspec(noinline) _Node_class(_Node_type _Ty = _N_class, _Node_flags _Fl = _Fl_none) throw();
    __forceinline static void *operator new(unsigned int _Size) { return imported_new(_Size); }
    void *_Coll;
    void *_Small;
    void *_Large;
    void *_Ranges;
    typename _RxTraits::char_class_type _Classes;
    void *_Equiv;
};

template<class _FwdIt, class _Elem, class _RxTraits> class _Builder {
public:
    void _Add_class();
private:
    _Node_base *_Link_node(_Node_base *_Nx);
};

}

template<class _Elem, class _RxTraits>
std::_Node_class<_Elem, _RxTraits>::_Node_class(_Node_type _Ty, _Node_flags _Fl) throw()
{
    (void)_Ty;
    (void)_Fl;
}

namespace std {

template<class _FwdIt, class _Elem, class _RxTraits>
void _Builder<_FwdIt, _Elem, _RxTraits>::_Add_class()
{
    _Link_node(new _Node_class<_Elem, _RxTraits>);
}

template void _Builder<const char *, char, regex_traits<char> >::_Add_class();

}
