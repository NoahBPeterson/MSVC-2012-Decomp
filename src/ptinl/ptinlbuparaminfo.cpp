// Counts how often the inlined part of a function uses its parameters and records what the outlined call must pass.
#include "context.h"
enum tagMEMPOOL { POOL_9 = 9, POOL_12 = 0x12 };
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    int Base() const { return bits >> 12 & 0x1f; }
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    int line;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static Tuple *FindNext(Tuple *, unsigned char);
};
struct tagSYM {
    TupleType type;
    tagSYMBOL *symbol;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_a;
    unsigned char field_b;
    tagSYM *first;
    tagSYM *next;
    int field_14;
    Tuple *def;
    int field_1c;
    unsigned long number;
    int size;
    int offset;
    int field_2c;
    unsigned char align;
    unsigned char field_31[3];
    tagSYM *replacement;
};
struct tagARC;
struct tagBV {
    struct tagSBV *head;
    unsigned char pool;
};
struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    tagARC *preds;
    tagARC *succs;
    int field_10;
    int field_14;
    unsigned flags;
    Tuple *first;
    Tuple *last;
    int field_24;
    int field_28;
    tagBV *inlined;                 // 0x2c
    tagBV *upward;                  // 0x30
    tagBV *kills;                   // 0x34
    int field_38;
    tagBV *reaching;                // 0x3c
    tagBV *addressed;               // 0x40
    tagBV *escaped;                 // 0x44
    tagBV *live;                    // 0x48
    char field_4c[0x5c];
    tagBV *dominators;              // 0xa8
    char field_ac[0xc];
    unsigned long number;           // 0xb8
    char field_bc[0x14];
    __int64 frequency;              // 0xd0
};
struct tagARC {
    tagARC *next;
    tagARC *nextPred;
    tagBLOCK *from;
    tagBLOCK *to;
};
struct tagGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    tagSYMBOL *symbol;
    tagSYMBOL *hidden;
    tagGRAPH *graph;
    char field_c[0xd8];
    unsigned flags;                 // 0xe4
    unsigned flags2;                // 0xe8
};
struct tagSBVNEXTPOS {
    int field_0;
    int field_4;
    int field_8;
};
#pragma pack(push, 1)
// What partial inlining knows of a function.
struct PARTIALINFO {
    tagBV *params;
    int *counts;
    int cost;
    int field_c;
    __int64 calls;
    __int64 benefit;
};
struct tagCALLGRAPHEDGE {
    tagCALLGRAPHEDGE *next;
    int field_4;
    int field_8;
    struct tagCALLGRAPHNODE *callee;
    int field_10;
    unsigned char flags;
};
struct tagCALLGRAPHNODE {
    char field_0[0xc];
    tagCALLGRAPHEDGE *edges;
    char field_10[0x40];
    char bottomUp[0x4a];
    PARTIALINFO *partial;           // 0x9a
    char field_9e[0x51];
    unsigned char field_ef;
};
struct tagSYMBOL {
    char field_0[0x3b];
    unsigned bits;                  // 0x3b
    unsigned char restricted : 1;   // 0x3f
    char field_40[0x18];
    tagCALLGRAPHNODE *node;         // 0x58
    char field_5c[0x32];
    int size;                       // 0x8e
};
#pragma pack(pop)

static __forceinline CContext *State()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state;
}
tagBV *BvAllocPbv(tagMEMPOOL pool);
void SbvFree(tagBV *bv);
static __forceinline tagBV *NewSet(tagMEMPOOL pool)
{
    tagBV *set = BvAllocPbv(pool);
    set->pool = (unsigned char)pool;
    return set;
}
struct tagBLOCKLIST {
    tagBLOCK *block;
    tagBLOCKLIST *next;
};
extern "C" void *__cdecl memset(void *, int, unsigned);
#pragma function(memset)
char *getmem(unsigned pool, unsigned size);
tagSYM *SSGetBESym(tagSYMBOL *symbol);
tagSYM *SymKeyToSym(unsigned long key);
void SbvSetBit(tagBV *bv, unsigned long bit);
unsigned long SbvCount(tagBV *bv);
unsigned long SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
unsigned char FbvTestBit(tagBV *bv, unsigned long bit);
void PtInlProcessInlBlockForBenefit(tagBLOCK *block, tagBV *params, tagBV *used, Tuple *entry, int *const counts);
unsigned PtInlProcessRmdrBlockForBenefit(tagBLOCK *block, tagBV *passed, tagBV *params, tagBV *used);
// @ 0x10180510 forced 0,2,3,1,4,5,7,8,16,9,10,11,12,13,15,17,19,20,22,23,25,26,27,30,31,28,29,24,32,33,34,35,36,37,39,40,41,42,38,21,14/6,18
void PtInlBUParamInfo(tagFUNC *func, tagBLOCKLIST *remainder, tagBV *passed, tagBV *used)
{
    tagBLOCK *from = 0;
    for (tagBLOCK *b = func->graph->first; b; b = b->next)
        if (b->flags & 1)
            b->flags &= ~4;
    for (tagARC *arc = remainder->block->preds; arc; arc = arc->nextPred) {
        from = arc->from;
        if (from->flags & 1)
            break;
    }
    tagBV *params = NewSet(POOL_9);
    int count = 0;
    Tuple *entry = Tuple::FindNext(func->graph->first->first, 0x17);
    for (Tuple *leaf = (Tuple *)entry->field_2c; leaf; leaf = leaf->next) {
        tagSYM *sym = leaf->sym->first;
        if (sym->type.Base() == 6 || sym->type.Base() == 7)
            SbvSetBit(used, sym->number);
        else {
            do {
                SbvSetBit(params, sym->number);
                sym = sym->next;
            } while (sym);
        }
        count++;
    }
    if (func->hidden) {
        SbvSetBit(params, SSGetBESym(func->hidden)->number);
        count++;
    }
    int *counts;
    if (count > 0) {
        unsigned bytes = count * sizeof(int);
        counts = (int *)getmem(0x12, bytes);
        memset(counts, 0, bytes);
    } else
        counts = 0;
    PtInlProcessInlBlockForBenefit(from, params, used, entry, counts);
    func->symbol->node->partial->counts = counts;
    int cost = 0;
    for (tagBLOCK *b = func->graph->first->next; (params->head || used->head) && b != func->graph->last; b = b->next) {
        for (tagBLOCKLIST *item = remainder; item; item = item->next) {
            if (FbvTestBit(b->dominators, item->block->number)) {
                cost += PtInlProcessRmdrBlockForBenefit(b, passed, params, used);
                break;
            }
        }
    }
    CContext *state = State();
    tagCALLGRAPHNODE *node = func->symbol->node;
    node->partial->cost = cost + 1 + SbvCount(passed) * state->tls_eb34;
    tagBV *numbers = NewSet(POOL_12);
    tagSBVNEXTPOS pos;
    for (unsigned long key = SbvNextEx(passed, &pos); key != -1; key = SbvNextEx(0, &pos)) {
        tagSYM *sym = SymKeyToSym(key);
        if (sym->kind == 5) {
            int number = 0;
            for (Tuple *leaf = (Tuple *)entry->field_2c; leaf; leaf = leaf->next) {
                if (leaf->sym->first == sym->first)
                    break;
                number++;
            }
            SbvSetBit(numbers, number);
        }
    }
    func->symbol->node->partial->params = numbers;
    SbvFree(params);
}
