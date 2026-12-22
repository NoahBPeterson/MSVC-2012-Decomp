// Gives a mask with one bit per element of a value measured in the given memory type.
enum MemoryType { MT_BITS, MT_ONE, MT_TWO };
unsigned CeilDiv(unsigned, unsigned);
// @ 0x101c4fb0 forced 0,1,2,3,4,6,5,7,8
unsigned __int64 BitPattern(__int64 value, MemoryType type, int n)
{
    if (n == 0 && (type == MT_ONE || type == MT_TWO))
        value >>= 3;
    else if (type)
        value = CeilDiv((unsigned)value, n) + 1;
    else
        value = CeilDiv((unsigned)value, n);
    return ~(~0ull << value);
}
