// Optimisation passes over the instruction list.
// The few declarations this file needs, at the offsets read off the code.
struct tagSYM;
struct tagBLOCK;
enum TyBaseType { TYBT_UNKNOWN = 0 };
enum TyFEAlign { TYFEA_DEFAULT = 0 };

class TupleType {
public:
    // The base type is the five bits at 12..16; comparing it as a bit-field gives the xor/test-mask code.
    union {
        unsigned bits;
        struct {
            unsigned low : 12;
            unsigned base : 5;
            unsigned rest : 15;
        };
    };
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
    // The assertion after the read keeps the masked size apart from its uses.
    __forceinline unsigned short Size() const
    {
        unsigned short size = bits & 0xfff;
        __assume(this != 0);
        return size;
    }
    static bool __fastcall EquivType(const TupleType &a, const TupleType &b);
private:
    void Init(TyBaseType, unsigned short, TyFEAlign);
};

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
    tagBLOCK *block;
    unsigned short line;
    unsigned short field_22;
    union { Tuple *field_24; tagSYM *sym; };
    int field_28;
    int field_2c;
    Tuple *src;
    Tuple *dst;
    static void Free(Tuple *t);
    static Tuple *FindUse(Tuple *t, Tuple **out);
};

// Helpers whose bodies live in the DLL; only their signatures are needed here.
 static Tuple *UnlinkSrcStatic(Tuple *instr, Tuple *leaf);
 static Tuple *InsertAfterLeafStatic(Tuple *instr, Tuple *after, Tuple *leaf);
 Tuple *__fastcall OptLiftSrc(Tuple *instr, Tuple *src);
 Tuple *__fastcall OptLeftWeightTree(Tuple *t);
 Tuple *__fastcall OptRebuildTuples(Tuple *t);
 Tuple *__fastcall OptInsertConvert(Tuple *instr, Tuple *parent, TupleType type);
 void __fastcall Init(Tuple *out, unsigned a, unsigned b, unsigned c);
 tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);
 void __fastcall MapOpcode(Tuple *instr, unsigned code);
 void __fastcall ReplaceSrc(Tuple *instr, Tuple *src);
 void __fastcall Remove(Tuple *instr);
 unsigned short __fastcall OptDemotedIntrinsicNum(Tuple *t);
 int __fastcall OptDoubleConstMakeSingle(Tuple *t);
 void __fastcall OptPopOpr(Tuple *instr, Tuple *leaf, Tuple *newLeaf);
 void __fastcall OptRemoveCvt(Tuple *instr, Tuple *other);
 void __fastcall OptRetypeOp(Tuple *instr, TupleType type);

// The symbol reached through field_24; its low type bits are at +0x24.
struct OptSym {
    TupleType type;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    unsigned low_type;
};

// An instruction with the demoted-intrinsic field at +0x48.
struct OptInstr {
    int pad[18];
    unsigned short intrinsic;
};

// @ 0x101dd5d0 exact
unsigned short __fastcall OptDemotedIntrinsicNum(Tuple *t)
{
    unsigned short v = ((OptInstr *)t)->intrinsic;
    switch (v) {
    case 0x11: return 0x10;
    case 0x18: return 0x17;
    case 0x5d: return 0xe6;
    case 0x61: return 0x60;
    case 0x65: return 0x64;
    case 0x69: return 0x68;
    case 0x6b: return 0x6a;
    case 0x6f: return 0x6e;
    case 0x73: return 0x72;
    case 0x7f: return 0x7e;
    case 0x81: return 0x80;
    case 0x83: return 0x82;
    case 0x85: return 0x84;
    case 0x87: return 0x86;
    case 0x89: return 0x88;
    case 0x8b: return 0x8a;
    case 0xae: return 0x150;
    case 0xc3: return 0xe7;
    case 0xc4: return 0xe8;
    default: return 0;
    }
}

// OptPopOpr (0x101ddd50) is in optimize/popopr_ltcg.cpp (FindLeafPrev keeps edx: needs ltcg).

// @ 0x101de130 forced shrinkwrap off
void __fastcall OptRemoveLengthenShorten(Tuple *instr, Tuple *src)
{
    if (instr->opcode != 0x514)
        return;
    Tuple *dst = instr->src;
    if (dst->opcode != 0x514)
        return;
    unsigned short a = (unsigned short)(dst->type.bits & 0xfff);
    unsigned short b = (unsigned short)(instr->type.bits & 0xfff);
    if (b >= a)
        return;
    if (!TupleType::EquivType(instr->type, dst->src->type))
        return;
    // Same base type: the differing bits must all be outside the 12..16 field.
    if (instr->type.base != dst->type.base)
        return;
    Tuple *r = OptLiftSrc(instr, src);
    OptLiftSrc(r, src);
}

// @ 0x101de1d0 forced frame align pad; reg t149 eax; reg prev edi
Tuple *__fastcall OptTreeToTuples(Tuple *t)
{
    Tuple *instr = OptRebuildTuples(OptLeftWeightTree(t));
    unsigned mask = (1u << instr->kind) & 0xffe;
    __assume(mask <= 0xffe); // Materialize the mask rather than folding it into test.
    if (mask) {
        Tuple *use = 0;
        Tuple *prev = instr->field_24->prev;
        Tuple *node = instr;
        instr = prev;
        Tuple::FindUse(prev, &use);
        use->field_28 = node->field_28;
        Tuple::Free(node);
    }
    return instr;
}

struct OptThreadState {
    char field_0[0xf6f5];
    unsigned char isDouble;                         // the thread's 0xf6fd: the tree computes an x87 value
    char field_f6f6[0x123ec - 0xf6f6];
    int field_123ec;                                // the thread's 0x123f4
};
extern __declspec(thread) OptThreadState tls_8;
extern __declspec(thread) int tls_f6ec;             // set when a pass changed the tree
static __forceinline OptThreadState *State()
{
    OptThreadState *state = &tls_8;
    __assume(state != 0);
    return state;
}

enum { OP_CONVERT = 0x514 };
#define TYPE_SIZE(t) ((unsigned short)((t).bits & 0xfff))
// The mask of the integer base types; returned as a value, it is tested with and, not test.
static __forceinline int IntegerMask(TupleType type)
{
    int mask = (1 << type.base) & 0x1e;
    if (!mask)
        return 0;
    return mask;
}
// The original reads the operand of the inner convert anew at each use.
static __forceinline Tuple *Src(Tuple *t) { return *(Tuple *volatile *)&t->src; }

// The leaf test's mask, returned as a value for the same reason.
static __forceinline int LeafMask(Tuple *t)
{
    int mask = (1 << t->kind) & 0xffe;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline TupleType TypeOf(Tuple *t)
{
    TupleType type = t->type;
    __assume(t != 0);
    return type;
}

// A convert of a convert folds into one, or goes away when it changes nothing.
// @ 0x101dd810 open 87% regalloc: whole body; with counts entry=0 bi@1.0=0:0:0 fill, speed off and instr in edi, src in ebx, mask in eax, some twenty instructions differ: the original ands the size in 16 bits (ours widens the local), gives the first return a copy of src in esi and has 4 bytes less of frame. It probably had no saved locals: the link knows that EquivType writes nothing and shares the two values over its call
Tuple *__fastcall OptFoldConvert(Tuple *instr, Tuple *parent)
{
    while (instr->opcode == OP_CONVERT) {
        // Volatile: the original keeps the type and its size in the frame from here to SymMakeEquiv.
        TupleType savedType;
        volatile unsigned short savedSize;
        Tuple *src = instr->src;
        if (TupleType::EquivType(instr->type, src->type)) {
            OptLiftSrc(instr, parent);
            tls_f6ec = 1;
            return src;
        }
        TupleType type = instr->type;
        *(volatile unsigned *)&savedType.bits = type.bits;
        if (!IntegerMask(type))
            break;
        unsigned short size = TYPE_SIZE(instr->type);
        savedSize = size;
        if (size > TYPE_SIZE(src->type))
            break;
        if (src->opcode != OP_CONVERT)
            break;
        if (!IntegerMask(TypeOf(Src(src))))
            break;
        if (TYPE_SIZE(src->type) <= TYPE_SIZE(Src(src)->type)
            && TYPE_SIZE(Src(src)->type) <= (State()->field_123ec ? 4 : 8)) {
            OptLiftSrc(src, instr);
            tls_f6ec = 1;
            break;
        }
        if (TYPE_SIZE(src->type) < TYPE_SIZE(Src(src)->type))
            break;
        if (!TupleType::EquivType(Src(src)->type, instr->type))
            break;
        if (LeafMask(Src(src)))
            break;
        Tuple *dst = src->dst;
        dst->sym = SymMakeEquiv(dst->sym, savedType, savedSize, 0);
        dst->type = instr->type;
        src->type = instr->type;
        OptLiftSrc(instr, parent);
        tls_f6ec = 1;
        instr = src;
    }
    return instr;
}

extern TupleType g_103e81fc;                        // the type of a single-precision float
// The assertion after the read keeps the type in a register of its own for the comparison.
static __forceinline unsigned TypeBits(Tuple *t)
{
    unsigned bits = t->type.bits;
    __assume(t != 0);
    return bits;
}

// A float operation whose operands are converts from single precision is done in single precision.
// @ 0x101ddb30 exact
Tuple *__fastcall OptPopFloatConvert(Tuple *instr, Tuple *child, Tuple *parent)
{
    switch (instr->opcode) {
    case OP_CONVERT: {
        if (instr->type.bits == g_103e81fc.bits) {
            Tuple *src = child->src;
            OptPopOpr(parent, instr, src);
            child->src = 0;
            Tuple::Free(child);
            instr->src = 0;
            Tuple::Free(instr);
            return src;
        }
        break;
    }
    case 0x516: {
        OptRetypeOp(instr, g_103e81fc);
        OptPopOpr(parent, instr, child);
        Tuple *src = child->src;
        child->src = instr;
        instr->src = src;
        return child;
    }
    case 0x52c:
    case 0x52d:
    case 0x52e:
    case 0x534: {
        if (State()->isDouble)
            return 0;
        if (instr->src->next->next)
            return 0;
        Tuple *other = instr->src;
        if (other == child)
            other = child->next;
        if (other->opcode == OP_CONVERT) {
            if (TypeBits(other->src) != g_103e81fc.bits)
                return 0;
            OptRetypeOp(instr, g_103e81fc);
            OptPopOpr(parent, instr, child);
            Tuple *src = child->src;
            child->src = instr;
            if (instr->src == child) {
                instr->src = src;
                src->next = other->src;
            } else {
                Tuple *rest = other->src;
                instr->src = rest;
                rest->next = src;
            }
            other->src = 0;
            Tuple::Free(other);
            return child;
        }
        if (other->opcode != 0x4f9)
            return 0;
        if (instr->opcode == 0x534 && other == instr->src)
            return 0;
        if (!OptDoubleConstMakeSingle(other))
            return 0;
        OptRetypeOp(instr, g_103e81fc);
        OptPopOpr(parent, instr, child);
        Tuple *src = child->src;
        child->src = instr;
        if (instr->src == child) {
            instr->src = src;
            src->next = other;
        } else {
            instr->src = other;
            other->next = src;
        }
        return child;
    }
    case 0x53d: {
        Tuple *other = instr->src;
        if (other == child)
            other = child->next;
        if (other->opcode == OP_CONVERT) {
            if (other->src->type.bits != g_103e81fc.bits)
                return 0;
            instr->type = g_103e81fc;
            OptRemoveCvt(instr, child);
            OptRemoveCvt(instr, other);
            return instr;
        }
        if (other->opcode != 0x4f9)
            return 0;
        if (!OptDoubleConstMakeSingle(other))
            return 0;
        instr->type = g_103e81fc;
        OptRemoveCvt(instr, child);
        return instr;
    }
    }
    return 0;
}

struct tagSYM {
    char field_0[0x18];
    int field_18;
};

struct OptState {
    char field_0[0xf6ec];
    int changed;                                    // set when a pass changed the tree
    char field_f6f0[0x123f4 - 0xf6f0];
    int field_123f4;
};
extern __declspec(thread) OptState tls_0;

#define IS_INTEGER(t) ((1 << (t).base) & 0x1e)

// The destination of a retyped instruction gets a symbol of the new type.
static __forceinline void RetypeDst(Tuple *instr, TupleType type)
{
    Tuple *dst = instr->dst;
    instr->type = type;
    tagSYM *sym = SymMakeEquiv(dst->sym, type, type.Size(), 0);
    dst->sym = sym;
    if (dst->kind == 1 && sym->field_18)
        dst->field_28 = (int)sym;
    dst->type = type;
}

// An operation on operands shortened from a wider integer type is done in the wider type, and the result shortened.
// @ 0x101ddda0 forced counts entry=0 fill; speed off; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; reg base ecx; reg convert#2 eax; slot _dst$1$3424 -4; slot _wanted -8; slot tv715 -12; slot _target -8; frame align pad; slot _lifted -28; slot _next -24; order 17 10 < 13
Tuple *__fastcall OptPopShortenConvert(Tuple *instr, Tuple *parent)
{
    switch (instr->opcode) {
    case 0x515:
    case 0x52c:
    case 0x52e:
    case 0x531:
    case 0x532:
    case 0x533: {
        Tuple *convert = instr->src;
        if (convert->opcode != OP_CONVERT)
            break;
        TupleType wide = convert->src->type;
        TupleType narrow = convert->type;
        if (TYPE_SIZE(narrow) >= TYPE_SIZE(wide))
            break;
        if (!IS_INTEGER(wide))
            break;
        TyBaseType base = (TyBaseType)narrow.base;
        if (!IS_INTEGER(narrow))
            break;
        if ((int)(narrow.bits & 0xfff) >= (tls_0.field_123f4 ? 4 : 8))
            break;
        for (Tuple *op = convert->next; op; op = op->next) {
            if (op->opcode != OP_CONVERT)
                return instr;
            if (TYPE_SIZE(wide) != TYPE_SIZE(op->src->type))
                return instr;
            TupleType expected(base, narrow.Size(), TYFEA_DEFAULT);
            TupleType actual((TyBaseType)op->type.base, TYPE_SIZE(op->type), TYFEA_DEFAULT);
            if (expected.bits != actual.bits)
                return instr;
        }
        TupleType type;
        {
            TupleType widened(base, wide.Size(), TYFEA_DEFAULT);
            type = widened;
        }
        {
            Tuple *next;
            TupleType target = type;
            for (Tuple *op = instr->src; op; op = next) {
                next = op->next;
                Tuple *lifted = OptLiftSrc(op, instr);
                if (!TupleType::EquivType(lifted->type, target))
                    OptInsertConvert(lifted, instr, type);
            }
        }
        RetypeDst(instr, type);
        instr = OptInsertConvert(instr, parent, narrow);
        tls_0.changed = 1;
        break;
    }
    case 0x516:
    case 0x530: {
        Tuple *convert = instr->src;
        if (convert->opcode != OP_CONVERT)
            break;
        TupleType wide = convert->src->type;
        TupleType narrow = convert->type;
        if (TYPE_SIZE(narrow) >= TYPE_SIZE(wide))
            break;
        if (!IS_INTEGER(wide))
            break;
        TyBaseType base = (TyBaseType)narrow.base;
        if (!IS_INTEGER(narrow))
            break;
        if ((int)(narrow.bits & 0xfff) >= (tls_0.field_123f4 ? 4 : 8))
            break;
        TupleType type;
        {
            TupleType widened(base, wide.Size(), TYFEA_DEFAULT);
            type = widened;
        }
        TupleType wanted = type;
        OptLiftSrc(instr->src, instr);
        RetypeDst(instr, type);
        if (!TupleType::EquivType(wanted, instr->src->type))
            OptInsertConvert(instr->src, instr, type);
        instr = OptInsertConvert(instr, parent, narrow);
        tls_0.changed = 1;
        break;
    }
    }
    return instr;
}
