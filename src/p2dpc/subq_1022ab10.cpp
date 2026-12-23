// build: ltcg
// std::_Sequence<char>::`scalar deleting destructor` (p2dpc.obj).
// Hand-declared scaffolding: the original frees _Data._Chrs (+0xc) and then calls
// the global operator delete through its import.
#include <stdlib.h>

#pragma warning(disable: 4483)
extern "C" __declspec(dllimport) void __cdecl __identifier("??3@YAXPAX@Z")(void *);

namespace std {
template<class _Elem>
struct _Buf {
    ~_Buf() { free(_Chrs); }
    int _Sz;
    int _Nchrs;
    _Elem *_Chrs;
};

template<class _Elem>
struct _Sequence {
    static void operator delete(void *p) { __identifier("??3@YAXPAX@Z")(p); }
    unsigned int _Sz;
    _Buf<_Elem> _Data;
    _Sequence *_Next;
};
}

// @ 0x1022ab10 exact
void subq_1022ab10_probe(std::_Sequence<char> *p) { delete p; }
