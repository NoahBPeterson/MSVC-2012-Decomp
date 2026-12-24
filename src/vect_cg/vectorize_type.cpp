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

// @ 0x10175000 forced 0,1,2,3,10,11,12,14,6,7,8,4,5,9,13; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; counts entry=0 fill; speed off
TupleType VECT_CgVectorizeType(TupleType type, int width, TupleType *scalar)
{
    int bytes = width / 8;
    TupleType vector, element;
    unsigned bits = type.bits;
    switch (bits) {
    case 0x1004: case 0x1008: case 0x2004: case 0x2008:
        type.Init(VectorInteger, bytes);
        vector = type;
        type.Init(VectorInteger, bits & 0xfff);
        element = type;
        break;
    case 0x1001: case 0x1002: case 0x2001: case 0x2002:
        type.Init(VectorInteger, bytes);
        vector = type;
        element = g_103f38cc;
        break;
    case 0x5004:
        type.Init(VectorFloat, bytes);
        vector = type;
        type.Init(VectorFloat, 4);
        element = type;
        break;
    case 0x5008:
        type.Init(VectorDouble, bytes);
        vector = type;
        type.Init(VectorDouble, 8);
        element = type;
        break;
    default:
        __assume(0);
    }
    if (scalar)
        *scalar = element;
    return vector;
}
