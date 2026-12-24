// Lowering passes over loops in lur.obj.
#include "lur.h"

struct tagSEC;
enum lurClassTag { LUR_CLASS_UNKNOWN = 0 };
enum SR_Action { SR_ACTION_UNKNOWN = 0 };

int __fastcall LurInvariantDst(tagLOOP *loop, Tuple *t);
int __fastcall LurInvariantLeaf(tagLOOP *loop, Tuple *t, Tuple *a, int b);
int __fastcall LurIsInstrInLoop(tagLOOP *loop, Tuple *t);
int __fastcall LurIsLinearAddress(tagLOOP *loop, Tuple *t);
int __fastcall LurStillInLoop(tagLOOP *loop, Tuple *t);
int __fastcall LurAddressExpressionIsLinear(tagLOOP *loop, Tuple *t, __int64 *q);
Tuple *__fastcall LurDeriveReduction(Tuple *t, tagLOOP *loop, Tuple **a, Tuple **b);
void __fastcall LurPushReduction(Tuple *a, Tuple *b, Tuple *c, tagLOOP *loop);
void __fastcall LurQualifyAssign(tagLOOP *loop, Tuple *t, tagBLOCK *block);
int __fastcall LurGenerateBlockMoves(tagLOOP *loop);
int __fastcall InDPStubProcessing();
void __fastcall LurTryReplaceShiftByRotate(tagLOOP *loop, Tuple *t);
int __fastcall LurCanRenameSecondaryIV(tagSEC *sec);
int __fastcall DisamParseExpr(Tuple *t);
Tuple *__fastcall DisamFinalValue();
unsigned short __fastcall LurGetRotateOpcode(int a, int b);

// The compiler's globals are wrapped so their names match the public symbol table.
class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
char *__fastcall getmem(unsigned pool, unsigned size);
extern __declspec(thread) int tls_ef70;
extern __declspec(thread) int tls_efc4;
extern __declspec(thread) int tls_f058;

extern const unsigned long RegAttrib[];

struct tagSYM {
    char field_0[8];
    unsigned char kind;                            // 0x08
    unsigned char field_9;                         // 0x09
    unsigned char field_a;                         // 0x0a
    char field_b;
    struct SymClass { char field_0[0x10]; int field_10; } *symClass; // 0x0c
    char field_10[0x10];
    int number;                                    // 0x20
    char field_24[0x20];
    unsigned char field_44;                        // 0x44
};

// The block before `b` in the list.
static __forceinline tagBLOCK *PrevBlock(tagBLOCK *b)
{
    return *(tagBLOCK **)b;
}

// The two state bits of a definition. The assertion keeps the mask an int, which the caller compares as a byte
// (`and ecx, 3 / cmp cl, 1`).
static __forceinline unsigned char DefState(Tuple *def)
{
    int state = def->field_14 & 3;
    __assume(state < 4);
    return (unsigned char)state;
}

// @ 0x1004b070 forced 0,1,2,3,6,7,8,9,11,12,13,4,5,14,15,16/10; conv ?LurInvariantLeaf@@YIHPAUtagLOOP@@PAVTuple@@1H@Z dead=3
int __fastcall LurInvariantSrc(tagLOOP *loop, Tuple *t)
{
    unsigned char kind = t->kind;
    int bit = 1 << kind;
    if (!(bit & 0x180) && !(bit & 0x18)) {
        if (((bit & 0x60) || kind == 2) && (t->operandFlags & 0x2100))
            return 0;
        if (bit & 6) {
            if (!(kind == 1 && t->reg && t->reg->kind == kind && (RegAttrib[t->reg->number] & 4))) {
                Tuple *def = t->ud_link;
                if (def) {
                    if (DefState(def) == 1)
                        return 1;
                    return LurInvariantDst(loop, def);
                }
            }
        }
        if (!LurInvariantLeaf(loop, t, 0, 0))
            return 0;
    }
    return 1;
}

// @ 0x10088870 forced 0,9,1,2,3,10,11,4,5,6,8,7,12,13; shrinkwrap off; counts entry=1000 fill; speed off
int __fastcall LurPreferBlockMoveIntrinsics(tagLOOP *loop)
{
    tls_efc4 = 0;
    tagBLOCK *b = loop->header;
    while (b != *(tagBLOCK **)((char *)loop->latch)) {
        Tuple *p = b->field_1c->next;
        while (p != b->field_20) {
            if (p->opcode == 0x510)
                LurQualifyAssign(loop, p, b);
            p = p->next;
        }
        b = *(tagBLOCK **)b;
    }
    if (tls_efc4 && LurGenerateBlockMoves(loop))
        return 1;
    return 0;
}

// The unroll record written by LurCacheUnrollInfo. Offsets are read from its stores.
struct UnrollRecord {
    int tag;                                       // 0x0
    int threadId;                                  // 0x4
    int field_8;                                   // 0x8
    int field_c;                                   // 0xc
    int field_10;                                  // 0x10
    int field_14;                                  // 0x14
    unsigned q2;                                   // 0x18
    unsigned q3;                                   // 0x1c
    char field_20[4];                              // 0x20
    int field_24;                                  // 0x24
    int field_28;                                  // 0x28
    char field_2c[4];                              // 0x2c
    __int64 q1;                                    // 0x30
    char field_38[0x14];                           // 0x38
    Tuple *stride;                                 // 0x4c
};

// @ 0x10087170 exact
void __fastcall LurCacheUnrollInfo(tagLOOP *loop, enum lurClassTag tag, int a, int b,
                                   __int64 q1, __int64 q2, __int64 q3, int c, int d, int e)
{
    UnrollRecord *lur = (UnrollRecord *)loop->lur;
    if (!lur) {
        lur = (UnrollRecord *)getmem(0x16, 0x68);
        loop->lur = (tagLUR *)lur;
    }
    lur->field_14 = 0;
    lur->field_c = e;
    lur->field_8 = a;
    lur->field_10 = b;
    lur->q2 = (unsigned)q2;
    lur->q3 = (unsigned)q3;
    lur->field_24 = c;
    lur->field_28 = d;
    lur->q1 = q1;
    lur->tag = tag;
    lur->threadId = tls_ef70;
}

extern __declspec(thread) char tls_8[];
struct ThreadState { char field_0[0x123ec]; int field_123ec; };

// @ 0x10086940 forced 0,1,2,5,6,8,9,10,3,4~,11,7; frame align pad
void __fastcall LurReplaceShiftsByRotates(tagLOOP *loop)
{
    ThreadState *state = (ThreadState *)tls_8;
    __assume(state != 0);
    if (state->field_123ec || InDPStubProcessing())
        return;
    for (tagBLOCK *b = loop->header; b != PrevBlock(loop->latch); b = PrevBlock(b)) {
        if (((BlockNest *)b)->owner != loop)
            continue;
        Tuple *next;
        Tuple *last = b->field_20;
        for (Tuple *p = b->field_1c->next; p != last; p = next) {
            next = p->next;
            if ((p->flags & TUPLE_IS_INSTR) && p->opcode == 0x530)
                LurTryReplaceShiftByRotate(loop, p);
        }
    }
}

struct tagSEC {
    char field_0[8];
    Tuple *stride;                                 // 0x08
    char field_c[8];
    tagSEC *next;                                  // 0x14
};

static __forceinline void UnlinkStride(Tuple *t)
{
    Tuple *copy = t->next;
    if (copy->opcode == 0x510) {
        Tuple *s = copy->src;
        if (s) {
            do
                s = s->next;
            while (s);
            Tuple::Unlink(copy);
        }
    }
    Tuple::Unlink(t);
}

// @ 0x101731a0 exact
void __fastcall LurRemoveIvStride(tagLOOP *loop)
{
    for (tagSEC *sec = (tagSEC *)loop->field_44; sec; sec = sec->next) {
        if (LurCanRenameSecondaryIV(sec))
            UnlinkStride(sec->stride);
    }
    if (loop->lur) {
        Tuple *stride = ((UnrollRecord *)loop->lur)->stride;
        if (stride)
            UnlinkStride(stride);
    }
}

// A linear term of a disambiguated address.
struct DisamTerm {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    int field_24;
};
struct DisamState {
    DisamTerm sum;                                 // 0xf300
    DisamTerm terms[16];                           // 0xf328
    int termCount;                                 // 0xf5a8
};
extern __declspec(thread) DisamState tls_f300;
extern __declspec(thread) Tuple *tls_dde8;

static __forceinline void ClearTerm(DisamTerm *t)
{
    t->field_8 = 0;
    t->field_c = 0;
    t->field_0 = 0;
    t->field_10 = 0;
    t->field_18 = 0;
    t->field_1c = 0;
    t->field_20 = 0;
}

// @ 0x101b1860 forced frame align pad; reg t356 eax; hold 2 1 < 2 < 3 < 4 < 5 < 6 < 7 < 8
Tuple *__fastcall DisamLinearizedLevelZero(Tuple *, unsigned)
{
    tls_f300.termCount = 0;
    for (DisamTerm *t = tls_f300.terms; t < &tls_f300.terms[16]; ++t)
        ClearTerm(t);
    ClearTerm(&tls_f300.sum);
    if (!DisamParseExpr(tls_dde8->ud_link))
        return 0;
    return DisamFinalValue();
}

// @ 0x10088a90 forced 0,6,7,1,5,2,4,3,8,9
int __fastcall LurReductionsPresent(tagLOOP *loop)
{
    Tuple *b = 0;
    Tuple *a;
    int found = 0;
    tagBLOCK *header = loop->header;
    Tuple *p = header->field_1c->next;
    for (; p != header->field_20; p = p->next) {
        if (p->opcode == 0x529) {
            Tuple *r = LurDeriveReduction(p, loop, &a, &b);
            if (r) {
                LurPushReduction(r, a, b, loop);
                found = 1;
                if (++tls_f058 >= 0x20) {
                    found = 0;
                    break;
                }
            }
        }
    }
    return found;
}

// Whether an operand is a register or a symbol whose definitions the loop code can follow.
static __forceinline int IsTracked(Tuple *t)
{
    unsigned char kind = t->kind;
    if (!NoCodeGenPass.value) {
        if (kind == 1)
            return 1;
        if (kind == 2) {
            tagSYM *sym = t->sym;
            if (sym->symClass->field_10 == 0) {
                if (sym->kind == 3 || sym->kind == 4 || sym->kind == 5 || sym->kind == 6) {
                    if (!(sym->field_9 & 2) || !(sym->field_a & 0x80))
                        return 1;
                }
            }
        }
    } else {
        if (kind == 1)
            return 1;
        if (kind == 2 && (t->sym->field_44 & 4))
            return 1;
    }
    return 0;
}

// @ 0x101a8610 forced 0,1,14,15,16,17,18,19,21,20,2,3,4,8,9,10,5,6,7/11,12,13~
Tuple *__fastcall LurTempDefIsMoveCandidate(tagLOOP *loop, Tuple *def)
{
    Tuple *t = def->src;
    if (IsTracked(t)) {
        Tuple *link = t->ud_link;
        if (link) {
            Tuple *instr = link->ud_link;
            if (instr->opcode == 0x512) {
                Tuple *address = instr->src;
                if (address && address->kind == 6 && LurIsLinearAddress(loop, address))
                    return address;
            }
        }
    }
    return 0;
}

// LurAddressExpressionOfOperandIsLinear (0x100896a0) is in lur/addressoperand.cpp: it needs the whole-program link.

// LurInvariantDst (0x1004a570) is in lur/invariantdst.cpp (it uses the real RegAttrib word table).
