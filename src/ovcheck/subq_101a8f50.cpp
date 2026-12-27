// @ 0x101a8f50 forced 0,1,2,3,5,6,8,9,4,7; reg _overflow$1 edi; reg _size$1 esi; prio _overflow$1 first; prio _size$1 last; unspill _b$2; reg _b$2 ebx
// Did a constant-folded 64-bit multiply overflow its type? From ovcheck.obj (see the 2005
// reference ovcheck.c and the matched sibling addoverflowed.cpp for TupleType and the mask).

class TupleType {
public:
    unsigned value;
    unsigned Size() const { return value & 0xfff; }
    unsigned Kind() const { return value & 0x1f000; }
};

extern const unsigned __int64 g_10001928[];

int OvMultiplyOverflowed(__int64 a, __int64 b, TupleType type)
{
    int overflow = 0;
    unsigned size = type.Size();
    if (a && b) {
        __int64 q;
        if (type.Kind() != 0x2000) {
            int shift = (8 - size) * 8;
            q = (a * b) << shift >> shift;
            q /= a;
        } else
            q = (unsigned __int64)((a * b) & g_10001928[size - 1]) / (unsigned __int64)a;
        if (q != b)
            overflow = 1;
    }
    return overflow;
}
