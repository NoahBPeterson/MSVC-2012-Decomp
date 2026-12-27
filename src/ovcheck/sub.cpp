// ovcheck.obj: check whether a 64-bit subtraction overflowed.

class TupleType {
public:
    unsigned bits;
};

extern const unsigned __int64 g_100018e0[];         // the sign bit of each size
extern const unsigned __int64 g_10001928[];         // all bits of each size

// @ 0x101e0540 exact
int __fastcall OvSubtractOverflowed(__int64 a, __int64 b, TupleType type)
{
    unsigned size = type.bits & 0xfff;
    if ((type.bits & 0x1f000) == 0x2000) {
        unsigned __int64 mask = g_10001928[size - 1];
        return ((a - b) & mask) > (a & mask);
    }
    unsigned __int64 sign = g_100018e0[size - 1];
    return (a & sign) != (b & sign) && (a & sign) != ((a - b) & sign);
}
