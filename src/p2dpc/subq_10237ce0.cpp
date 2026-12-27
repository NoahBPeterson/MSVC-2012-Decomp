#include "imports.h"

// @ 0x10237ce0 exact
// _Builder<const char *, char, regex_traits<char>>::_Add_backreference from p2dpc.obj:
// allocates a back-reference node and links it into the nfa.
// Hand-declared std pieces: the toolchain's <new> declares operator new without
// dllimport, while the original allocates through the operator new import slot.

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

class _Node_back : public _Node_base {
public:
    _Node_back(unsigned int _Ix) throw();   // the real ctor only stores _Idx: it cannot throw
    unsigned int _Idx;
    __forceinline static void *operator new(unsigned int _Size) { return imported_new(_Size); }
};

template<class _Elem> class regex_traits {
};

template<class _FwdIt, class _Elem, class _RxTraits> class _Builder {
public:
    void _Add_backreference(unsigned int _Idx);
private:
    _Node_base *_Link_node(_Node_base *_Nx);
};

template<class _FwdIt, class _Elem, class _RxTraits>
void _Builder<_FwdIt, _Elem, _RxTraits>::_Add_backreference(unsigned int _Idx)
{
    _Link_node(new _Node_back(_Idx));
}

template void _Builder<const char *, char, regex_traits<char> >::_Add_backreference(unsigned int);

}
