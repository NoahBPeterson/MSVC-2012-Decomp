// build: ltcg
// Lowering: brings the operands of an instruction into the registers that the machine's opcode table asks for.
struct tagSYM;

class TupleType {
public:
    unsigned bits;                                  // bits 0..11: the size in bytes
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
};

enum { KIND_REG = 1 };                              // Tuple::kind

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;                                     // +8
    unsigned char kind;                             // +0xc
    unsigned char field_d[3];
    TupleType type;                                 // +0x10
    int field_14;
    Tuple *prev;                                    // +0x18
    int field_1c[3];
    tagSYM *reg;                                    // +0x28
    int field_2c;
    Tuple *src;                                     // +0x30
    Tuple *dst;                                     // +0x34

    static Tuple *MakeReg(unsigned long op, TupleType type, tagSYM *sym, tagSYM *reg);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *leaf);
    static Tuple *ReplaceDst(Tuple *t, Tuple *old, Tuple *leaf);
};

// The table of the machine's opcodes, 11 bytes for each: how the destination has to be (+0), how the sources have to be
// (+1..+6), whether some operand is tied to a machine register (+7), the numbers of destinations (+8) and sources (+9).
extern signed char g_10006909[], g_10006910[], g_10006911[], g_10006912[];

tagSYM *SymMakeTmpVar(TupleType type);
void LoMdAddMissingDsts(Tuple *t);
void LoMdAddCopy(Tuple *dst, Tuple *src, Tuple *where);
tagSYM *LoMdGetDstRegConstraint(Tuple *t, int n);
tagSYM *LoMdGetSrcRegConstraint(Tuple *t, int n);
unsigned char LoMdSrcMustBeReg(Tuple *t, Tuple *src, int n);

// The body of 0x101aab60 (src/lower/lomddstmustbereg.cpp), kept a call.
__declspec(noinline) unsigned char LoMdDstMustBeReg(Tuple *t, Tuple *other, int arg)
{
    unsigned op = t->opcode;
    int cls = g_10006909[op * 11];
    switch (cls) {
    case 0:
        return 1;
    case 3:
        return 0;
    case 4:
        if (op > 0x2b2) {
            if (op != 0x32d && op != 0x32f)
                return arg != 0;
        } else if (op == 0x2b2 || op == 0x126 || op <= 0x122 || op == 0x54 || op == 0x56)
            return arg != 0;
        return t->src->kind != 1;
    default:
        __assume(0);
    }
}

// @ 0x10144830 forced 0,1,2,4,13,14,15,19,20,21,5,6,22,23,27,28,29,10,11,12,24,25,26,30~,16,31,17,18,8,9,3,7; speed off; counts entry=1000 fill; frame align pad; reg _entry$1 ecx; reg _n$1 edx; spill _ndst$1#2
void LoMdLegalizeNotSimpleInstr(Tuple *t)
{
    int entry = t->opcode * 11;
    if (g_10006910[entry])
        LoMdAddMissingDsts(t);

    int ndst = g_10006911[entry];
    int nsrc = g_10006912[entry];
    if (nsrc < 0)
        nsrc = t->type.Size() == 1 ? 2 : 3;

    Tuple *dst = t->dst;
    for (int i = 0; i < ndst; i++, dst = dst->next) {
        tagSYM *constraint;
        if (dst->kind != KIND_REG) {
            if (!LoMdDstMustBeReg(t, dst, i))
                continue;
            constraint = LoMdGetDstRegConstraint(t, i);
        } else {
            if (!g_10006910[entry])
                continue;
            constraint = LoMdGetDstRegConstraint(t, i);
            if (!constraint || dst->reg == constraint)
                continue;
        }
        TupleType type = dst->type;
        Tuple *reg = Tuple::MakeReg(0x4fb, type, SymMakeTmpVar(type), constraint);
        LoMdAddCopy(dst, reg, t);
        dst = Tuple::ReplaceDst(t, dst, reg);
    }

    Tuple *src = t->src;
    for (int n = 0; n < nsrc; n++, src = src->next) {
        tagSYM *constraint;
        if (src->kind != KIND_REG) {
            if (!LoMdSrcMustBeReg(t, src, n))
                continue;
            constraint = LoMdGetSrcRegConstraint(t, n);
        } else {
            if (!g_10006910[entry])
                continue;
            constraint = LoMdGetSrcRegConstraint(t, n);
            if (!constraint || src->reg == constraint)
                continue;
        }
        TupleType type = src->type;
        Tuple *reg = Tuple::MakeReg(0x4fb, type, SymMakeTmpVar(type), constraint);
        LoMdAddCopy(reg, src, t->prev);
        src = Tuple::ReplaceSrc(t, src, reg);
    }
}
