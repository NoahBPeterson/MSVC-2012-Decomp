// build: ltcg
// _Builder<const char *, char, regex_traits<char> >::_Add_str_node, from <regex>.
// Hand-declared std pieces; _Node_str's operator new goes through the DLL's
// operator new IAT entry, as the original does.
#include "imports.h"

namespace std {
enum _Node_flags { _Fl_none = 0 };
enum _Node_type { _N_str = 0 };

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

template<class _Elem> struct _Buf {
    unsigned _Sz;
    unsigned _Nchrs;
    _Elem *_Chrs;
};

template<class _Elem> class _Node_str : public _Node_base {
public:
    static __forceinline void *operator new(unsigned size) { return imported_new(size); }
    __declspec(noinline) _Node_str(_Node_flags _Fl = _Fl_none) : _Node_base(_N_str, _Fl) {}
    _Buf<_Elem> _Data;
};

template<class _Elem> class regex_traits;

template<class _FwdIt, class _Elem, class _RxTraits> class _Builder {
private:
    _Node_base *_Link_node(_Node_base *);
    void _Add_str_node();
};
}

// @ 0x10238220 exact
template<> void std::_Builder<const char *, char, std::regex_traits<char> >::_Add_str_node()
{
    _Link_node(new std::_Node_str<char>);
}
