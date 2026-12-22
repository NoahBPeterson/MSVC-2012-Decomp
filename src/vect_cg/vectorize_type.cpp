enum TyBaseType { VectorFloat = 12, VectorDouble, VectorInteger };
enum TyFEAlign { DefaultAlign = 0 };
class TupleType {
    void Init(TyBaseType, unsigned short, TyFEAlign);
public:
    __forceinline void Init(TyBaseType base, unsigned short size) { Init(base, size, DefaultAlign); }
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
extern TupleType g_103f38cc;

// @ 0x10175000 open 72% layout: counts entry=1 fill and speed off recover idiv, but the integer type tests and shared tail of the Init calls differ.
TupleType VECT_CgVectorizeType(TupleType type, int width, TupleType *scalar)
{
    int bytes = width / 8;
    __assume((unsigned)bytes <= 0xffff);
    TupleType vector, element;
    if (type.bits == 0x1004 || type.bits == 0x1008 ||
        type.bits == 0x2004 || type.bits == 0x2008) {
        unsigned size = type.bits & 0xfff;
        type.Init(VectorInteger, bytes);
        vector = type;
        type.Init(VectorInteger, size);
        element = type;
    } else if (type.bits < 0x2004) {
        type.Init(VectorInteger, bytes);
        vector = type;
        element = g_103f38cc;
    } else if (type.bits == 0x5004) {
        type.Init(VectorFloat, bytes);
        vector = type;
        type.Init(VectorFloat, 4);
        element = type;
    } else {
        type.Init(VectorDouble, bytes);
        vector = type;
        type.Init(VectorDouble, 8);
        element = type;
    }
    if (scalar)
        *scalar = element;
    return vector;
}
