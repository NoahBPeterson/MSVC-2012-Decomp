// @ 0x1022aae0 exact
// std::_Node_str<char> deleting destructor (??_E, ??_G folded).
// The operator delete slot is the c2.dll IAT entry (imp_??3@YAXPAX@Z at 0x103fc9b0).
#include <stdlib.h>
#include "imports.h"

__forceinline void __cdecl operator delete(void *p) throw() { imported_delete(p); }

namespace std {

template<class E>
struct _Buf {
    int _Sz;
    int _Nchrs;
    E *_Chrs;
    ~_Buf() { free(_Chrs); }
};

class _Node_back {
public:
    virtual ~_Node_back() {}
    int _Kind;
    int _Flags;
    _Node_back *_Next;
    _Node_back *_Prev;
};

template<class E>
class _Node_str : public _Node_back {
public:
    _Buf<E> _Data;
};

} // namespace std

void destroy(std::_Node_str<char> *p)
{
    delete p;
    delete new std::_Node_str<char>;
}
