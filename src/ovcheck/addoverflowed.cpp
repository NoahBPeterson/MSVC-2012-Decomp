class TupleType {
public:
    unsigned value;
    unsigned Size() const { return value & 0xfff; }
    unsigned Kind() const { return value & 0x1f000; }
};
extern const unsigned __int64 g_100018e0[8];
extern const unsigned __int64 g_10001928[];

// Says whether the sum of two constants overflows their type.
// @ 0x101a8ea0 forced 0,6,7,8,9,11,12,13,1,2,3,5,4,10
int OvAddOverflowed(__int64 a, __int64 b, TupleType type)
{
    unsigned size = type.Size();
    if (type.Kind() == 0x2000) {
        unsigned __int64 mask = g_10001928[size - 1];
        return ((a + b) & mask) < (a & mask) ? 1 : 0;
    }
    __int64 sign = g_100018e0[size - 1];
    if ((a & sign) == (b & sign) && (a & sign) != ((a + b) & sign))
        return 1;
    return 0;
}
