// tupleType.obj: ordering of two types by precision.

class TupleType {
public:
    unsigned bits;                                      // 0x00: 12-bit size, 5-bit base type
    TupleType(const TupleType &other) : bits(other.bits) {}
    static bool __fastcall EquivType(const TupleType &a, const TupleType &b);
    int IsLessPreciseThan(TupleType other) const;
    // The size is read as a 16-bit value, as the original does.
    unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

static int IsMask(const TupleType &t)
{
    unsigned char m = (unsigned char)(1 << t.BaseType());
    return (m & 0x1e) != 0;
}

// @ 0x1019ded0 layout
int TupleType::IsLessPreciseThan(TupleType other) const
{
    if (!EquivType(*this, other)) {
        if (Size() < other.Size())
            return 1;
        if (Size() == other.Size() && IsMask(*this) != IsMask(other))
            return 1;
        if (((1u << BaseType()) & 0x1e) && (other.bits & 0x1f000) == 0x5000)
            return 1;
    }
    return 0;
}
