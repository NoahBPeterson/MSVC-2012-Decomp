// _Builder<const char *, char, regex_traits<char> >::_Begin_capture_group, from <regex>.
// Hand-declared std pieces; operator new goes through the DLL's IAT entry,
// as the original does.
#include "imports.h"

namespace std {
enum _Node_flags { _Fl_none = 0 };
enum _Node_type { _N_capture = 0 };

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

class _Node_capture : public _Node_base {
public:
    __declspec(noinline) _Node_capture(unsigned int _Idx)
        : _Node_base(_N_capture), _Myid(_Idx) {}
    unsigned int _Myid;
};

template<class _Elem> class regex_traits;

template<class _FwdIt, class _Elem, class _RxTraits> class _Builder {
public:
    _Node_base *_Begin_capture_group(unsigned int _Idx);
private:
    _Node_base *_Link_node(_Node_base *);
};
}

// @ 0x10238660 exact
template<> std::_Node_base *std::_Builder<const char *, char, std::regex_traits<char> >::_Begin_capture_group(unsigned int _Idx)
{
    return _Link_node(new _Node_capture(_Idx));
}
