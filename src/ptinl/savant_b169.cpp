// build: ltcg
// Functions of ptinl.obj: the shape of a partial inlinee, the redefinition walk of a tuple tree,
// and the remainder that partial inlining leaves in a function.
#include "bottomup.h"
#include "fesymbol.h"
#include "func.h"
#include "block.h"
#include "symbol.h"
#include "bitvector.h"
#include "tuple.h"
#include "accessors.h"
#include "context.h"
CHECKED_READ(kind)

// A symbol of the compiler's own tables. Only the fields these functions read.

template <class T, class V> class AccessControlled {
public:
    T value;
};

void FgBuildBasicBlocks(tagFUNC *func);
void FgAddAllArcs(tagFUNC *func);
// LTCG stand-in for the graph builder, whose bool argument is unused.
__declspec(noinline) void FgBuildFlowGraphMinimal(tagFUNC *func, bool)
{
    FgBuildBasicBlocks(func);
    FgAddAllArcs(func);
}

// A symbol of the backend: the fields the redefinition walk reads.

struct tagSBVNEXTPOS {
    void *node;
    unsigned bits0, bits1;
};

unsigned long __fastcall SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
tagSYM *__fastcall SymKeyToSym(unsigned long key);
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);

static __forceinline bool Overlap(tagSYM *sym, tagSYM *other)
{
    return other == sym || (other->offset < sym->offset + sym->size &&
                            sym->offset < other->offset + other->size);
}

static __forceinline int IsRegKind(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x1017dd90 forced 0,3,4,6,7,21,22,17,14,5~,1,2,15,16~,8,40,10,11,18,26,20,27,12,13,9,28,29,30,39~,23,24,25/33,35,36,34,37,38,19,31,32,41,42,43,44; speed off; counts entry=1000 fill v@1=2:10,4:900,6:200,8:200
int __fastcall PtInlRedefdTree(Tuple *expr, tagBV *defs)
{
    if (expr->kind == 0xe || expr->kind == 0x12)
        return 1;
    for (Tuple *t = expr->src; t; t = t->next) {
        if (IsRegKind(t->kind)) {
            tagSYM *sym = t->sym;
            if (sym->definition) {
                if (PtInlRedefdTree(sym->definition, defs))
                    return 1;
                continue;
            }
        }
        switch (t->kind) {
        case 2: {
            tagSYM *sym = t->sym;
            if (sym->kind != 5 && sym->kind != 3 && sym->kind != 4 && sym->kind != 6
                && SbvTestBit(defs, ~1UL))
                return 1;
            for (tagSYM *p = sym->equiv; p; p = p->nextEquiv)
                if (Overlap(sym, p) && SbvTestBit(defs, p->key))
                    return 1;
            break;
        }
        case 1: {
            if (Read_kind(t) == 1 && t->reg && t->reg->kind == 1)
                return 1;
            break;
        }
        case 5:
        case 6: {
            if (SbvTestBit(defs, ~1UL))
                return 1;
            tagSBVNEXTPOS pos;
            for (unsigned long key = SbvNextEx((tagBV *)expr->field_2c, &pos); key != ~0UL;
                 key = SbvNextEx(0, &pos)) {
                tagSYM *sym = SymKeyToSym(key);
                for (tagSYM *p = sym; p; p = p->nextEquiv)
                    if (SbvTestBit(defs, p->key))
                        return 1;
            }
            break;
        }
        }
    }
    return 0;
}

// A block of the flow graph: only what this file reads.

// The original setter ignores its argument; with the body visible the link drops it, as it did there.
__declspec(noinline) void BottomUpInformation::set_ipPtlInlineeNoReturn(bool on)
{
    if (ipParamPtrGSInfoCount)
        ipPtlInlineeNoReturn = true;
}
