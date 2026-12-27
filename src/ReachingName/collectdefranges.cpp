// build: ltcg
// ReachingNameAnalyzer::CollectDefRanges (ReachingName.obj): linked with SbvFreeList, which leaves ecx alone, so the
// vector it was called with is still at hand after the call.
#include "fleet/reachingname_s070.h"
#include "context.h"

struct tagSBV {
    char pad_0[0xc];
    tagSBV *next;
};
struct tagBVList {
    tagSBV *head;
    signed char pool;
};
struct SbvFreePools {
    tagSBV *first[47];
    tagSBV *last[47];
};

// The bit vector library's function (src/bitvect/storage.cpp).
__declspec(noinline) void SbvFreeList(tagBV *bvArg)
{
    tagBVList *bv = (tagBVList *)bvArg;
    if (bv->head) {
        int pool = bv->pool;
        if ((*(SbvFreePools *)tlsContext.firstFreeNode).first[pool])
            (*(SbvFreePools *)tlsContext.firstFreeNode).last[pool]->next = bv->head;
        else
            (*(SbvFreePools *)tlsContext.firstFreeNode).first[pool] = bv->head;
        for (tagSBV *node = bv->head; node; node = node->next) {
            if (!node->next) {
                (*(SbvFreePools *)tlsContext.firstFreeNode).last[pool] = node;
                break;
            }
        }
        bv->head = 0;
    }
}

// The function's blocks, first and last.
struct BlockRange {
    tagBLOCK *first;
    tagBLOCK *last;
};

static __forceinline tagBV *NewVector()
{
    tagBV *bv = BvAllocPbv((tagMEMPOOL)9);
    bv->pool_kind = 9;
    return bv;
}

static __forceinline tagSYMBOL *SymbolOf(tagFUNC *function) { __assume(function != 0); return (tagSYMBOL *)function->symbol; }

// Walk the code once in its final order and report, for every definition, the ranges in which it names its symbol.
// @ 0x101e0ee0 forced 0,1,2,31,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,32; conv ?GetGenKillSet@ReachingNameAnalyzer@ReachingName@@IAEXPAUtagBV@@0PAVTuple@@@Z dead=0
void ReachingName::ReachingNameAnalyzer::CollectDefRanges()
{
    GetMustOwnership();
    tagBV *live = NewVector();
    tagBV *gen = NewVector();
    tagBV *kill = NewVector();
    unsigned offset = 0;
    symbol = (tagSYMBOL *)field_24->symbol;
    for (unsigned i = 2; i < count; ++i)
        SbvSetBit(live, i);
    NamingStateGen(live, ((BlockRange *)field_24->blocks)->first->tuples, 0, 0);

    tagBLOCK *block = 0;
    tagSYMBOL *entered = 0;                     // the function whose code begins, until its first instruction
    tagBV *reaching = 0;                        // the definitions at the block's start, until its first instruction
    tagBV *owned = 0;
    Tuple *last = ((BlockRange *)field_24->blocks)->last->tuples_end->prev;
    for (Tuple *t = ((BlockRange *)field_24->blocks)->first->tuples->next; t != last->next; t = t->next) {
        // The empty branch and the breaks are needed for the order in which `reaching` and `entered` are reloaded on each way out.
        do {
            if (t->kind == 0x19) {
                block = (tagBLOCK *)t->field_28;
                owned = block->bv_48;
                reaching = block->bv_38;
            } else if (t->kind == 0x17) {       // supplies a function
                if (symbol != SymbolOf((tagFUNC *)t->field_28))
                    entered = SymbolOf((tagFUNC *)t->field_28);
            } else if (t->kind != 0x16) {
            } else {
                if (t->opcode != 0x59f)
                    break;
                entered = (tagSYMBOL *)Tuple::FindNext(t, 0x1a)->field_2c;      // the next label has the symbol itself
                break;
            }
        } while (0);
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        if (reaching) {
            if (entered) {
                NamingStateKill(live, block->tuples, offset);
                offset = 0;
                symbol = entered;
                NamingStateGen(reaching, block->tuples, 0, owned);
                SbvCopy(live, reaching);
                entered = 0;
            } else if (!SbvCmp(reaching, live)) {
                SbvCopy(kill, live);
                SbvMinus(kill, reaching);
                NamingStateUpdate(reaching, kill, block->tuples, offset, owned);
                SbvCopy(live, reaching);
            }
            reaching = 0;
        }
        SbvFreeList(gen);
        SbvFreeList(kill);
        for (Tuple *def = t->dst; def; def = def->next) {
            if (def->prev)
                GetGenKillSet(gen, kill, def);
        }
        SbvAnd(kill, live);
        NamingStateUpdate(gen, kill, t, offset, 0);
        SbvMinus(live, kill);
        SbvOr(live, gen);
        offset += *(unsigned char *)&t->field_24;       // the length of the instruction
    }
    NamingStateKill(live, ((BlockRange *)field_24->blocks)->last->tuples_end, offset);
    SbvFree(gen);
    SbvFree(kill);
    SbvFree(live);
}
