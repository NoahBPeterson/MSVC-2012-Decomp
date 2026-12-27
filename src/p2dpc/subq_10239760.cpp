// build: ltcg
// _Builder<const char *, char, regex_traits<char> >::_End_group, from <regex>.
// Hand-declared std pieces; operator new goes through the DLL's IAT entry.
#include "imports.h"

namespace std {
enum _Node_flags { _Fl_none = 0 };
enum _Node_type {
    _N_none, _N_nop, _N_bol, _N_eol, _N_wbound, _N_dot, _N_str, _N_class,
    _N_group, _N_end_group, _N_assert, _N_neg_assert, _N_end_assert,
    _N_capture, _N_end_capture
};

class _Node_base {
public:
    _Node_base(_Node_type _Ty, _Node_flags _Fl = _Fl_none)
        : _Kind(_Ty), _Flags(_Fl), _Next(0), _Prev(0) {}
    _Node_type _Kind;
    _Node_flags _Flags;
    _Node_base *_Next;
    _Node_base *_Prev;
    virtual ~_Node_base();
};

class _Node_end_group : public _Node_base {
public:
    static __forceinline void *operator new(unsigned size) { return imported_new(size); }
    __declspec(noinline) _Node_end_group(_Node_type _Ty, _Node_flags _Fl, _Node_base *_Bx)
        : _Node_base(_Ty, _Fl), _Back(_Bx) {}
    _Node_base *_Back;
};

template<class _Elem> class regex_traits;

template<class _FwdIt, class _Elem, class _RxTraits> class _Builder {
private:
    _Node_base *_Link_node(_Node_base *);
public:
    void _End_group(_Node_base *);
};
}

// @ 0x10239760 exact
template<> void std::_Builder<const char *, char, std::regex_traits<char> >::_End_group(std::_Node_base *_Back)
{
    std::_Node_type _Elt = _Back->_Kind == std::_N_group ? std::_N_end_group
        : _Back->_Kind == std::_N_assert ? std::_N_end_assert
        : _Back->_Kind == std::_N_neg_assert ? std::_N_end_assert
        : std::_N_end_capture;
    _Link_node(new std::_Node_end_group(_Elt, std::_Fl_none, _Back));
}
