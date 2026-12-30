// build: ltcg /Ob1
// Live sets at managed variable definitions.
#include "bitvector.h"

struct tagBLOCK;
enum tagMEMPOOL { Scratch = 8 };
struct tagSYM {
    char pad[0xc];
    tagSYM *base;
    char pad_10[0x24];
    tagSYM *next;                        // 0x34
    tagBV *liveOnDef;
    unsigned long bit;                   // 0x3c
};
class Tuple {
public:
    char pad[8];
    unsigned opcode;
    unsigned char kind;
    char pad_d[0xb];
    Tuple *prev;
    char pad_1c[8];
    tagSYM *sym;
    tagBLOCK *block;                     // 0x28
    int field_2c;                        // 0x2c
    Tuple *src;
};
struct tagBLOCK {
    tagBLOCK *next, *prev;
    char pad_8[0x18];
    Tuple *last;
    char pad_24[0xc];
    tagBV *gen, *kill;                   // 0x30, 0x34
    char pad_38[0x14];
    tagBV *liveOut;                      // 0x4c
};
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
    block->gen = gen;
    block->kill = kill;
    for (Tuple *t = func->blocks->last->last; t; t = t->prev) {
        if (t->kind == 0x19) {
            if (t->block && t->block->prev) {
                block = t->block->prev;
                gen = NewSet();
                kill = NewSet();
                block->gen = gen;
                block->kill = kill;
            }
        } else if (t->opcode == 0x5c8) {
            tagSYM *sym = t->src->sym->base;
            if (sym->bit)
                SbvSetBit(gen, sym->bit);
        } else if (t->opcode == 0x5ce) {
            tagSYM *sym = t->src->sym->base;
            if (sym->bit) {
                SbvSetBit(kill, sym->bit);
                SbvClrBit(gen, sym->bit);
            }
        }
    }

    GrgPropagateSetsBackwards(func);
    for (tagSYM *s = symbols; s; s = s->next)
        s->liveOnDef = NewSet();

    tagBV *live = func->blocks->last->liveOut;
    for (Tuple *t = func->blocks->last->last; t; t = t->prev) {
        if (t->kind == 0x19) {
            if (t->block && t->block->prev)
                live = t->block->prev->liveOut;
        } else if (t->opcode == 0x5c8) {
            tagSYM *sym = t->src->sym->base;
            if (sym->bit)
                SbvSetBit(live, sym->bit);
        } else if (t->opcode == 0x5ce) {
            tagSYM *sym = t->src->sym->base;
            if (sym->bit) {
                SbvOr(sym->liveOnDef, live);
                SbvClrBit(live, sym->bit);
            }
        }
    }
}
