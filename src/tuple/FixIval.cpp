class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned Size() const { return bits & 0xfff; }
    unsigned Kind() const { return (bits >> 12) & 0x1f; }
};
class Tuple {
public:
    static __int64 __fastcall FixIval(__int64 value, TupleType type);
};

// Wrap a value to the width of its type: zero-extend for kinds 2 and 4, sign-extend otherwise.
// @ 0x100ae740 open 78% regalloc: original keeps the result in ecx:esi and copies it to edx:eax with one shared epilogue; ours returns in edx:eax directly
static __inline __int64 ZeroExt(__int64 value, int shift)
{
    return value & ((unsigned __int64)-1 >> shift);
}

static __inline __int64 SignExt(__int64 value, int shift)
{
    return (value << shift) >> shift;
}

__int64 __fastcall Tuple::FixIval(__int64 value, TupleType type)
{
    int shift = (8 - type.Size()) * 8;
    __int64 result;
    if (type.Kind() == 2 || type.Kind() == 4)
        result = ZeroExt(value, shift);
    else
        result = SignExt(value, shift);
    return result;
}
