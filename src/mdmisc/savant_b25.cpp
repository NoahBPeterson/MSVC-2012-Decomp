// mdmisc.obj and lur.obj: XMM retype-fault avoidance, MSIL instruction optimisation and loop conversion hoisting.
#include "tuple.h"

// The back-end symbol, as far as these functions read it.
struct tagSYM {
    char pad_0[8];
    unsigned char field_8;          // 8
    char pad_9;
    unsigned char field_a;          // a
    char pad_b;
    tagSYM *field_c;                // c
    TupleType type;                 // 10
    char pad_14[4];
    void *field_18;                 // 18
    char pad_1c[4];
    unsigned long field_20;         // 20
    char pad_24[4];
    tagSYM *field_28;               // 28
};

// The view of a function the lowering passes walk.
struct MdFuncInner { char pad[0x1c]; Tuple *first; };
struct MdFuncWrap { MdFuncInner *body; };
struct tagFUNC { char pad[8]; MdFuncWrap *field_8; };

extern TupleType g_103fa818;
extern TupleType g_103fa820;

tagSYM *__fastcall MscGetCorrespondingXMMRegister(tagSYM *sym, int n);

// A field read by value through an asserted pointer: c2 then keeps every read where it stands.
static __forceinline unsigned long NumberOf(tagSYM *reg)
{
    __assume(reg != 0);
    return reg->field_20;
}

static __forceinline tagSYM *RegOf(Tuple *t)
{
    __assume(t != 0);
    return t->reg;
}

static __forceinline tagSYM *FullRegOf(tagSYM *reg)
{
    __assume(reg != 0);
    return reg->field_c;
}

static __forceinline unsigned short SizeOf(Tuple *t)
{
    return (unsigned short)t->type.bits & 0xfff;
}

static __forceinline int IsXmm(Tuple *t)
{
    return (NumberOf(RegOf(t)) <= 0x7f && NumberOf(RegOf(t)) >= 0x70) ||
           (NumberOf(RegOf(t)) >= 0x90 && NumberOf(RegOf(t)) <= 0x15f);
}

// A scalar load: the instruction in front that last wrote part of the same register as another type is told apart from it
// by an xorps of the whole register.
static __forceinline void ClearBeforeLoad(Tuple *t)
{
    Tuple *dst = t->dst;
    if (dst->kind != 1 || (dst->type.bits & 0x1f000) != 0x5000)
        return;
    tagSYM *reg = dst->reg;
    for (Tuple *p = t->prev; p; p = p->prev) {
        unsigned char kind = p->kind;
        if (kind == 0x19 || kind == 0x1a)
            return;
        if (!(p->flags & 1))
            continue;
        int pass = 0;
        for (Tuple *leaf = p->src; leaf || (!pass++ && (leaf = p->dst)); leaf = leaf->next) {
            if (leaf->kind != 1 || FullRegOf(RegOf(leaf)) != FullRegOf(reg))
                continue;
            if (NumberOf(RegOf(leaf)) == NumberOf(reg) || leaf->type.bits == g_103fa818.bits)
                return;
            Tuple *full = Tuple::MakePhysReg(FullRegOf(reg)->field_20, g_103fa818);
            Tuple::MakeBinary(0x2b7, g_103fa818, full, full, full, Tuple::InsertBefore, t);
            return;
        }
    }
}

// The instructions whose source is read as a scalar float or double. The comparisons stand in the order of the original,
// which tests 0x62 ahead of its smaller neighbours; a switch over the same values tests it after them.
static __forceinline int ReadsScalar(Tuple *t, unsigned long opcode)
{
    return opcode <= 0x295
        ? opcode >= 0x294 ||
          (opcode >= 0x5a && (opcode == 0x62 || opcode <= 0x5b || opcode == 0x5e ||
                              (opcode != 0x67 ? opcode == 0x201 || opcode == 0x218 : (ClearBeforeLoad(t), 0))))
        : opcode > 0x3cd ? opcode == 0x3d3 || opcode - 0x3d7 <= 1
        : opcode == 0x3cd || (opcode >= 0x2f3 && (opcode <= 0x2f4 || opcode == 0x2f7 || opcode == 0x2fb));
}

// @ 0x1018b290 forced 0,50,1,2,3,4,5,6,7,8,9,38,49,29,30,31,32,39,40,41,43,44,45,46,47,48,33,34,51,10,11,12,24,25,13,14,15,16,17,20,21,26,27,22,23/18,19,28,35,36,37,42~
void __fastcall MdmAvoidRetypeFaults(tagFUNC *func)
{
    Tuple *t = func->field_8->body->first;
    for (;;) {
        if (!t)
            return;
        if (ReadsScalar(t, t->opcode)) {
            Tuple *src = t->src;
            if ((t->type.bits & 0x1f000) == 0x5000 && src->kind == 1 && IsXmm(src) && SizeOf(src) < 0x10)
                Tuple::ReplaceSrc(t, t->src,
                    Tuple::MakePhysReg(MscGetCorrespondingXMMRegister(RegOf(src), 0)->field_20,
                                       SizeOf(src) == 8 ? g_103fa820 : g_103fa818));
        }
        t = t->next;
    }
}

// ---- lur.obj ----

// A back-end symbol, as lur.obj's loop code reads it.
struct LurSym {
    char pad_0[8];
    unsigned char field_8;          // 8
    char pad_9;
    unsigned char field_a;          // a
    char pad_b[0xd];
    void *field_18;                 // 18
    char pad_1c[4];
    unsigned long field_20;         // 20
};

// A basic block: the links of the loop's block chain and its tuple list.
struct tagBLOCK {
    tagBLOCK *field_0;              // 0
    tagBLOCK *next;                 // 4
    char pad_8[0x14];
    Tuple *field_1c;                // 1c
    Tuple *field_20;                // 20
};

struct tagLOOP {
    char pad_0[0x10];
    tagBLOCK *field_10;             // 10
    tagBLOCK *header;               // 14
    tagBLOCK *latch;                // 18
    char pad_1c[0x24];
    int field_40;                   // 40
    char pad_44[8];
    unsigned char flags_4c;         // 4c
};

extern int RegAttrib[];

void __fastcall LurHoistAddr(tagLOOP *, Tuple *, int);
int __fastcall LurInvariantTree(tagLOOP *, Tuple *, int);
Tuple *__fastcall LurFindInIvHash(Tuple *, tagBLOCK *, int, int);
void __fastcall LurHoistOpconvertForOpcmp(tagLOOP *, Tuple *, Tuple *);
void __fastcall LurTryWidenComparison(tagLOOP *, Tuple *);
void __fastcall LurSetIvHashVisited(int);
void __fastcall LurClearVisited(tagLOOP *);


