// build: ltcg
// Push a short convert into its user (optimize.obj).
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    unsigned Bytes() const { return bits & 0xfff; }
};
struct tagSYM;
class Tuple {
public:
    void *vtable;
    Tuple *next;                // +0x04
    unsigned long opcode;       // +0x08
    unsigned char kind;         // +0x0c
    unsigned char flags;        // +0x0d
    unsigned char field_e;
    unsigned char condition;
    TupleType type;             // +0x10
    int field_14;
    int field_18;
    unsigned operandFlags;      // +0x1c
    unsigned short line;
    unsigned short field_22;
    union {
        tagSYM *sym;            // +0x24
        unsigned char field_24;
    };
    union {
        struct {
            int field_28;
            int field_2c;
        };
        tagSYM *reg;            // +0x28
        __int64 ival;           // +0x28 of an integer constant
    };
    Tuple *src;                 // +0x30
    Tuple *dst;                 // +0x34

    static void DetachInstrMemRefRegs(Tuple *t);
};
struct tagSYM {
    char field_0[8];
    unsigned char kind;         // +0x08
    char field_9[0xf];
    Tuple *def;                 // +0x18
};

enum {
    OPNOT = 0x515,
    OPNEG = 0x516,
    OPADD = 0x52c,
    OPSUB = 0x52d,
    OPMUL = 0x52e,
    OPSHL = 0x530,
    OPAND = 0x531,
    OPOR = 0x532,
    OPXOR = 0x533,
};

Tuple *OptLiftSrc(Tuple *t, Tuple *parent);
Tuple *OptConstFold(Tuple *t, Tuple *parent);
Tuple *OptInsertConvert(Tuple *src, Tuple *parent, TupleType type);
void OptChangeDstType(Tuple *dst, TupleType type);
void OptChangeSrcType(Tuple *src, TupleType type);
extern TupleType g_103e81f4, g_103e81f8;
// The thread's state from offset 0x80 on, where the link of this file puts the variable: one struct, so that its members
// have the original's offsets.
struct ThreadState {
    char field_80[0xdcd8 - 0x80];
    int field_dcd8;                                 // 0xdcd8
    char field_dcdc[0xf6ec - 0xdcdc];
    int changed;                                    // 0xf6ec, set by a pass that changed something
    char field_f6f0[0x123f4 - 0xf6f0];
    int field_123f4;                                // 0x123f4
};
extern __declspec(thread) ThreadState tls_80;

// Its body tells the compiler that the call leaves edx alone, on which the original relies.
__declspec(noinline) int __fastcall MdmPutShorteningConverts()
{
    if (tls_80.field_123f4)
        return 1;
    return tls_80.field_dcd8;
}

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

// Reached through its address: the 4 then counts as a constant the function shares, as in the original (`push 4`,
// `pop eax`, `mov ecx, [ecx+eax]`).
static __forceinline Tuple *NextOf(Tuple *t)
{
    Tuple **link = &t->next;
    __assume(link != 0);
    return *link;
}

static __forceinline unsigned char KindOf(Tuple *t)
{
    // Read into a register before the compare, as the original does.
    unsigned char kind = *(volatile unsigned char *)&t->kind;
    __assume(kind <= 16);
    return kind;
}

// A new instruction gets its own memory operands and a mark; a leaf (kinds 1 to 11) stays as it is.
static __forceinline void FinishConvert(Tuple *t)
{
    if (!((1 << t->kind) & 0xffe)) {
        Tuple::DetachInstrMemRefRegs(t);
        t->field_24 = 2;
    }
}

// @ 0x1004c6a0 forced 0,74,1,2,3,4,5,6,7,8,15,16,17,18,22,43,44,51,19,45,46,47,48,49,50,73,59,61,66,67,72,9,10,11,12,13,14,52,54,58,23,25,26,27,28,34,35,36,42,68,69,70,71~/24,29,30,31,32,33,37,38,39,40,41,20,21,53,55,56,57,60,62,63,64,65; ftail L61#1 off; prio _fromBase$1 first; reg _toBits$1 esi; reg _t$1 ebx; recalc s1000 off; reg s1004 eax; reg s1005 eax; prio s1013 last; reg s1012 edi; reg t787 ebx; cjoin $T3029 _toBase$1; cjoin $T3026 _parent$1; corder _t$1 < tv829 < _toBits$1 < _toBase$1
Tuple *__fastcall OptPushShortConvert(Tuple *t, Tuple *parent)
{
    TupleType toType = t->type;
    TupleType fromType = t->src->type;
    unsigned toBits = toType.Bytes();
    unsigned short toSize = (unsigned short)toBits;
    unsigned fromBits = fromType.Bytes();
    unsigned short fromSize = (unsigned short)fromBits;
    if (fromSize < toSize)
        return t;
    unsigned fromBase = fromType.BaseType();
    if (!((1 << fromBase) & 0x1e))
        return t;
    unsigned toBase = toType.BaseType();
    if (!((1 << toBase) & 0x1e))
        return t;

    Tuple *next;
    Tuple *dst;
    Tuple *operand;
    unsigned char kind = t->src->kind;
    switch (kind) {
    case 1:
    case 2:
    case 3:
    case 4:
        if (MdmPutShorteningConverts() && toSize < fromSize)
            return t;
        if (tls_80.field_123f4 && toSize == fromSize && toType.Size() < 4 && (toBase == 1) != (fromBase == 1))
            break;
        if (kind == 1 && t->src->reg && t->src->sym->kind == 3 && t->src->sym->def && t->src->type.Size() > 8)
            return t;
        t = OptLiftSrc(t, parent);
        OptChangeSrcType(t, toType);
        tls_80.changed = 1;
        break;
    case 6:
        if (MdmPutShorteningConverts() && toSize < fromSize)
            return t;
        if (tls_80.field_123f4 && toSize == fromSize && toType.Size() < 4 && (toBase == 1) != (fromBase == 1))
            return t;
        t = OptLiftSrc(t, parent);
        t->type = toType;
        tls_80.changed = 1;
        break;
    case 7:
    case 8:
        t = OptConstFold(t, parent);
        break;
    case 12: {
        // Written as tests: a switch ends in a jump of its own to the return, which the original does not have. For the
        // same reason some of the early exits are `break` and others `return t`.
        unsigned opcode = t->src->opcode;
        if (opcode < OPNOT)
            return t;
        if (opcode > OPNEG) {
            if (opcode <= OPADD - 1)
                return t;
            if (opcode <= OPMUL) {
                if (tls_80.field_123f4 && fromSize > toSize)
                    break;
            } else if (opcode == OPSHL) {
                if (tls_80.field_123f4 && fromSize > toSize)
                    return t;
                if (toSize >= 4) {
                    _ReadWriteBarrier();
                    if (toSize < 8)
                        return t;
                }
                if (fromSize == 8)
                    return t;
                // A 64-bit shift can be done in fewer bits when its count is a constant below their number.
                if (fromSize > 8 && toSize <= 8) {
                    Tuple *value = t->src->src;
                    if (KindOf(value->next) != 7)
                        return t;
                    _ReadWriteBarrier();   // the count is read again
                    if (value->next->ival >= toType.Size() * 8)
                        break;
                }
                t = OptLiftSrc(t, parent);
                dst = t->dst;
                t->type = toType;
                OptChangeDstType(dst, toType);
                FinishConvert(OptInsertConvert(t->src, t, toType));
                if (fromSize > 8 && toSize <= 8)
                    FinishConvert(OptInsertConvert(NextOf(t->src), t, toBase == 1 ? g_103e81f4 : g_103e81f8));
                tls_80.changed = 1;
                break;
            } else if (opcode <= OPSHL) {
                return t;
            } else if (opcode > OPXOR) {
                return t;
            }
        }
        t = OptLiftSrc(t, parent);
        dst = t->dst;
        t->type = toType;
        OptChangeDstType(dst, toType);
        for (operand = t->src; operand; operand = next) {
            next = operand->next;
            FinishConvert(OptInsertConvert(operand, t, toType));
        }
        tls_80.changed = 1;
        break;
    }
    case 16:
        t = OptLiftSrc(t, parent);
        dst = t->dst;
        t->type = toType;
        OptChangeDstType(dst, toType);
        FinishConvert(OptInsertConvert(NextOf(t->src), t, toType));
        FinishConvert(OptInsertConvert(NextOf(t->src->next), t, toType));
        tls_80.changed = 1;
        break;
    default:
        return t;
    }
    return t;
}
