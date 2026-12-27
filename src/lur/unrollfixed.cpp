// build: ltcg
// Unroll a do loop by a fixed amount (lur.obj): the body is copied `amount - 1` times before the loop's test,
// the induction variables of each copy are renamed, and the variables are advanced once at the bottom.
//
// Some callees stand in this file under their own names because the link used what it knew of them: which arguments
// they do not read (the original pushes whatever is in ecx there), which registers they leave alone, and that
// LurPeelBody only stores through its third parameter.
#include "accessors.h"
#include "context.h"

CHECKED_READ(prev)
CHECKED_READ(last)

struct tagSYM;
struct tagFUNC;
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    int field_1c;
    unsigned short line;
    unsigned short field_22;
    tagSYM *sym;
    __int64 value;                                   // 0x28: of an integer constant
    Tuple *src;
    Tuple *dst;
    char field_38[0x10];
    unsigned short intrinNum;                        // 0x48

    static Tuple *FindNextInstr(Tuple *t);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *CopyUniqueList(Tuple *t, tagMEMPOOL pool);
    static Tuple *Unlink(Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                void (*insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src,
                            void (*insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeBranch(unsigned long opcode, unsigned char condition, Tuple *label, Tuple *test, Tuple *setter,
                             void (*insert)(Tuple *, Tuple *), Tuple *where);
};

enum { TUPLE_IS_INSTR = 1 };                         // Tuple::flags
enum { KIND_BRANCH = 0x11, KIND_INTRINSIC = 0x12 };  // Tuple::kind
enum { OP_ASSIGN = 0x510, OP_ADD = 0x52c, OP_JUMP = 0x547, INTRIN_PREFETCH = 0x20b };

struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;                                    // 0x1c
    Tuple *last;                                     // 0x20
};

struct tagSEC;
struct tagLUR;

struct tagLOOP {
    tagLOOP *next;
    char pad_4[0x10];
    tagBLOCK *header;                                // 0x14
    tagBLOCK *latch;                                 // 0x18
    char pad_1c[0x24];
    tagLUR *lur;                                     // 0x40
    tagSEC *secondaryIvs;                            // 0x44
};

// The loop unroller's record of the loop, as far as this function reads it.
struct tagLUR {
    char pad_0[0x44];
    Tuple *stride;                             // 0x44
    Tuple *iv;                                       // 0x48
};

// A secondary induction variable.
struct tagSEC {
    Tuple *iv;                                       // 0x0
    Tuple *stride;                             // 0x4
    char pad_8[4];
    int field_c;                                     // 0xc
    int field_10;                                    // 0x10
    tagSEC *next;                                    // 0x14
};

#pragma pack(push, 1)
struct LabelSymbol {
    char pad_0[0x37];
    Tuple *target;                                   // 0x37
};
#pragma pack(pop)

Tuple *__fastcall LurDeriveExitLabel(tagLOOP *loop);
void __fastcall PogoLurUnrollFixed(tagLOOP *loop, int count, Tuple *unused);
void __fastcall LurRemoveIvStride(tagLOOP *loop);
void __fastcall LurRenameResetReductionRenaming();
void __fastcall LoptScratchClear();
Tuple *__fastcall LurPeelBody(tagLOOP *loop, Tuple *last, Tuple **copyEnd, Tuple *unused, int unused2);
void __fastcall LurTieDupToOriginal(Tuple *dup, Tuple *orig);
int __fastcall LurMultipleExits(tagLOOP *loop);
int __fastcall LurEarlyExit(tagLOOP *loop, Tuple *t);
void __fastcall LurGenFinalValueCode(tagLOOP *loop, Tuple *branch, Tuple *exitLabel, Tuple *iv, int copies);
void __fastcall LurRenameIvs(tagLOOP *loop, Tuple *copy, int number);
Tuple *__fastcall LurRenameReductions(tagLOOP *loop, Tuple *copy, int unused);
void __fastcall LurModifyInterf(tagLOOP *loop, Tuple *copy, Tuple *baseline);
void __fastcall LurRemoveExtraPrefetches(tagLOOP *loop, Tuple *copy, int number, int unused);
int __fastcall LurCanRenameSecondaryIV(tagSEC *sec);
void __fastcall LurFinalReductionCode(tagLOOP *loop, Tuple *t);
void __fastcall LurInitialReductionCode(tagLOOP *loop);

Tuple *__fastcall LurDeriveBottomOfCopy(Tuple *copy);
Tuple *__fastcall LurRenameReductionInstrs(Tuple *a, Tuple *b);
void __fastcall PogoPlaceLoopScaleProbes(tagLOOP *loop);
void __fastcall SduRemoveTree(Tuple *t);

// As in search.cpp.
__declspec(noinline) Tuple *Tuple::FindNextInstr(Tuple *t)
{
    for (t = t->next; t; t = t->next)
        if (t->flags & TUPLE_IS_INSTR)
            return t;
    return 0;
}

// As in small.cpp.
__declspec(noinline) int LurCanRenameSecondaryIV(tagSEC *sec)
{
    if (sec->field_c || sec->field_10)
        return 1;
    return 0;
}

// As in renaming.cpp.
__declspec(noinline) void LurRenameResetReductionRenaming()
{
    tlsContext.renamedCount = 0;
    int *dst = tlsContext.tls_f05c;
    for (int i = 0; i < 0x20; ++i)
        dst[i] = 0;
}

// As in peel_t114.cpp.
__declspec(noinline) Tuple *LurPeelBody(tagLOOP *loop, Tuple *t, Tuple **out, Tuple *, int)
{
    Tuple *first = loop->header->first->next;
    if (first != t) {
        Tuple::Unlink(first);
        Tuple *saved = t->next;
        t->next = 0;
        Tuple *copy = Tuple::CopyUniqueList(loop->header->first, MEMPOOL_DEFAULT);
        t->next = saved;
        Tuple::InsertAfter(loop->header->first, first);
        *out = LurDeriveBottomOfCopy(copy);
        return copy;
    }
    first->next = 0;
    *out = first;
    return first;
}

// Stand-ins: they leave unread the same parameters as the real functions.
__declspec(noinline) Tuple *LurRenameReductions(tagLOOP *loop, Tuple *copy, int)
{
    Tuple *result = 0;
    for (tagLOOP *l = loop; l; l = l->next)
        result = LurRenameReductionInstrs(copy, l->header->first);
    return result;
}

__declspec(noinline) void LurRemoveExtraPrefetches(tagLOOP *, Tuple *copy, int number, int)
{
    if (!number || !copy)
        return;
    for (Tuple *t = copy; t; ) {
        Tuple *next = t->next;
        if (t->kind == KIND_INTRINSIC && t->intrinNum == INTRIN_PREFETCH)
            SduRemoveTree(t);
        t = next;
    }
}

__declspec(noinline) void PogoLurUnrollFixed(tagLOOP *loop, int count, Tuple *)
{
    if (count)
        PogoPlaceLoopScaleProbes(loop);
    else
        SduRemoveTree(loop->header->first->next);
}

static __forceinline void setSourceLine(Tuple *t, unsigned line)
{
    __assume(line <= 0xffff);
    t->line = (unsigned short)line;
}

// Append `iv = iv + count * stride` after `after`; returns the store.
static __forceinline Tuple *advanceIv(Tuple *iv, int count, __int64 stride, Tuple *after)
{
    Tuple *step = Tuple::MakeTmpBinary(OP_ADD, iv->type, Tuple::Copy(iv, MEMPOOL_DEFAULT),
                                       Tuple::MakeIntConst(iv->type, count * stride), Tuple::InsertAfter, after);
    setSourceLine(step, after->line);
    Tuple *value = step->dst;
    Tuple *store = Tuple::MakeUnary(OP_ASSIGN, value->type, Tuple::Copy(iv, MEMPOOL_DEFAULT), value,
                                    Tuple::InsertAfter, step);
    setSourceLine(store, step->line);
    return store;
}

// What is passed for an argument that the callee does not read is a guess.
// @ 0x10173b60 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,40,31,32,33,34,35,36,37,30,38,39,41,42,43; speed off; counts entry=1000 fill L3#1=1/0 L5#1=1/9 L18#1=1/9 L22#1=1/9 L24#1=1/9 L26#1=9/1 L27#1=1/9 L33#1=9/1 L45#1=1/9 L49#1=1/9 L61#1=1/9 L61#2=9/1 L68#1=1/9 L69#1=9/1 L69#2=9/1 L73#1=1/0; frame align pad
void __fastcall LurUnrollDoFixedAmount(tagLOOP *loop, int amount, int reductions)
{
    Tuple *exitLabel = LurDeriveExitLabel(loop);
    if (tlsContext.profileMode == 2)
        PogoLurUnrollFixed(loop, amount, 0);
    if (tlsContext.renameIvs)
        LurRemoveIvStride(loop);

    // The loop's last two tuples (its test and branch) are taken off the end and put back after the copies.
    Tuple *branch = loop->latch->last->prev;
    Tuple *test = branch->prev;
    Tuple *end = branch->next;
    Tuple *tail = test->prev;
    Tuple *originalEnd = Read_prev(Read_prev(Read_prev(Read_last(loop->latch))));

    if (reductions)
        LurRenameResetReductionRenaming();

    for (int i = 0; i < amount - 1; ++i) {
        LoptScratchClear();
        Tuple *copyEnd;
        Tuple *copy = LurPeelBody(loop, originalEnd, &copyEnd, originalEnd, i);
        if (tlsContext.renameIvs) {
            LurTieDupToOriginal(Tuple::FindNextInstr(copy), Tuple::FindNextInstr(loop->header->first));
            if (tlsContext.tls_efb0) {
                Tuple *iv = loop->lur->iv;
                if (LurMultipleExits(loop)) {
                    for (Tuple *t = copy; t; t = t->next)
                        if (t->kind == KIND_BRANCH && LurEarlyExit(loop, t))
                            LurGenFinalValueCode(loop, t, exitLabel, iv, i + 1);
                }
            }
            LurRenameIvs(loop, copy, i + 1);
            if (reductions)
                LurRenameReductions(loop, copy, i);
            LurModifyInterf(loop, copy, 0);
            LurRemoveExtraPrefetches(loop, copy, i + 1, i);
        }
        tail->next = copy;
        copy->prev = tail;
        tail = copyEnd;
        end->prev = tail;
        tail->next = end;
    }

    if (tlsContext.renameIvs) {
        tagLUR *info = loop->lur;
        Tuple *iv = info->iv;
        tail = advanceIv(iv, amount, info->stride->value, tail);
        for (tagSEC *sec = loop->secondaryIvs; sec; sec = sec->next) {
            if (LurCanRenameSecondaryIV(sec))
                tail = advanceIv(sec->iv, amount, sec->stride->value, tail);
        }
    }

    Tuple::InsertBefore(end, branch);
    Tuple::InsertBefore(branch, test);
    if (reductions) {
        LurFinalReductionCode(loop, branch);
        LurInitialReductionCode(loop);
    }
    if (tlsContext.renameIvs && LurMultipleExits(loop))
        Tuple::MakeBranch(OP_JUMP, 0, exitLabel, 0, 0, Tuple::InsertAfter, branch);

    // Give the original body its final-value code on the early exits, as if it were the whole list.
    Tuple *saved = originalEnd->next;
    originalEnd->next = 0;
    LurRenameIvs(loop, loop->header->first, 0);
    for (Tuple *t = loop->header->first; t; t = t->next)
        if (t->kind == KIND_BRANCH && ((LabelSymbol *)t->src->sym)->target == exitLabel)
            LurGenFinalValueCode(loop, t, exitLabel, loop->lur->iv, 0);
    originalEnd->next = saved;

    if (tlsContext.profileMode == 2)
        PogoLurUnrollFixed(loop, 0, 0);
}
