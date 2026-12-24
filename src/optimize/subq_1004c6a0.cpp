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
void __fastcall DetachInstrMemRefRegs(Tuple *t);
int __fastcall MdmPutShorteningConverts();
extern TupleType g_103e81f4, g_103e81f8;
extern __declspec(thread) int tls_123f4;
extern __declspec(thread) int tls_f6ec;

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
        DetachInstrMemRefRegs(t);
        t->field_24 = 2;
    }
}

// @ 0x1004c6a0 open 85% regalloc: the statements are the original's; ours keeps the new size in edi (original edx), the old one in edx (original eax, then its stack slot) and the old base type in ecx (original edi). With t forced to ebx, toBits to edx and the constant 4 to eax, 52 of 374 instructions still differ, 20 of them jumps
Tuple *__fastcall OptPushShortConvert(Tuple *t, Tuple *parent)
{
    TupleType toType = t->type;
    TupleType fromType = t->src->type;
    unsigned toBits = t->type.Bytes();
    unsigned short toSize = (unsigned short)toBits;
    unsigned fromBits = t->src->type.Bytes();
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
    Tuple *operand;
    unsigned char kind = t->src->kind;
    switch (kind) {
    case 1:
    case 2:
    case 3:
    case 4:
        if (MdmPutShorteningConverts() && toSize < fromSize)
            return t;
        if (tls_123f4 && toSize == fromSize && toType.Size() < 4 && (toBase == 1) != (fromBase == 1))
            return t;
        if (kind == 1 && t->src->reg && t->src->sym->kind == 3 && t->src->sym->def && t->src->type.Size() > 8)
            return t;
        t = OptLiftSrc(t, parent);
        OptChangeSrcType(t, toType);
        tls_f6ec = 1;
        break;
    case 6:
        if (MdmPutShorteningConverts() && toSize < fromSize)
            return t;
        if (tls_123f4 && toSize == fromSize && toType.Size() < 4 && (toBase == 1) != (fromBase == 1))
            return t;
        t = OptLiftSrc(t, parent);
        t->type = toType;
        tls_f6ec = 1;
        break;
    case 7:
    case 8:
        return OptConstFold(t, parent);
    case 12:
        switch (t->src->opcode) {
        case OPADD:
        case OPSUB:
        case OPMUL:
            if (tls_123f4 && fromSize > toSize)
                return t;
            // fall through
        case OPNOT:
        case OPNEG:
        case OPAND:
        case OPOR:
        case OPXOR:
            t = OptLiftSrc(t, parent);
            t->type = toType;
            OptChangeDstType(t->dst, toType);
            for (operand = t->src; operand; operand = next) {
                next = operand->next;
                FinishConvert(OptInsertConvert(operand, t, toType));
            }
            tls_f6ec = 1;
            break;
        case OPSHL:
            if (tls_123f4 && fromSize > toSize)
                return t;
            if (toSize < 4)
                _ReadWriteBarrier();
            else if (toSize < 8)
                return t;
            if (fromSize == 8)
                return t;
            // A 64-bit shift can be done in fewer bits when its count is a constant below their number.
            if (fromSize > 8 && toSize <= 8) {
                Tuple *value = t->src->src;
                if (KindOf(value->next) != 7)
                    return t;
                _ReadWriteBarrier();   // the count is read again
                if (value->next->ival >= toType.Size() * 8)
                    return t;
            }
            t = OptLiftSrc(t, parent);
            t->type = toType;
            OptChangeDstType(t->dst, toType);
            FinishConvert(OptInsertConvert(t->src, t, toType));
            if (fromSize > 8 && toSize <= 8)
                FinishConvert(OptInsertConvert(NextOf(t->src), t, toBase == 1 ? g_103e81f4 : g_103e81f8));
            tls_f6ec = 1;
            break;
        default:
            return t;
        }
        break;
    case 16:
        t = OptLiftSrc(t, parent);
        t->type = toType;
        OptChangeDstType(t->dst, toType);
        FinishConvert(OptInsertConvert(t->src->next, t, toType));
        FinishConvert(OptInsertConvert(NextOf(t->src->next), t, toType));
        tls_f6ec = 1;
        break;
    default:
        return t;
    }
    return t;
}
