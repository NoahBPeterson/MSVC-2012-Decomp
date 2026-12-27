// _Builder<const char *, char, regex_traits<char> >::_New_node, from <regex>.
// Hand-declared std pieces; operator new goes through the DLL's IAT entry,
// as the original does.
#include "imports.h"

namespace std {
enum _Node_flags { _Fl_none = 0 };
enum _Node_type { _N_base = 0 };

class _Node_base {
public:
    static __forceinline void *operator new(unsigned size) { return imported_new(size); }
    _Node_base(_Node_type _Ty, _Node_flags _Fl = _Fl_none)
        : _Kind(_Ty), _Flags(_Fl), _Next(0), _Prev(0) {}
    _Node_type _Kind;
    _Node_flags _Flags;
    _Node_base *_Next;
    _Node_base *_Prev;
    virtual ~_Node_base();
};

template<class _Elem> class regex_traits;

template<class _FwdIt, class _Elem, class _RxTraits> class _Builder {
private:
    _Node_base *_Link_node(_Node_base *);
    _Node_base *_New_node(_Node_type _Kind);
};
}

// @ 0x1023a420 exact
template<> std::_Node_base *std::_Builder<const char *, char, std::regex_traits<char> >::_New_node(std::_Node_type _Kind)
{
    return _Link_node(new _Node_base(_Kind));
}
