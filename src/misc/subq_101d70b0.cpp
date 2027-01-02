// @ 0x101d70b0 forced 0,1,2,3,4; frame align pad
// std::vector<TimingInfo, UTCPoolAllocator<8, TimingInfo> >::reserve from
// misc.obj. TimingInfo is a local struct of GenerateCodeGenSummary, so the
// enclosing function (with its exact signature) is spelled out to give the
// struct the same mangled name; it is declared two blocks deep like the
// original (`?3` in the name).
#include <new>
#include <utility>
#include "pool.h"
#include "largeinteger.h"

namespace std {
template <class T> class allocator {};
template <class K, class V, class C, class A> class map;
template <class T> struct less;
template <class T, class A> class vector {
public:
    typedef unsigned int size_type;
    T *_Myfirst;
    T *_Mylast;
    T *_Myend;
    size_type capacity() const { return (size_type)(_Myend - _Myfirst); }
    size_type max_size() const { return ((size_type)-1) / sizeof(T); }
    void reserve(size_type _Count)
    {
        if (capacity() < _Count) {
            if (max_size() < _Count)
                ((const vector<char, allocator<char> > *)this)->_Xlen();
            _Reallocate(_Count);
        }
    }

protected:
    __declspec(noreturn) void _Xlen() const;
    void _Reallocate(size_type);
    template <class U, class B> friend class vector;
};
} // namespace std


struct tagSYMBOL;

void __fastcall GenerateCodeGenSummary(
    const std::map<tagSYMBOL *, std::pair<_LARGE_INTEGER, _LARGE_INTEGER>,
        std::less<tagSYMBOL *>,
        UTCPoolAllocator<48, std::pair<tagSYMBOL *, std::pair<_LARGE_INTEGER, _LARGE_INTEGER> > > > &summary,
    __int64 time)
{
    {
        {
            struct TimingInfo {
                int field_0;
                int field_4;
                __int64 field_8;
            };
            std::vector<TimingInfo, UTCPoolAllocator<8, TimingInfo> > v;
            v.reserve(1);
        }
    }
}
