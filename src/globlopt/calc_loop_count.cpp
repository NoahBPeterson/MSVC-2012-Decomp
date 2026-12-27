// build: ltcg
// Works out how often a loop runs, from the comparison at its end (globlopt.obj).

enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };
struct tagBV;
struct tagFUNC;

struct tagSYM {
    unsigned char field_0[0x20];
    unsigned long key;              // 0x20
};

class TupleType {
public:
    unsigned bits;                  // bits 0 to 11: the size, 12 to 16: what kind of type it is
    unsigned Base() const { return (bits >> 12) & 0x1f; }
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned long opcode;           // 0x08
    unsigned char kind;             // 0x0c: 7 an integer constant
    unsigned char field_d[3];
    TupleType type;                 // 0x10
    unsigned char field_14[0x24 - 0x14];
    tagSYM *sym;                    // 0x24
    __int64 value;                  // 0x28: an integer constant's value
    Tuple *src;                     // 0x30
    unsigned char field_34[8];
    struct CondSetterNode *condSetters; // 0x3c: a conditional branch's

    static Tuple *FindPrevInstrBB(Tuple *t);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *UseLeaf(Tuple *t);
    static void Free(Tuple *t);
    static void SwapSrcs(Tuple *t);
    static void ReverseCBranch(Tuple *t);
    static void Remove(Tuple *t, int);
    static void RemoveBranch(Tuple *t);
};

struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    unsigned char field_4[0x20 - 4];
    Tuple *last;                    // 0x20
};
struct CondSetterNode {
    unsigned char field_0[4];
    CondSetterNode *next;           // 0x04
    unsigned char field_8[8];
    Tuple *cond;                    // 0x10
};
struct ExitList {
    tagBLOCK *block;                // 0x00
    ExitList *next;                 // 0x04
};

struct tagLOOP {
    unsigned char field_0[0x14];
    tagBLOCK *first;                // 0x14
    tagBLOCK *last;                 // 0x18
    unsigned char field_1c[8];
    ExitList *exits;                // 0x24
    Tuple *count;                   // 0x28: how often the loop runs, or none
    Tuple *compare;                 // 0x2c: the comparison that ends it
};

unsigned char LoptHasContinue(tagLOOP *loop);
unsigned char LoptIsInductionVariable(Tuple *t);
unsigned char LoptIsRegionConstant(Tuple *t);
Tuple *LoptFinishLoopCount(tagLOOP *loop, Tuple *iv, Tuple *compare, Tuple *bound, Tuple *branch, unsigned char *mayWrap);
int LoptConsistentTypes(Tuple *t);
void SbvSetBit(tagBV *bv, unsigned long bit);
void GoptDeleteFlowArc(tagBLOCK *from, tagBLOCK *to, tagFUNC *func, int);
void PogoTupCondToUncondBranch(Tuple *branch, int);

// The thread's block. The compiler's state starts 8 bytes into it.
struct ThreadState {
    unsigned char field_8[0xdd9c];
    tagBV *countedIVs;              // 0xdda4
    unsigned char field_dda8[0x1073c - 0xdda8];
    int pogoMode;                   // 0x1073c: set while a recorded profile is used
};
struct ThreadBlock {
    unsigned char field_0[8];
    ThreadState state;              // 0x08
};
__declspec(thread) ThreadBlock tls_0;

static __forceinline int IsNumber(TupleType type)
{
    int mask = (1 << type.Base()) & 0x1e;
    if (!mask)
        return 0;
    return mask;
}

// Matched in src/globlopt/looptail.cpp. It stands here too because LoptCalcLoopCount keeps the branch in a register
// afterwards: the original's compiler had seen that this function does not keep the address it is given.
__declspec(noinline) Tuple *LoptLoopTailCompare(tagBLOCK *block, Tuple **branch)
{
    Tuple *tail = Tuple::FindPrevInstrBB(block->last);
    if (tail->kind != 0x11)
        return 0;
    unsigned count = 0;
    for (CondSetterNode *p = tail->condSetters; p; p = p->next)
        count++;
    if (count != 1)
        return 0;
    Tuple *cond = tail->condSetters->cond;
    if (cond->opcode != 0x53d || !IsNumber(cond->type))
        return 0;
    *branch = tail;
    return cond;
}

// Whether the block is where the loop is left, and nowhere else.
static __forceinline int IsOnlyExit(ExitList *exit, tagBLOCK *block)
{
    int count = 0;
    if (!exit)
        return 0;
    for (; exit; exit = exit->next) {
        if (exit->block != block)
            return 0;
        count++;
    }
    if (count != 1)
        return 0;
    return 1;
}

// @ 0x1015d1e0 forced 0,1,2,3,4,5,6,7,11,12,13,14,19,20,21,22,8,24,25,26,30,15,16,17,18,9,10,27,29,23,28; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; reg loop esi; reg compare edi; reg t360 eax
unsigned char LoptCalcLoopCount(tagLOOP *loop, tagFUNC *func)
{
    unsigned char runs = 1;
    tagBLOCK *first = loop->first;
    tagBLOCK *last = loop->last;
    Tuple *branch = 0;
    Tuple *compare = 0;
    int counted = 0;
    if (IsOnlyExit(loop->exits, last) && !LoptHasContinue(loop)) {
        compare = LoptLoopTailCompare(last, &branch);
        if (compare) {
            int known = 0;
            if (LoptIsInductionVariable(compare->src) && LoptIsRegionConstant(compare->src->next)) {
                known = 1;
            } else if (LoptIsInductionVariable(compare->src->next) && LoptIsRegionConstant(compare->src)) {
                Tuple::SwapSrcs(compare);
                Tuple::ReverseCBranch(branch);
                known = 1;
            }
            if (known) {
                Tuple *iv = compare->src;
                Tuple *bound = Tuple::Copy(iv->next, MEMPOOL_DEFAULT);
                if (LoptIsRegionConstant(bound) && IsNumber(bound->type)) {
                    unsigned char mayWrap;
                    Tuple *count = LoptFinishLoopCount(loop, iv, compare, bound, branch, &mayWrap);
                    if (count) {
                        if (count->kind == 7 && (count->value == 0 || count->value == 1)) {
                            Tuple::Free(count);
                            runs = 0;
                        } else {
                            loop->count = Tuple::UseLeaf(count);
                            if (((unsigned short)iv->type.bits & 0xfff) < 8 && LoptConsistentTypes(iv) && !mayWrap) {
                                ThreadState *state = &tls_0.state;
                                __assume(state != 0);
                                SbvSetBit(state->countedIVs, iv->sym->key);
                            }
                            counted = 1;
                        }
                    }
                }
            }
        }
    }
    if (!counted)
        loop->count = 0;
    if (runs) {
        loop->compare = compare;
    } else {
        Tuple::Remove(compare, 0);
        if (tls_0.state.pogoMode)
            PogoTupCondToUncondBranch(branch, 0);
        Tuple::RemoveBranch(branch);
        GoptDeleteFlowArc(last, first, func, 0);
        loop->exits = 0;
    }
    return runs;
}
