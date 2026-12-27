// build: ltcg
// Library template member from p2dpc.obj: std::basic_stringbuf<unsigned short, ...>::basic_stringbuf(int).
// The object is post-LTCG code: _Mode is dead at the call of _Getstate, which is the
// folded `return 0` clone carrying the char specialization's name, and _Init ignores
// _Ptr/_Count (see subq_10239bf0.cpp). The imported streambuf base ctor and the
// stringbuf vftable are referenced at the addresses they have in c2.dll.
#include "pool.h"
#include "imports.h"

// The table of virtual functions of basic_stringbuf<unsigned short, ..., pool 8>, by its address: C++ has no name for it.
extern char g_1001b1dc[];
#pragma comment(linker, "/alternatename:?g_1001b1dc@@3PADA=??_7?$basic_stringbuf@GU?$char_traits@G@std@@V?$UTCPoolAllocator@$07G@@@std@@6B@")

namespace std {
    template <class _Elem> struct char_traits;

    template <class _Elem, class _Traits, class _Alloc>
    class basic_stringbuf {
    public:
        explicit basic_stringbuf(int _Mode);
    private:
        int _Getstate(int _Mode);
        template <class _E2, class _T2, class _A2>
        friend int GetStateOf(basic_stringbuf<_E2, _T2, _A2> *, int);
    protected:
        void _Init(const _Elem *_Ptr, unsigned int _Count, int _State);
        char _Base[0x38];   // basic_streambuf
        _Elem *_Seekhigh;   // 0x38
        int _Mystate;       // 0x3c
        _Alloc _Al;         // 0x40
    };

    template <class _Elem, class _Traits, class _Alloc>
    __forceinline int GetStateOf(basic_stringbuf<_Elem, _Traits, _Alloc> *p, int _Mode)
    {
        return p->_Getstate(_Mode);
    }
}

// The char _Getstate clone at 0x10239990: its mode was a constant, so it returns 0.
template <>
__declspec(noinline)
int std::basic_stringbuf<char, std::char_traits<char>, UTCPoolAllocator<8, char> >::_Getstate(int)
{
    return 0;
}

// The (0, 0, ...) _Init clone at 0x10239bf0 ignores the pointer and the count.
template <>
__declspec(noinline)
void std::basic_stringbuf<unsigned short, std::char_traits<unsigned short>,
    UTCPoolAllocator<8, unsigned short> >::_Init(const unsigned short *, unsigned int, int _State)
{
    _Seekhigh = 0;
    _Mystate = _State;
}

// @ 0x10229bd0 forced frame align pad
template <>
std::basic_stringbuf<unsigned short, std::char_traits<unsigned short>,
    UTCPoolAllocator<8, unsigned short> >::basic_stringbuf(int _Mode)
{
    imported_WideStreambuf(this);
    *(void **)this = g_1001b1dc;
    // In the object the shared _Getstate clone carries the char specialization's name.
    _Init(0, 0, GetStateOf((basic_stringbuf<char, std::char_traits<char>,
        UTCPoolAllocator<8, char> > *)this, _Mode));
}
