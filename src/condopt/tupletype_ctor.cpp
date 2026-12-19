// condopt.obj: the TupleType constructor.
// A TupleType packs a 12-bit size and a 5-bit base type into one word.

enum TyBaseType { TY_UNKNOWN = 0 };

class TupleType {
public:
    unsigned bits;
    TupleType(TyBaseType base, unsigned short size);
};

// @ 0x10191aa0 exact
TupleType::TupleType(TyBaseType base, unsigned short size)
{
    bits = (size & 0xfff) | ((base & 0x1f) << 12);
}
