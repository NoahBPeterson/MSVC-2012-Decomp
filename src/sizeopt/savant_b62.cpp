// SSA peephole passes.
struct tagSYM;

class TupleType {
public:
    unsigned bits;                                 // bits 12..16: the base type
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    volatile unsigned char kind;    // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    TupleType type;                 // 0x10
    int field_14;                   // 0x14
    union { Tuple *prev; Tuple *ud_link; };          // 0x18
    union { void *block; unsigned operandFlags; };   // 0x1c
    unsigned short line;            // 0x20
    unsigned short field_22;        // 0x22
    union { int field_24; tagSYM *sym; };            // 0x24
    union { int field_28; tagSYM *reg; };            // 0x28
    union { int field_2c; tagSYM *indirectSym; };    // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    int field_38;                   // 0x38
    int field_3c;                   // 0x3c

    void set_ssa_DefNo(unsigned value);
    static Tuple *__fastcall MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                       void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
    static Tuple *__fastcall MakeEa(unsigned long opcode, TupleType type, tagSYM *sym, long offset, Tuple *a, Tuple *b);
    static Tuple *__fastcall MakeDataAddr(unsigned long op, tagSYM *sym);
    static Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
    static Tuple *__fastcall Tuple::ReplaceSrc(Tuple *t, Tuple *a, Tuple *b, Tuple *c);
    static Tuple *__fastcall Tuple::AppendSrc(Tuple *a, Tuple *b);
    static Tuple *__fastcall Tuple::PrependSrc(Tuple *t, Tuple *a);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
};

// ---------------------------------------------------------------------------------------------------------------
// PpSsaSignZeroExtendProp: propagate a sign or zero extension of a definition into its use (ssapeeps.obj).
// ---------------------------------------------------------------------------------------------------------------

// The symbol fields the SSA peepholes read.
struct PpSym {
    char pad_0[8];
    unsigned char kind;             // 0x08
    char pad_9[3];
    PpSym *base;                    // 0x0c
    char pad_10[0x10];
    unsigned number;                // 0x20
};

extern const unsigned long RegAttrib[];
extern __declspec(thread) tagSYM *tls_113f4;     // the physical register table, 0x64 bytes an entry

Tuple *__fastcall PpSsaFindDef(Tuple *use, Tuple **definition);
unsigned long __fastcall MapOpcode(unsigned long op);
tagSYM *__fastcall RegGetSubReg(tagSYM *s, int a, int b);

// @ 0x100816e0 open 78% regalloc: the opcode/type flow and both rewrites are reproduced; the build folds the kind==1 facts that the original re-tests (no (1<<kind)&6 test, cmp reg->kind,1 where the original compares with cl), and tls_index goes into the other register
int __fastcall PpSsaSignZeroExtendProp(Tuple *t, Tuple **out)
{
    int status = 0;
    Tuple *found;
    Tuple *def = PpSsaFindDef(t->src, &found);
    if (!def)
        return 0;
    unsigned op = def->opcode;
    if (op != 0x13b && op != 0x15b && op != 0x15c && op != 0x15d &&
        op != 0x160 && op != 0x161 && op != 0x162)
        return 0;
    if (op != 0x13b) {
        int defSign = op == 0x15b || op == 0x15c || op == 0x15d;
        int useSign;
        if (t->opcode == 0x15c)
            useSign = op == 0x15c;
        else if (t->opcode == 0x15b || t->opcode == 0x15d)
            useSign = 1;
        else
            useSign = 0;
        if (defSign != useSign)
            return 0;
    }
    Tuple *dst = def->dst;
    unsigned char kind = dst->kind;
    if (kind != 1)
        return 0;
    tagSYM *reg = dst->reg;
    if (reg && ((PpSym *)reg)->kind == kind) {
        if (!((1u << kind) & 6) && !((1u << kind) & 0x60))
            return 0;
        if (RegAttrib[((PpSym *)reg)->number] & 4)
            return 0;
    }
    if (!dst->prev)
        return 0;
    Tuple *src2 = def->src;
    if (op == 0x13b || op == 0x161) {
        unsigned char k = src2->kind;
        if (k == 7 || k == 4)
            return 0;
        if (k == 3) {
            if (src2->opcode != 0x4fc)
                return 0;
        } else if (k == 5) {
            if (src2->opcode == 0x502 || src2->opcode == 0x503)
                return 0;
        } else if (k == 6) {
            if (src2->opcode == 0x504)
                return 0;
        }
    }
    Tuple *src = t->src;
    kind = src->kind;
    if (kind != 1)
        return 0;
    reg = src->reg;
    if (!reg)
        return 0;
    if (((PpSym *)reg)->kind != kind)
        return 0;
    if (!((1u << kind) & 6) && !((1u << kind) & 0x60))
        return 0;
    if (RegAttrib[((PpSym *)reg)->number] & 4)
        return 0;
    if (!src->prev)
        return 0;
    Tuple *tdst = t->dst;
    if (((unsigned short)tdst->type.bits & 0xfff) <= ((unsigned short)dst->type.bits & 0xfff)) {
        unsigned size = (unsigned short)src2->type.bits & 0xfff;
        unsigned op2;
        if (t->opcode == 0x15c || t->opcode == 0x15d || t->opcode == 0x15b) {
            if (size == 1)
                op2 = 0x15b;
            else
                op2 = 0x15c + (size == 2);
        } else {
            if (size == 1)
                op2 = 0x15b;
            else
                op2 = 0x161 + (size == 2);
        }
        def->opcode = MapOpcode(op2);
        dst->type = tdst->type;
        def->type = tdst->type;
        dst->reg = RegGetSubReg((tagSYM *)((char *)tls_113f4 + ((PpSym *)dst->reg)->base->number * 0x64),
                                ((unsigned short)tdst->type.bits & 0xfff) * 8, 0);
        status = 1;
    }
    if (def->opcode != 0x13b &&
        ((unsigned short)src2->type.bits & 0xfff) <= ((unsigned short)src->type.bits & 0xfff) &&
        ((unsigned short)dst->type.bits & 0xfff) >= ((unsigned short)tdst->type.bits & 0xfff)) {
        t->opcode = MapOpcode(0x13b);
        src->type = tdst->type;
        t->type = tdst->type;
        src->reg = RegGetSubReg((tagSYM *)((char *)tls_113f4 + ((PpSym *)src->reg)->base->number * 0x64),
                                ((unsigned short)tdst->type.bits & 0xfff) * 8, 0);
        status = 1;
    }
    if (status) {
        *out = t;
        return 1;
    }
    return 0;
}



// ---------------------------------------------------------------------------------------------------------------
// PpSsaSplitComplexLea: split a complex LEA into its pieces (ssapeepscommon.obj).
// ---------------------------------------------------------------------------------------------------------------

struct SsaTls {
    char pad_0[0x115a4];
    int field_115a4;                               // 0x115a4 of the state at tls_8
};
extern __declspec(thread) SsaTls tls_8;

// A register symbol, as the SSA peepholes see it.
struct PpReg {
    char pad_0[8];
    unsigned char kind;             // 0x08
    char pad_9[3];
    PpReg *field_c;                 // 0x0c
    char pad_10[0x10];
    unsigned number;                // 0x20
};

unsigned __fastcall SsaAddForwardEdge();
void __fastcall SsaAddAllUses(Tuple *);
void __fastcall SsaRemoveAllUses(Tuple *);
int __fastcall PpCcLiveAtTuple(Tuple *);
void __fastcall PpAddCcDst(Tuple *);
void __fastcall PpSsaRetypeReg(Tuple *, TupleType);
Tuple *__fastcall PpSsaAllocateTmpIntReg(Tuple *);

// @ 0x100e7920 open 50% other: only the entry checks and the MakeUnary/MakeEa/ReplaceSrc rewrite blocks are reproduced; the two operand paths (src opcode 0x500 or not) and the SSA def-use fixups are approximated, and several of the original branches are missing
int __fastcall PpSsaSplitComplexLea(Tuple *t, Tuple **out)
{
    if (tls_8.field_115a4 == 0)
        return 0;
    Tuple *dst = t->dst;
    Tuple *src = t->src;
    unsigned char kind = dst->kind;
    if (kind != 1)
        return 0;
    tagSYM *reg = dst->reg;
    if (!reg)
        return 0;
    if (((PpReg *)reg)->kind != kind)
        return 0;
    if (!((1u << kind) & 6) && !((1u << kind) & 0x60))
        return 0;
    if (kind == 1 && ((PpReg *)reg)->kind == kind && (RegAttrib[((PpReg *)reg)->number] & 4))
        return 0;
    if (!dst->prev)
        return 0;
    if (src->kind != 5)
        return 0;

    Tuple *a = (Tuple *)src->field_2c;
    Tuple *b = src->src;
    Tuple *c = src->dst;
    long long value = src->field_38;
    Tuple *u = 0;
    if (src->opcode != 0x500) {
        if (!b)
            return 0;
        if (b->kind != 1)
            return 0;
        tagSYM *br = b->reg;
        if (!br)
            return 0;
        if (((PpReg *)br)->kind != 1)
            return 0;
        if (((PpReg *)br)->number == 5)
            return 0;
        if (!c)
            return 0;
        if (value == 0 && a == 0) {
            unsigned n1 = ((PpReg *)br)->number;
            unsigned m = src->operandFlags & 0xf;
            if (n1 != 0xe && n1 != 6 && n1 != 0x1e && n1 != 0x16)
                return 0;
            tagSYM *cr = c->reg;
            if (m == 0 && ((PpReg *)cr)->number != 0x16 && ((PpReg *)cr)->number != 6 &&
                ((PpReg *)cr)->number != 0xe && ((PpReg *)cr)->number != 0x1e) {
                src->src = c;
                src->dst = b;
                *out = t;
                return 1;
            }
        }
        if (c->kind == 1 && c->reg && ((PpReg *)c->reg)->kind == 1 &&
            ((PpReg *)br)->number == ((PpReg *)c->reg)->number) {
            // the source operand can be typed directly
            Tuple *e = Tuple::MakeEa(0x501, t->type, 0, 0, 0, c);
            unsigned flags = src->operandFlags & 0xf;
            e->operandFlags ^= (e->operandFlags ^ flags) & 0xf;
            Tuple::ReplaceSrc(t, src, e, 0);
            e->src->field_14 &= 0xfffffffc;
            e->src->set_ssa_DefNo(0);
            e->src->prev = dst;
            *out = t;
            return 1;
        }
    } else {
        if (c->kind != 1)
            return 0;
        tagSYM *cr = c->reg;
        if (!cr)
            return 0;
        if (((PpReg *)cr)->kind != 1)
            return 0;
        if (value != 0)
            return 0;
        tagSYM *dr = dst->reg;
        if (((PpReg *)cr)->number != ((PpReg *)dr)->field_c->number) {
            Tuple *data = Tuple::MakeDataAddr(0x4fc, (tagSYM *)a);
            u = Tuple::MakeUnary(0x114, t->type, dst, data, Tuple::InsertBefore, t);
            u->dst->field_14 = (u->dst->field_14 & ~1) | 2;
            u->dst->set_ssa_DefNo(SsaAddForwardEdge());
            u->dst->prev = u;
            u->field_2c = t->field_2c;
            SsaAddAllUses(u);
            SsaRemoveAllUses(t);
            Tuple *e = Tuple::MakeEa(0x4ff, t->type, 0, 0, 0, u->dst);
            unsigned flags = src->operandFlags & 0xf;
            e->operandFlags ^= (e->operandFlags ^ flags) & 0xf;
            Tuple::ReplaceSrc(t, src, e, 0);
            e->src->field_14 &= 0xfffffffc;
            e->src->set_ssa_DefNo(0);
            e->src->prev = u->dst;
            *out = t;
            return 1;
        }
    }
    if (!u) {
        u = Tuple::MakeUnary(0x114, t->type, dst, src, Tuple::InsertBefore, t);
        u->src->field_38 = 0;
        u->src->field_2c = 0;
        u->dst->set_ssa_DefNo(SsaAddForwardEdge());
        u->dst->prev = u;
        u->field_2c = t->field_2c;
        SsaAddAllUses(u);
        SsaRemoveAllUses(t);
        if (a != 0 || PpCcLiveAtTuple(t)) {
            Tuple *e = Tuple::MakeEa(0x4fe, t->type, 0, 0, u->dst, src);
            Tuple::ReplaceSrc(t, dst, e, 0);
            e->src->field_14 &= 0xfffffffc;
            e->src->set_ssa_DefNo(0);
            u->dst->prev = e->src;
            *out = t;
            return 1;
        }
        t->opcode = MapOpcode(3);
        PpAddCcDst(t);
        Tuple::ReplaceSrc(t, src, u->dst, 0);
        t->src->field_14 &= 0xfffffffc;
        t->src->set_ssa_DefNo(0);
        t->src->prev = u->dst;
        Tuple *cst = Tuple::MakeIntConst(t->type, value);
        Tuple::AppendSrc(t, cst);
        SsaAddAllUses(t);
        *out = t;
        return 1;
    }
    if (value != 0)
        return 0;
    if (PpCcLiveAtTuple(t))
        return 0;
    if (((unsigned short)src->type.bits ^ (unsigned short)dst->type.bits) & 0xfff)
        return 0;
    {
        unsigned first = ((PpReg *)src->reg)->number;
        if (value != 0 && first == (unsigned)a)
            return 0;
        SsaRemoveAllUses(t);
        t->opcode = MapOpcode(3);
        PpAddCcDst(t);
        Tuple *e = Tuple::MakeEa(0x501, t->type, 0, 0, 0, u->dst);
        Tuple *n = Tuple::MakeUnary(0x114, t->type, dst, e, Tuple::InsertBefore, t);
        n->dst->set_ssa_DefNo(SsaAddForwardEdge());
        n->dst->prev = n;
        n->field_2c = t->field_2c;
        SsaAddAllUses(n);
        Tuple::PrependSrc(t, n->dst);
        Tuple::ReplaceSrc(t, src, n->dst, 0);
        t->src->set_ssa_DefNo(0);
        *out = t;
        return 1;
    }
}




