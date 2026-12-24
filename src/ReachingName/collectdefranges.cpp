// build: ltcg
// ReachingNameAnalyzer::CollectDefRanges (ReachingName.obj): linked with SbvFreeList, which leaves ecx alone, so the
// vector it was called with is still at hand after the call.
#include "fleet/reachingname_s070.h"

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
extern __declspec(thread) SbvFreePools tls_450;

// The bit vector library's function (src/bitvect/storage.cpp).
__declspec(noinline) void SbvFreeList(tagBV *bvArg)
{
    tagBVList *bv = (tagBVList *)bvArg;
    if (bv->head) {
        int pool = bv->pool;
        if (tls_450.first[pool])
            tls_450.last[pool]->next = bv->head;
        else
            tls_450.first[pool] = bv->head;
        for (tagSBV *node = bv->head; node; node = node->next) {
            if (!node->next) {
                tls_450.last[pool] = node;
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

// Kind 0x17 supplies a function. The 0x59f path gets the symbol itself
// from the next label and does not compare it with the current symbol.
static __forceinline tagSYMBOL *EnteredFunction(Tuple *t, tagSYMBOL *const &current, tagSYMBOL *entered)
{
    if (t->kind == 0x17) {
        tagFUNC *function = (tagFUNC *)t->field_28;
        tagSYMBOL *symbol = (tagSYMBOL *)function->symbol;
        if (current == symbol) {
            __assume(t != 0);   // already read above; keeps the function pointer in its own register web
            return entered;
        }
        return symbol;
    }
    if (t->kind != 0x16 || t->opcode != 0x59f)
        return entered;
    return (tagSYMBOL *)Tuple::FindNext(t, 0x1a)->field_2c;
}

// Walk the code once in its final order and report, for every definition, the ranges in which it names its symbol.
// @ 0x101e0ee0 open 98% layout: with GetGenKillSet dead=0, _function$1 ecx and block 31 after 2, only two short branches differ: which unchanged-symbol edge reloads entered first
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
        if (t->kind == 0x19) {
            block = (tagBLOCK *)t->field_28;
            owned = block->bv_48;
            reaching = block->bv_38;
        } else {
            entered = EnteredFunction(t, symbol, entered);
        }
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
