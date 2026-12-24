// @ 0x10163160 forced 0,6,7,8,12,13,14,15,16,5,17,18,22,24,25,26,27,28,36,23,1,9,10,4,2,11,3/29,30,31,32,19,20,21,33,34,35~; counts entry=1000000 fill L15#1=100/1 L41#1=100/1 L28#1=100/1; speed off; reg _x$1 edi; reg _y$1 esi; spill k0x1f000; spill k0x5000; reg t327 edx; prio t327 first; reg _base$1 ecx; reg _base$1#2 eax

enum TyBaseType { TY_BASE_1 = 1 };
enum TyFEAlign { TY_ALIGN_DEFAULT = 0 };
enum FPMOperation { FPM_OP_1C = 0x1c, FPM_OP_24 = 0x24 };

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned short size() const { return (unsigned short)(bits & 0xfff); }
    static bool EquivType(const TupleType &a, const TupleType &b);
    friend TupleType type_aryth(TupleType, TupleType);
private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
};

unsigned char FPMOperationIsAllowed(FPMOperation op);

static __forceinline bool IsFloat(const TupleType &type) { return (type.bits & 0x1f000) == 0x5000; }

extern TupleType g_103ea4d8;

// The thread's block: the reader state sits at offset 8 and holds the module at +0x848.
struct tagMOD { char field_0[0x388]; unsigned char flags_388; };
struct ReaderState { char field_8[0x848]; tagMOD *module; };
struct ThreadBlock { int field_0[2]; ReaderState state; };
extern __declspec(thread) ThreadBlock tls_0;

static __forceinline ReaderState *CurrentState()
{
    ReaderState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

// The type of an arithmetic operation on operands of types a and b.
TupleType type_aryth(TupleType a, TupleType b)
{
    if (a.BaseType() == 3 || a.BaseType() == 4) {
        if (b.BaseType() == 3 || b.BaseType() == 4) {
            unsigned size = b.bits & 0xfff;
            b.Init(TY_BASE_1, (unsigned short)(a.bits & 0xfff) > (unsigned short)size
                                  ? (unsigned short)(a.bits & 0xfff) : (unsigned short)size, (TyFEAlign)size);
            return b;
        }
        return a;
    }
    if (b.BaseType() == 3 || b.BaseType() == 4)
        return b;
    // Copies taken before EquivType gets the addresses: the original does not read a and b again after it.
    TupleType x, y;
    if (!FPMOperationIsAllowed(FPM_OP_1C) && !FPMOperationIsAllowed(FPM_OP_24)) {
        x.bits = a.bits;
        y.bits = b.bits;
        if (IsFloat(x) && IsFloat(y))
            return g_103ea4d8;
    } else {
        y.bits = b.bits;
        x.bits = a.bits;
    }
    if (TupleType::EquivType(a, b))
        return x;
    unsigned base = x.BaseType();
    if (base == 5) {
        if (!IsFloat(y))
            return x;
        return (x.bits & 0xfff) >= (y.bits & 0xfff) ? a : b;
    }
    if (IsFloat(y))
        return y;
    unsigned short sizeB = y.size(), sizeA = x.size();
    if (sizeA > sizeB)
        return x;
    if (sizeA < sizeB)
        return y;
    if (base == 2)
        return x;
    if ((CurrentState()->module->flags_388 & 4) && sizeA == sizeB && base != 6 && base != 7)
        return x;
    return y;
}
