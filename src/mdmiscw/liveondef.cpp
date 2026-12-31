// build: ltcg /Ob1
// Live sets at managed variable definitions.
#include "block.h"
#include "symbol.h"
#include "tuple.h"
#include "bitvector.h"

enum tagMEMPOOL { Scratch = 8 };
struct Blocks { tagBLOCK *first, *last; };
struct tagFUNC { char pad[8]; Blocks *blocks; };
void FgBuildBasicBlocks(tagFUNC *);
void FgAddAllArcs(tagFUNC *);
void GrgPropagateSetsBackwards(tagFUNC *);
tagBV *BvAllocPbv(tagMEMPOOL);
void SbvSetBit(tagBV *, unsigned long);
void SbvClrBit(tagBV *, unsigned long);
void SbvOr(tagBV *, tagBV *);

// LTCG stand-in for the graph builder, whose bool argument is unused.
__declspec(noinline) void FgBuildFlowGraphMinimal(tagFUNC *func, bool)
{
    FgBuildBasicBlocks(func);
    FgAddAllArcs(func);
}

static __forceinline tagBV *NewSet()
{
    tagBV *set = BvAllocPbv(Scratch);
    set->pool = Scratch;
    return set;
}

// @ 0x101f6b70 exact
void WvmComputeLiveOnDef(tagFUNC *func, tagSYM *symbols)
{
    FgBuildFlowGraphMinimal(func, false);
    tagBLOCK *block = func->blocks->last;
    tagBV *gen = NewSet();
    tagBV *kill = NewSet();
    block->gen_30 = gen;
    block->kill = kill;
    for (Tuple *t = func->blocks->last->last; t; t = t->prev) {
        if (t->kind == 0x19) {
            if (t->bb && t->bb->prev) {
                block = t->bb->prev;
                gen = NewSet();
                kill = NewSet();
                block->gen_30 = gen;
                block->kill = kill;
            }
        } else if (t->opcode_u32 == 0x5c8) {
            tagSYM *sym = t->src->sym->base;
            if (sym->bit_3c)
                SbvSetBit(gen, sym->bit_3c);
        } else if (t->opcode_u32 == 0x5ce) {
            tagSYM *sym = t->src->sym->base;
            if (sym->bit_3c) {
                SbvSetBit(kill, sym->bit_3c);
                SbvClrBit(gen, sym->bit_3c);
            }
        }
    }

    GrgPropagateSetsBackwards(func);
    for (tagSYM *s = symbols; s; s = s->next_34)
        s->liveOnDef = NewSet();

    tagBV *live = func->blocks->last->liveOut;
    for (Tuple *t = func->blocks->last->last; t; t = t->prev) {
        if (t->kind == 0x19) {
            if (t->bb && t->bb->prev)
                live = t->bb->prev->liveOut;
        } else if (t->opcode_u32 == 0x5c8) {
            tagSYM *sym = t->src->sym->base;
            if (sym->bit_3c)
                SbvSetBit(live, sym->bit_3c);
        } else if (t->opcode_u32 == 0x5ce) {
            tagSYM *sym = t->src->sym->base;
            if (sym->bit_3c) {
                SbvOr(sym->liveOnDef, live);
                SbvClrBit(live, sym->bit_3c);
            }
        }
    }
}
