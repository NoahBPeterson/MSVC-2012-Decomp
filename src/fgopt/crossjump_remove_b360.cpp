// build: ltcg
// FgCrossJumpRemove of fgopt.obj, reconstructed from the disassembly: merge two branch targets whose instructions are
// interchangeable. Whole-program, with the body of Tuple::Unlink in the file: only then does c2 know that Unlink leaves
// ecx alone, which the original relies on (`mov edx, ecx` after the call).
// Declarations are local: only what the function reads is declared, at the offsets the code shows.

class Tuple;

class TupleType {
public:
    unsigned bits;                                   // 0x0  base type in bits 12..16, size in 0..11
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    unsigned short Size() const { return (unsigned short)(bits & 0xfff); }
    int IsCompatibleWith(TupleType other) const;
    static bool __fastcall EquivType(const TupleType &a, const TupleType &b);
};

// A backend symbol: the offset-0 type is the one of the value, +0xc the symbol it belongs to,
// +0x10 the next of that chain, +0x18 the tuple that defines it.
struct tagSYM {
    TupleType type;                                  // 0x0
    int field_4;                                     // 0x4
    unsigned char kind;                              // 0x8
    unsigned char field_9;                           // 0x9
    unsigned char field_a;                           // 0xa
    unsigned char field_b;                           // 0xb
    tagSYM *base;                                    // 0xc
    tagSYM *next;                                    // 0x10
    int field_14;                                    // 0x14
    Tuple *definition;                               // 0x18
    int field_1c;                                    // 0x1c
    unsigned flags;                                  // 0x20
    int size;                                        // 0x24
    int offset;                                      // 0x28
    int field_2c;                                    // 0x2c
    unsigned char field_30;                          // 0x30
    unsigned char field_31;                          // 0x31
    char pad_32[2];                                  // 0x32
    void *field_34;                                  // 0x34
    int field_38;                                    // 0x38
    unsigned char field_3c;                          // 0x3c
};

class Tuple {
public:
    void *vtable;                                    // 0x0
    Tuple *next;                                     // 0x4
    int opcode;                                      // 0x8
    unsigned char kind;                              // 0xc
    unsigned char flags;                             // 0xd
    unsigned char field_e;                           // 0xe
    unsigned char condition;                         // 0xf
    TupleType type;                                  // 0x10
    int field_14;                                    // 0x14
    Tuple *prev;                                     // 0x18
    unsigned field_1c;                               // 0x1c
    unsigned short line;                             // 0x20
    unsigned short field_22;                          // 0x22
    tagSYM *sym;                                     // 0x24
    tagSYM *reg;                                     // 0x28
    union { void *indirectSym; Tuple *field_2c; };    // 0x2c
    Tuple *src;                                      // 0x30
    Tuple *dst;                                      // 0x34
    Tuple *field_38;                                 // 0x38
    int field_3c;                                    // 0x3c
    int field_40;                                    // 0x40
    int field_44;                                    // 0x44
    unsigned short field_48;                         // 0x48
    unsigned short field_4a;                         // 0x4a
    static Tuple *__fastcall FindPrevLabelOrInstrBB(Tuple *t);
    static int __fastcall HasBranchLabel(Tuple *t);
    static unsigned char __fastcall AreSameFinalLeaf(Tuple *a, Tuple *b);
    static void __fastcall RemoveBranch(Tuple *t);
    static void __fastcall Unlink(Tuple *t);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static void __fastcall InsertAfter(Tuple *where, Tuple *t);
    static void __fastcall InvertCBranch(Tuple *t);
    static void __fastcall ReplaceBranchTarget(Tuple *t, Tuple *target, int a);
};

// The branch target a branch operand keeps, packed.
#pragma pack(push, 1)
struct BranchTarget68 {
    char pad_0[0x37];
    Tuple *target;
};
struct BranchInfo68 {
    char pad_0[0x24];
    BranchTarget68 *field_24;
};
#pragma pack(pop)

extern const TupleType g_103e7370;
extern const TupleType g_103e736c;
extern const TupleType g_103e7368;

// The link puts the first thread-local variable at 0xc0 of the thread's block: the name and the offsets start there.
struct FgThread68 {
    char field_c0[0xdd08 - 0xc0];
    int field_dd08;                                  // 0xdd08
    char pad_dd0c[0x1073c - 0xdd0c];
    int pogoMode;                                    // 0x1073c
};
extern __declspec(thread) FgThread68 tls_c0;

static __forceinline Tuple *NextOf(const Tuple *t)
{
    Tuple *n = t->next;
    __assume(t != 0);
    return n;
}

// The assertion between the read and its use keeps the kind in a register.
static __forceinline unsigned char KindOf(const Tuple *t)
{
    unsigned char k = t->kind;
    __assume(t != 0);
    return k;
}

static __forceinline bool SameReg(const Tuple *a, const Tuple *b)
{
    __assume(b != 0);
    return a->reg == b->reg;
}

// One of the three vector types, or a vector class of at most 16 bytes.
static __forceinline bool IsVectorType(const TupleType &type, unsigned base)
{
    return TupleType::EquivType(type, g_103e7370) || TupleType::EquivType(type, g_103e736c)
        || TupleType::EquivType(type, g_103e7368)
        || (base == 0xc && type.Size() <= 0x10)
        || (base == 0xd && type.Size() <= 0x10)
        || (base == 0xe && type.Size() <= 0x10);
}

struct ProbeCounts {
    char field_0[0x20];
    __int64 taken;                                   // 0x20
    __int64 notTaken;                                // 0x28
};

// The body shows c2 that the call writes nothing: it reads branch->src again after it instead of saving the value.
__declspec(noinline) int __fastcall PogoBiasedBranch(Tuple *t, int bias)
{
    ProbeCounts *probe = (ProbeCounts *)t->reg;
    __int64 taken = probe->taken;
    __int64 total = taken + probe->notTaken;
    if (!total)
        return 0;
    int percent = (int)(taken * 100 / total);
    return percent >= bias || 100 - percent >= bias;
}

// Only an outline of src/interf/partialinterf.cpp: what counts here is that c2 sees a function that writes nothing.
__declspec(noinline) int __fastcall ItfPartialInterf(Tuple *a, Tuple *b)
{
    for (; a && b; a = a->src, b = b->src) {
        tagSYM *reg = a->reg;
        tagSYM *sym = a->sym;
        if (a->kind == b->kind && (reg == b->reg || sym == b->sym))
            return 1;
    }
    return 0;
}

// A second caller with another bias, as the original has: without one c2 puts the constant into the body.
int __fastcall IsBiasedAt90(Tuple *t)
{
    return PogoBiasedBranch(t, 0x5a);
}

__declspec(noinline) void Tuple::Unlink(Tuple *t)
{
    if (t->prev)
        t->prev->next = t->next;
    if (t->next)
        t->next->prev = t->prev;
    t->prev = 0;
    t->next = 0;
}

// @ 0x100b58e0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,21,23,25,26,27,28,31,30,32,34,36,37,40,41,42,43,44,45,46,47,48,52,53,54,55,56,57,58,59,60,61,71,72,73,74,75,76,77,78,79,102,70,80,81,82,83,84,85,86,87,88,97,100,98,103,104,38,39~,62,63,64,65,66,67,68,69,90,91,94,92,93,95,96,24,20,99/22,29,33,35,49,50,51,89,101; frame align pad; prio _use2$1 0; prio _otherUse$1 1; prio _def$1 2; prio _dst$1 3; prio _def2$1 4; prio _instr$1 5; prio _branch$1 6; prio _other$1 20; prio _src$1 22; reg _def$1#1 edi; reg _def2$1#1 ebx; reg _flags$1#1 ecx; reg _src$1#1 edx; reg _src$1#2 ecx; copyprop L57#3 off; copyprop L58#2 off; copyprop L66#2 off; copyprop L75#2 off; reg s1027#1 edx; reg t897#1 ecx; slot _otherDefs$1 -40; slot _otherUses$1 -40; recalcload _src$1#1 off; slot _target$1 -32; slot _dst$1 -36; slot _instr$1 -40
Tuple *__fastcall FgCrossJumpRemove(Tuple *t)
{
    int independent = 1;
    Tuple *instr = Tuple::FindPrevLabelOrInstrBB(t);
    if (!Tuple::HasBranchLabel(t))
        return 0;
    Tuple *target = ((BranchInfo68 *)t->src)->field_24->target;
    Tuple *other = Tuple::FindPrevLabelOrInstrBB(target);
    if (!instr || !other)
        return 0;
    if (instr->kind != 0xc || other->kind != 0xc)
        return 0;
    if (!instr->dst || !instr->src || !other->dst || !other->src)
        return 0;
    if (instr->dst->kind == 0xb || other->dst->kind == 0xb)
        return 0;
    if (instr->opcode == 0x51b || other->opcode == 0x51b)
        return 0;
    if (!Tuple::AreSameFinalLeaf(instr->dst, other->dst))
        return 0;
    unsigned base = instr->type.BaseType();
    if (base == 5)
        return 0;
    unsigned otherBase = other->type.BaseType();
    if (otherBase == 5)
        return 0;
    if (IsVectorType(instr->type, base))
        return 0;
    if (IsVectorType(other->type, otherBase))
        return 0;

    Tuple *dst = instr->dst;
    if (instr->dst->kind == 6 || KindOf(instr->src) == 6) {
        independent = 0;
        if (KindOf(other->dst) == 6 || KindOf(other->src) == 6)
            return 0;
    }

    Tuple *label = Tuple::FindPrevLabelOrInstrBB(other);
    if (!label || label->kind != 0x1a)
        return 0;
    if (t != Tuple::FindPrevLabelOrInstrBB(label))
        return 0;
    Tuple *branch = Tuple::FindPrevLabelOrInstrBB(instr);
    if (!branch || branch->kind != 0x11 || !branch->field_3c)
        return 0;
    if (!Tuple::HasBranchLabel(branch))
        return 0;
    if (((BranchInfo68 *)branch->src)->field_24->target != label)
        return 0;
    if (tls_c0.pogoMode == 2 && tls_c0.field_dd08) {
        if (PogoBiasedBranch(branch, 0x3c))
            return 0;
    }
    Tuple *src = branch->src;

    if (independent) {
        for (Tuple *use = src; use; use = use->next)
            for (Tuple *def = dst; def; def = def->next)
                if (ItfPartialInterf(use, def))
                    independent = 0;
    }
    if (!independent) {
        if (src) {
            Tuple *otherDefs = other->dst;
            for (; src; src = src->next)
                for (Tuple *otherDef = otherDefs; otherDef; otherDef = otherDef->next)
                    if (ItfPartialInterf(src, otherDef))
                        return 0;
        }
    }
    if (independent) {
        if (dst) {
            Tuple *otherUses = other->src;
            for (; dst; dst = dst->next)
                for (Tuple *otherUse = otherUses; otherUse; otherUse = otherUse->next)
                    if (ItfPartialInterf(dst, otherUse))
                        return 0;
        }
        Tuple::RemoveBranch(t);
        Tuple::Unlink(instr);
        Tuple::InsertBefore(branch, instr);
        Tuple::InvertCBranch(branch);
    } else {
        // `r = r op r` with a flags result that nobody defined does not read its operand.
        Tuple *flags;
        if (!(instr->opcode == 0x2b5 && dst->kind == 1 && instr->src->kind == 1
              && KindOf(NextOf(instr->src)) == 1 && SameReg(dst, instr->src)
              && SameReg(instr->src, NextOf(instr->src)))
            || ((flags = dst->next)->kind == 1 && flags->reg && flags->sym->kind == 3
                && flags->sym->definition)) {
            for (Tuple *def2 = other->dst; def2; def2 = def2->next)
                for (Tuple *use2 = instr->src; use2; use2 = use2->next)
                    if (ItfPartialInterf(def2, use2))
                        return 0;
        }
        for (Tuple *p = label->src; p; p = p->next)
            if (p != branch)
                return 0;
        Tuple::RemoveBranch(t);
        Tuple::Unlink(other);
        Tuple::InsertBefore(branch, other);
        Tuple::Unlink(instr);
        Tuple::InsertAfter(branch, instr);
    }
    Tuple::ReplaceBranchTarget(branch, target, 0);
    return target;
}
