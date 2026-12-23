// Strength reduction: every expression of the loop that is linear in an induction variable becomes a variable of its
// own, stepped next to it, and the expression a copy of that variable. New variables can give new candidates, so the
// whole thing is repeated, at most 32 times.
#include "accessors.h"

enum tagMEMPOOL { POOL_LOPT = 9 };

struct tagSYM;

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    int field_c;
    TupleType type;                 // 0x10
    int field_14;
    Tuple *prev;                    // 0x18
    int field_1c;
    unsigned short line;            // 0x20
    unsigned short field_22;
    tagSYM *sym;                    // 0x24
    tagSYM *reg;
    tagSYM *indirectSym;            // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34

    static Tuple *FindNextInstr(Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void Free(Tuple *t);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
};

struct tagGOPTLIST;
struct tagLOOP;

struct tagBV {
    void *head;
    unsigned char pool;
};

#pragma pack(push, 4)
struct tagSBVNEXTPOS {
    void *node;
    unsigned __int64 bits;
};
#pragma pack(pop)

struct tagSYM {
    char field_0[0x20];
    unsigned key;                   // 0x20
    char field_24[0x38];
    void *uses;                     // 0x5c
    tagGOPTLIST *increments;        // 0x60
};

struct tagBLOCK {
    tagBLOCK *next;
    char field_4[0x18];
    Tuple *first;                   // 0x1c
    Tuple *last;                    // 0x20
};

struct tagLOOP {
    char field_0[0xc];
    tagBLOCK *header;               // 0x0c
    tagBLOCK *preheader;            // 0x10
    tagBLOCK *firstBlock;           // 0x14
};

struct tagFUNC {
    char field_0[0x48];
    int firstLine;                  // 0x48
};

extern __declspec(thread) int tls_dcb0;        // the current line
extern __declspec(thread) int tls_dcbc;        // the same, counted from the function's first line
extern __declspec(thread) tagBV *tls_dd8c;     // the induction variables
extern __declspec(thread) tagBV *tls_dd90;     // irregular ones
extern __declspec(thread) tagBV *tls_dda8;
extern __declspec(thread) tagBV *tls_ddb0;
extern __declspec(thread) tagBV *tls_de1c;
// What the last search for candidates found (LoptFindCandidates).
struct IVState {
    tagGOPTLIST *lists[4];
    int first;
    int last;
};
extern __declspec(thread) IVState tls_ddc0;
extern __declspec(thread) Tuple *tls_de54;     // where new initialisations go

tagBV *BvAllocPbv(tagMEMPOOL pool);
void SbvFree(tagBV *bv);
void SbvFreeList(tagBV *bv);
void SbvOr(tagBV *to, tagBV *from);
void SbvSetBit(tagBV *bv, unsigned long bit);
void SbvClrBit(tagBV *bv, unsigned long bit);
unsigned char SbvTestBit(tagBV *bv, unsigned long bit);
unsigned char SbvTestAndSetBit(tagBV *bv, unsigned long bit);
unsigned long SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
tagSYM *SymKeyToSym(unsigned long key);
tagGOPTLIST *GoptListPush(tagGOPTLIST *list, void *item);
void GoptRehashLexicalHelper(Tuple *t, unsigned char, unsigned char, unsigned char, unsigned char);
void GdfAvailableExpressions(tagBLOCK *from, tagBLOCK *to);

unsigned char LoptMarkHoistableConverts(tagLOOP *loop);
void LoptClearHoistableConverts(tagLOOP *loop);
tagGOPTLIST *LoptFindCandidates(tagLOOP *loop, int strengthReduce);
Tuple *LoptGetCandidate();
unsigned char LoptCanWidenInductionVariable(Tuple *t);
int LoptIsIrregularIV(tagSYM *sym);
unsigned char LoptIsInductionVariableSym(tagSYM *sym);
Tuple *LoptMakeIVorRC(TupleType type, unsigned long opcode, Tuple *a, Tuple *b);
void LoptDeleteExpression(Tuple *t);
void LoptPurgeDeleteList();
void LoptInsertIVUpdates(tagFUNC *func, unsigned short line);
tagBLOCK *LoptGetLastBlock(tagLOOP *loop);
void LoptOptimizeBlocks(tagLOOP *loop, tagFUNC *func, int);
void LoptDeadStores(tagLOOP *loop, int);
void LoptUpdateLoopAltered(tagLOOP *loop);
int LoptFindInductionVariables(tagLOOP *loop);
void LoptCalcDefUse(tagLOOP *loop);
int LoptCheckEquivClassVars(tagLOOP *loop);

enum { OP_ASSIGN = 0x510, OP_CONVERT = 0x514, MAX_PASSES = 0x20 };

CHECKED_READ(line)

static __forceinline tagBV *SbvCreate(tagMEMPOOL pool)
{
    tagBV *bv = BvAllocPbv(pool);
    bv->pool = pool;
    return bv;
}

static __forceinline void ResetIVState()
{
    tls_ddc0.lists[0] = 0;
    tls_ddc0.lists[1] = 0;
    tls_ddc0.lists[2] = 0;
    tls_ddc0.lists[3] = 0;
    tls_ddc0.first = -1;
    tls_ddc0.last = -1;
}

static __forceinline void SetCurrentLine(tagFUNC *func, Tuple *t)
{
    tls_dcbc = Read_line(t);
    if (Read_line(t))
        tls_dcb0 = Read_line(t) + func->firstLine;
}

// @ 0x1015e900 forced 0,2,3,4,5,6,15,23,16,17,18,20,24,25,26,27,7,9,10,12,13,14,11,1,22~,21,28,29,19,8; speed off; counts entry=1000 bi@65.0=0:0:0 fill; spill _next$1; reg t591 eax; reg _t$1#3 eax; order 0 19 < 18
void LoptStrengthReduce(tagLOOP *loop, tagFUNC *func, unsigned char optimizeFirst)
{
    tagBV *fresh = SbvCreate(POOL_LOPT);
    tagBV *made = SbvCreate(POOL_LOPT);
    tls_de54 = loop->preheader->last;
    int line = Tuple::FindNextInstr(loop->header->first)->line;

    if (optimizeFirst) {
        LoptOptimizeBlocks(loop, func, 0);
        LoptDeadStores(loop, 0);
        LoptUpdateLoopAltered(loop);
        LoptFindInductionVariables(loop);
        LoptCalcDefUse(loop);
        LoptCheckEquivClassVars(loop);
    }
    LoptMarkHoistableConverts(loop);

    for (int pass = 0; pass < MAX_PASSES; ++pass) {
        ResetIVState();
        if (!LoptFindCandidates(loop, 1))
            break;

        for (;;) {
            Tuple *t = LoptGetCandidate();
            if (!t)
                break;
            if (t->opcode == OP_CONVERT && !LoptCanWidenInductionVariable(t->src))
                continue;
            SetCurrentLine(func, t);
            tagSYM *sym = t->src->sym;
            if (LoptIsIrregularIV(sym))
                SbvSetBit(tls_dd90, sym->key);

            TupleType type = t->type;
            Tuple *iv = LoptMakeIVorRC(type, t->opcode, t->src, t->src->next);
            tagSYM *ivSym = iv->sym;
            unsigned key = ivSym->key;
            if (SbvTestBit(made, key)) {
                Tuple::Free(iv);
                continue;
            }
            SbvSetBit(fresh, key);

            tagSYM *dstSym = t->dst->sym;
            Tuple *copy = Tuple::MakeUnary(OP_ASSIGN, type, t->dst, iv, Tuple::InsertAfter, t);
            GoptRehashLexicalHelper(copy, 0, 0, 0, 0);
            if (LoptIsInductionVariableSym(ivSym))
                ivSym->increments = GoptListPush(ivSym->increments, copy);
            if (SbvTestBit(tls_de1c, dstSym->key) && !SbvTestAndSetBit(tls_dda8, dstSym->key))
                SbvSetBit(tls_ddb0, copy->indirectSym->key);
            LoptDeleteExpression(t);
        }

        SbvOr(made, fresh);
        SbvFreeList(fresh);
        LoptInsertIVUpdates(func, line);
        LoptPurgeDeleteList();
        tagBLOCK *start = loop->preheader;
        if (!start)
            start = loop->firstBlock;
        GdfAvailableExpressions(start, LoptGetLastBlock(loop));
        LoptOptimizeBlocks(loop, func, 0);
        LoptDeadStores(loop, 0);
        LoptCalcDefUse(loop);

        // Forget the induction variables that nothing uses any more.
        tagSBVNEXTPOS pos;
        unsigned long next;
        for (unsigned long bit = SbvNextEx(tls_dd8c, &pos); bit != ~0UL; bit = next) {
            next = SbvNextEx(0, &pos);
            tagSYM *unused = SymKeyToSym(bit);
            if (!unused->uses) {
                unused->increments = 0;
                SbvClrBit(tls_dd8c, unused->key);
            }
        }
        LoptFindInductionVariables(loop);
        LoptCalcDefUse(loop);
    }

    LoptClearHoistableConverts(loop);
    ResetIVState();
    SbvFree(fresh);
    SbvFree(made);
}
