// build: /Zc:wchar_t-
// factor.obj: the constant factors of the factoring pass. (The assert's file name is a wide string: assert takes
// const unsigned short *, hence /Zc:wchar_t-.)

enum {
    OPMUL = 0x52e,
    OPSHL = 0x530,
    OPAND = 0x531,
    OPOR = 0x532,
    OPSHR = 0x537,
};
enum { KIND_INT_CONST = 7 };

// TupleType's base type, bits 12..16 of a TupleType.
enum TyBaseType { TySigned = 1, TyUnsigned = 2 };
enum TyFEAlign { TyAlignDefault = 0 };
enum { TY_BASE_MASK = 0x1f000, TY_BASE_SIGNED = TySigned << 12, TY_BASE_UNSIGNED = TyUnsigned << 12 };

class TupleType {
    void Init(TyBaseType, unsigned short, TyFEAlign);
public:
    unsigned bits;                                  // bits 0..11 the size, 12..16 the base type
    // A copy constructor of its own: TupleType arguments are copy-constructed in their stack slot.
    TupleType(const TupleType &other) : bits(other.bits) {}
    // Init never reads its alignment argument, and the original's calls leave it out (the marker's conv line).
    TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
    unsigned short size() const { return (unsigned short)bits & 0xfff; }
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                                    // 0x04
    unsigned long opcode;                           // 0x08
    unsigned char kind;                             // 0x0c: KIND_INT_CONST for an integer constant
    char field_d[3];
    TupleType type;                                 // 0x10
    char field_14[0x28 - 0x14];
    __int64 value;                                  // 0x28: an integer constant's value
    Tuple *src;                                     // 0x30: the operands, linked through next
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static __int64 FixIval(__int64 value, TupleType type);
    // tuple.h's accessor. Its byte copy is why FactRemConst tests factor's kind in a register.
    unsigned char get_kind() { return kind; }
};

Tuple *FactGetFactor(Tuple *expr);
Tuple *OptIdentityCst(unsigned long opcode, TupleType type);
__declspec(noreturn) void assert(const unsigned short *, int);

// What is left of operand's constant factor when the common factor `factor` is taken out of it, as a new
// constant; the identity constant of the operation when nothing is left.
// @ 0x1004d360 forced 0,1,2,3,4,30,31,7,26,28,29,8,9,10,11,12,19,20,5,6,27,21,22,23,24,13,14,15,16,18/17,25; frame align pad; reg _f$1#1 edx; prio _f$1 last; reg s321 bl
Tuple *FactRemConst(Tuple *factor, Tuple *operand, unsigned long opcode)
{
    Tuple *f = FactGetFactor(operand);
    if (f->get_kind() == KIND_INT_CONST && factor->get_kind() == KIND_INT_CONST
        && (f->value != factor->value
            || operand->kind == KIND_INT_CONST && (opcode == OPSHR || opcode == OPSHL))) {
        TupleType type = f->type;
        __int64 rem;
        switch (opcode) {
        case OPMUL:
            if ((type.bits & TY_BASE_MASK) == TY_BASE_UNSIGNED)
                rem = (unsigned __int64)f->value / (unsigned __int64)factor->value;
            else
                rem = f->value / factor->value;
            break;
        case OPSHL: {
            __int64 count = factor->value;
            if (operand->get_kind() == KIND_INT_CONST)
                rem = f->value >> count;
            else {
                __int64 d = f->value - count;
                rem = d >= 0 ? d : count - f->value;
            }
            break;
        }
        case OPAND:
            rem = f->value;
            break;
        case OPOR:
            rem = factor->value ^ f->value;
            break;
        default:
            if (operand->get_kind() == KIND_INT_CONST)
                rem = f->value << factor->value;
            else {
                __int64 d = f->value - factor->value;
                rem = d >= 0 ? d : factor->value - f->value;
            }
            break;
        }
        return Tuple::MakeIntConst(type, rem);
    }
    return OptIdentityCst(opcode, f->type);
}

// Whether b's constant factor can be taken out of a's. `expr` is the expression the two stand in.
// @ 0x10199960 forced 0,1,2,31,43,44,45,46,47,59,63,61,62,42,65,32,33,39,40,41~,57,64,3,4,5,6,7,20,21,22,23,25,29,17,18,19,26,27,28,16~,48,49,50,58,8,9,10,11,12,14,15,60,30,51,52,53,54,55,56~,34,35,13,24/36,37,38; reg b ebx; reg t ecx; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3
int FactIsConstFactor(Tuple *expr, Tuple *a, Tuple *b, unsigned long opcode)
{
    if (opcode == OPSHR || opcode == OPSHL) {
        if (b->get_kind() == KIND_INT_CONST) {
            Tuple *t = b;                           // factor.c is C: the swap's temporary heads its block
            if (a->get_kind() == KIND_INT_CONST)
                return 0;
            b = a;
            a = t;
        }
        if (a->get_kind() == KIND_INT_CONST) {
            // a is the constant, b the shift: does the constant survive shifting by b's count and back?
            __int64 count = b->src->next->value;
            __int64 cv = a->value;
            if (opcode == OPSHL)
                return expr->opcode == OPAND ? 1 : (count < 32 ? (cv >> count) << count : 0) == cv;
            __int64 shifted = Tuple::FixIval(count < 32 ? cv << count : 0, b->type);
            if ((b->type.bits & TY_BASE_MASK) == TY_BASE_SIGNED)
                return shifted >> count == cv;
            return expr->opcode == OPAND ? 1 : (__int64)((unsigned __int64)shifted >> count) == cv;
        }
    }
    __int64 x = FactGetFactor(a)->value;
    __int64 y = FactGetFactor(b)->value;
    switch (opcode) {
    case OPMUL:
        if (b->get_kind() == KIND_INT_CONST || y == 0 || y == 1)
            return 0;
        // An unsigned x that reads as negative when signed: refuse when the quotient is positive and above y.
        if ((b->type.bits & TY_BASE_MASK) == TY_BASE_UNSIGNED
            && Tuple::FixIval(x, TupleType(TySigned, b->type.size(), TyAlignDefault)) < 0
            && Tuple::FixIval((unsigned __int64)x / (unsigned __int64)y,
                              TupleType(TySigned, b->type.size(), TyAlignDefault)) > 0
            && (unsigned __int64)x / (unsigned __int64)y > (unsigned __int64)y)
            return 0;
        if ((b->type.bits & TY_BASE_MASK) == TY_BASE_UNSIGNED)
            return (unsigned __int64)x % (unsigned __int64)y == 0;
        return x % y == 0;
    case OPSHL:
    case OPSHR:
        return 1;
    case OPAND:
        return (y & x) == y;
    case OPOR:
        return (y | x) == x;
    default:
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\factor.c", 611);
    }
}
