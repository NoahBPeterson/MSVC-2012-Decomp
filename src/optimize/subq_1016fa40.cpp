// The operand of an expression is only used under a bit mask: constants lose the bits nobody reads, and an operand
// of which no bit is read becomes 0 (optimize.obj).
class Tuple;
struct tagSYM;

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};
struct SizeWord { unsigned short size : 12; };

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned long opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    int field_1c;
    int field_20;
    tagSYM *sym;
    __int64 value;              // of an integer constant
    Tuple *src;
    Tuple *dst;
    static __int64 FixIval(__int64 value, TupleType type);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *nw);
};

extern __declspec(thread) int tls_f6ec;             // set when a pass changed the tree

__int64 OptLog2(unsigned __int64 value);
__int64 OptAndMask(Tuple *t);
__int64 OptAdjustLongVal(Tuple *expr, long amount);
int OptHoistOutSideEffect(Tuple *t);

enum { KIND_INTCONST = 7, KIND_FLOATCONST = 8 };
enum { OP_CONSTANT = 0x4f7, OP_NOT = 0x515, OP_ADD = 0x52c, OP_SUB = 0x52d, OP_MUL = 0x52e, OP_SHL = 0x530,
       OP_AND = 0x531, OP_XOR = 0x533, OP_SHR = 0x537 };

// 1 << kind, tested as a value.
static __forceinline int ConstMask(Tuple *t)
{
    int mask = (1 << t->kind) & 0x180;
    if (!mask)
        return 0;
    return mask;
}
// The assertion after the read keeps the byte in a register for the comparison.
static __forceinline bool IsIntConst(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind == KIND_INTCONST;
}
// Each use reads the field anew, as the original does.
static __forceinline Tuple *NextOf(Tuple *t) { __assume(t != 0); return t->next; }
static __forceinline Tuple *SrcOf(Tuple *t) { __assume(t != 0); return t->src; }
static __forceinline unsigned long OpcodeOf(Tuple *t) { __assume(t != 0); return t->opcode; }
#define BIT_SIZE(t) ((int)((unsigned short)(t)->type.bits & 0xfff) * 8)

// @ 0x1016fa40 open 92% layout: whole body; with counts entry=1000 fill, speed off, frame align pad,
// conv ?OptAdjustLongVal@@YI_JPAVTuple@@J@Z dead=1, reg _constant$1 edx, prio _value$1 last and prio s954 first the
// instructions and registers agree but for the test for the two opcodes 0x52c and 0x52d, which the original does as
// > 0x52b and <= 0x52d where ours subtracts. Left besides that: the profile's block order (the zero-mask test and the
// shift of a shift are cold). Other counts for the switch's branches do not bring the two comparisons back
void OptPushCstMask(Tuple *t, Tuple *operand, unsigned __int64 mask)
{
    for (;;) {
        if (!mask && !ConstMask(operand)) {
            OptHoistOutSideEffect(operand);
            Tuple::ReplaceSrc(t, operand, Tuple::MakeIntConst(operand->type, 0));
            tls_f6ec = 1;
            return;
        }
        switch (operand->opcode) {
        case OP_CONSTANT: {
            __int64 value = operand->value;
            if ((unsigned __int64)Tuple::FixIval(~(~mask | value), operand->type) < (unsigned __int64)(value & mask))
                value |= Tuple::FixIval(~mask, operand->type);
            else
                value &= mask;
            if (operand->value != value) {
                operand->value = value;
                tls_f6ec = 1;
            }
            return;
        }
        case OP_NOT:
            t = operand;
            operand = operand->src;
            continue;
        case OP_ADD:
        case OP_SUB: {
            unsigned __int64 below = ((__int64)2 << (int)OptLog2(mask)) - 1;
            for (Tuple *src = operand->src; src; src = src->next) {
                OptPushCstMask(operand, src, below);
                if (NextOf(operand->src) && !NextOf(NextOf(operand->src))) {
                    Tuple *constant = src;
                    if (OpcodeOf(src) == OP_SHL || OpcodeOf(src) == OP_AND)
                        constant = src->src->next;
                    if (constant->kind == KIND_INTCONST) {
                        __int64 used;
                        if (OpcodeOf(src) == OP_SHL) {
                            if (constant->value < BIT_SIZE(src))
                                used = (__int64)1 << (int)constant->value;
                            else
                                used = 0;
                        } else {
                            used = constant->value;
                        }
                        mask |= used;
                        below &= -(__int64)(mask & -(__int64)mask);
                    }
                }
            }
            return;
        }
        case OP_MUL:
            mask = ((__int64)2 << (int)OptLog2(mask)) - 1;
            // fall through
        case OP_AND:
        case 0x532:
        case OP_XOR:
            for (Tuple *src = operand->src; src; src = src->next)
                OptPushCstMask(operand, src, mask);
            return;
        case OP_SHL: {
            if (!IsIntConst(NextOf(operand->src)))
                return;
            __int64 amount = NextOf(operand->src)->value;
            mask = OptAndMask(operand) & (mask >> (int)amount);
            t = operand;
            operand = operand->src;
            continue;
        }
        case OP_SHR: {
            Tuple *src = SrcOf(operand);
            if (!IsIntConst(NextOf(SrcOf(operand))))
                return;
            __int64 amount = NextOf(src)->value;
            if (src->opcode == OP_SHL && IsIntConst(NextOf(SrcOf(src)))) {
                __int64 inner = NextOf(SrcOf(src))->value;
                if ((OptAndMask(src) & mask) == mask) {
                    if (inner > 0 && inner < amount && (mask >> (int)(BIT_SIZE(operand) - amount)))
                        return;
                    operand->src->next->value = inner < amount ? amount - inner : 0;
                    src->src->next->value = inner > amount ? inner - amount : 0;
                    tls_f6ec = 1;
                    return;
                }
            }
            if (amount < BIT_SIZE(operand))
                mask <<= (int)amount;
            else
                mask = 0;
            if ((operand->type.bits & 0x1f000) == 0x1000)
                mask |= OptAdjustLongVal(operand, 0x80000000);
            mask = Tuple::FixIval(mask, operand->type);
            t = operand;
            operand = src;
            continue;
        }
        default:
            return;
        }
    }
}
