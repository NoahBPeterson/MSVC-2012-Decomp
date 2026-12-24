// PpSsaSignZeroExtendProp (ssapeeps.obj): joins a sign or zero extension with the move or extension that made its source.
// build: ltcg
class TupleType {
public:
    unsigned bits;                  // 0..11 the size in bytes, 12..16 the base type
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;             // 0x08
    char field_9[3];
    tagSYM *base;                   // 0x0c
    char field_10[0x10];
    unsigned number;                // 0x20
    char field_24[0x40];            // an entry of the register table is 0x64 bytes
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    unsigned char field_d[3];
    TupleType type;                 // 0x10
    int field_14;                   // 0x14
    Tuple *link;                    // 0x18: the definition of a use
    char field_1c[0xc];
    tagSYM *reg;                    // 0x28
    int field_2c;                   // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};

extern const unsigned long RegAttrib[];
struct ThreadBlock {
    char field_0[0x113f4];
    tagSYM *registers;              // 0x113f4
};
__declspec(thread) ThreadBlock tls_block;

Tuple *PpSsaFindDef(Tuple *use, Tuple **definition);
unsigned long MapOpcode(unsigned long op);
tagSYM *RegGetSubReg(tagSYM *reg, int bits, int part);

static __forceinline unsigned char Kind(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(kind < 0x20);         // keeps the later tests, which the original has too
    return kind;
}

static __forceinline unsigned short Size(Tuple *t)
{
    return (unsigned short)t->type.bits & 0xfff;
}

static __forceinline int IsSignExtend(unsigned op)
{
    return op == 0x15c || op == 0x15b || op == 0x15d;
}

// volatile: the original compares with memory each time.
static __forceinline int IsRegister(Tuple *t)
{
    return Kind(t) == 1 && t->reg && *(volatile unsigned char *)&t->reg->kind == Kind(t);
}

static __forceinline int KindIn(Tuple *t, int kinds)
{
    int mask = (1 << Kind(t)) & kinds;
    if (!mask)
        return 0;
    return mask;
}

// A register that the SSA form follows.
static __forceinline int IsSsaRegister(Tuple *t)
{
    if (!IsRegister(t))
        return 0;
    if (!KindIn(t, 6) && !KindIn(t, 0x60))
        return 0;
    if (IsRegister(t) && (RegAttrib[t->reg->number] & 4))
        return 0;
    return 1;
}

static __forceinline tagSYM *SubRegister(tagSYM *reg, Tuple *like)
{
    return RegGetSubReg(&tls_block.registers[reg->base->number], ((unsigned short)like->type.bits & 0xfff) * 8, 0);
}

// @ 0x100816e0 open 91% regalloc: a better source under forcing scores 89% unforced, so it is only described here
// Difference 57 (instructions, block order left out) against 198 for this body. That source: IsRegister reads the register and its kind through accessors
// with `__assume(p != 0)` before the read, IsSsaRegister's last test reads `Reg(t)->kind == Kind(t)` plainly, no volatile,
// and `defSrc` is the variable whose address PpSsaFindDef gets (one slot for both). Lines: shrinkwrap off; spill k0x15d;
// spill k0x15b#1; reg k0x15c#1 eax; spill k0x15c#2; prio __tls_index$1 40; the def's registers late in the function are left.
int PpSsaSignZeroExtendProp(Tuple *t, Tuple **out)
{
    int changed = 0;
    Tuple *found;
    Tuple *src = t->src;
    Tuple *def = PpSsaFindDef(src, &found);
    if (!def)
        return 0;
    unsigned defOp = def->opcode;
    if (defOp != 0x13b) {
        if (defOp != 0x15c && defOp != 0x161 && defOp != 0x15b && defOp != 0x15d && defOp != 0x160 && defOp != 0x162)
            return 0;
        if (IsSignExtend(defOp) != IsSignExtend(t->opcode))
            return 0;
    }
    Tuple *defDst = def->dst;
    if (!IsSsaRegister(defDst) || !defDst->link)
        return 0;
    Tuple *defSrc = def->src;
    if (defOp == 0x13b || defOp == 0x161) {
        if (defSrc->kind == 7 || defSrc->kind == 4)
            return 0;
        if (defSrc->kind == 3 && defSrc->opcode != 0x4fc)
            return 0;
        if (defSrc->kind == 5 && (defSrc->opcode == 0x502 || defSrc->opcode == 0x503))
            return 0;
        if (defSrc->kind == 6 && defSrc->opcode == 0x504)
            return 0;
    }
    if (!IsSsaRegister(src) || !src->link)
        return 0;
    Tuple *dst = t->dst;
    if (Size(dst) > Size(defDst)) {
        unsigned op;
        int size = Size(defSrc);
        if (t->opcode == 0x15c || t->opcode == 0x15d || t->opcode == 0x15b) {
            if (size == 1)
                op = 0x15b;
            else
                op = size == 2 ? 0x15d : 0x15c;
        } else {
            if (size == 1)
                op = 0x160;
            else
                op = size == 2 ? 0x162 : 0x161;
        }
        def->opcode = MapOpcode(op);
        defDst->type = dst->type;
        def->type = dst->type;
        defDst->reg = SubRegister(defDst->reg, dst);
        changed = 1;
    }
    if (def->opcode != 0x13b && Size(defSrc) <= Size(src) && Size(defDst) >= Size(dst)) {
        t->opcode = MapOpcode(0x13b);
        src->type = dst->type;
        t->type = dst->type;
        src->reg = SubRegister(src->reg, dst);
        changed = 1;
    }
    if (changed)
        *out = t;
    return changed;
}
