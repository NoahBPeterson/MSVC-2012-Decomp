#include "tuple.h"

// ---- LtcgGetNextSym (ltcg.obj) ----
// Walks the module's L2 symbol table and classifies each symbol.

struct tagSYMBOL;
struct tagMOD;

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x14];
    int field_14;                    // 0x14
    char field_18[8];
    unsigned field_20;               // 0x20
    char field_24[0x10];
    unsigned char field_34;          // 0x34: the symbol's kind
    char field_35;
    unsigned char field_36;          // 0x36
    char field_37[4];
    unsigned long field_3b;          // 0x3b: flags
    char field_3f[0xd];
    unsigned char field_4c;          // 0x4c
    char field_4d[7];
    void *field_54;                  // 0x54
    char field_58[4];
    unsigned field_5c;               // 0x5c
};

struct tagMOD {
    char field_0[0x388];
    unsigned char field_388;         // 0x388
};

struct CorMethodInfo {
    char field_0[0x10];
    unsigned field_10;               // 0x10
    unsigned char field_14;          // 0x14
};
#pragma pack(pop)

class NoValidation;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };

extern int g_103fa9bc;               // walk state bits
extern tagMOD *g_103fa9c0;           // the module being walked
extern AccessControlled<tagSYMBOL *, NoValidation> WvmSsrCallUnwindDtor;
extern AccessControlled<tagSYMBOL *, NoValidation> WvmSsrCallUnwindVecDtor;
extern AccessControlled<tagSYMBOL *, NoValidation> WvmSsrCallUnwindDelDtor;

namespace TypeSystem {
class Builder {
public:
    void StoreVirtualFuncSymbol(tagSYMBOL *, tagMOD *);
};
extern AccessControlled<Builder *, ValidateNoWorkerWrite> builder;
}

tagSYMBOL *ModForeachSsr(tagMOD *);
int SsrFree(tagSYMBOL *);

// @ 0x10117830 open 72% other: the original keeps an empty 8-byte frame and shares the keep/store tails of the case-4 paths; our switch structure gives separate copies and a shorter dispatch
tagSYMBOL *__fastcall LtcgGetNextSym(tagMOD *mod)
{
    if (!(g_103fa9bc & 1)) {
        g_103fa9bc |= 1;
        g_103fa9c0 = 0;
    }
    if (mod) {
        ModForeachSsr(mod);
        g_103fa9c0 = mod;
        return 0;
    }
    for (;;) {
        tagSYMBOL *sym = ModForeachSsr(0);
        if (!sym)
            return 0;
        unsigned long flags = sym->field_3b;
        unsigned kind = (flags >> 5) & 0xf;
        switch (sym->field_34) {
        case 1:
            if ((flags >> 0xb) & 1)
                continue;
            switch (kind) {
            case 1:
            case 3:
                if ((sym->field_20 & 0x60) != 0x20) {
                    if (sym->field_20 & 0x200000) {
                        if (sym->field_20 & 0x1000000)
                            continue;
                    }
                    sym->field_14 = 0;
                    return sym;
                }
                break;
            case 2:
                break;
            default:
                continue;
            }
            if (g_103fa9c0->field_388 & 4)
                continue;
            if (sym->field_36 & 1) {
                sym->field_14 = 0;
                if (kind == 4)
                    continue;
                return sym;
            }
            if (sym->field_20 & 0x1000000) {
                if (sym->field_20 & 0x200000)
                    continue;
            }
            SsrFree(sym);
            continue;

        case 4:
            switch (kind) {
            case 2:
            case 4:
                if ((flags >> 0xb) & 1)
                    continue;
                if (g_103fa9c0->field_388 & 4)
                    continue;
                if (sym->field_36 & 1) {
                    if (sym->field_20 & 0x200000) {
                        CorMethodInfo *method = (CorMethodInfo *)sym->field_54;
                        if (!method || method->field_14 != 6 ||
                            (method->field_10 & 0xff000000) == 0x2b000000)
                            continue;
                    }
                    sym->field_14 = 0;
                    if (kind == 5)
                        return sym;
                    continue;
                }
                if (sym == WvmSsrCallUnwindDtor.value || sym == WvmSsrCallUnwindVecDtor.value ||
                    sym == WvmSsrCallUnwindDelDtor.value)
                    continue;
                if (sym->field_4c & 1)
                    TypeSystem::builder.value->StoreVirtualFuncSymbol(sym, g_103fa9c0);
                SsrFree(sym);
                continue;

            case 3:
            case 5:
                if (((flags >> 0xf) & 1) && (sym->field_5c & 0x20) && !(g_103fa9c0->field_388 & 4)) {
                    if (sym->field_4c & 1)
                        TypeSystem::builder.value->StoreVirtualFuncSymbol(sym, g_103fa9c0);
                    SsrFree(sym);
                    continue;
                }
                if (!((flags >> 0x10) & 1) || (sym->field_36 & 1)) {
                    sym->field_14 = 0;
                    if (kind == 5)
                        return sym;
                    continue;
                }
                if (sym->field_4c & 1)
                    TypeSystem::builder.value->StoreVirtualFuncSymbol(sym, g_103fa9c0);
                SsrFree(sym);
                continue;
            }
            continue;
        }
    }
}

// ---- LpCanonicalizeLoops (loop.obj) ----
// Gives a natural loop with several back edges one canonical entry block.

struct tagBLOCK;
struct tagARC;
struct tagBV;
struct tagNATURALLOOP;

struct tagARC {
    tagARC *nextOut;                // 0x00
    tagARC *nextIn;                 // 0x04
    tagBLOCK *source;               // 0x08
    tagBLOCK *destination;          // 0x0c
    char field_10[8];
    unsigned __int64 weight;        // 0x18
    unsigned char field_20;         // 0x20
};

struct tagBV {
    unsigned __int64 *words;        // 0x00
};

struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    tagBLOCK *prev;                 // 0x04
    tagARC *incoming;               // 0x08
    char field_c[8];
    tagBLOCK *dfoNext;              // 0x14: the next block in depth-first order
    char field_18[4];
    Tuple *marker;                  // 0x1c
    Tuple *last;                    // 0x20
    char field_24[0x78];
    tagBV *dominators;              // 0x9c
    char field_a0[0x10];
    tagNATURALLOOP *loop;           // 0xb0
    int field_b4;                   // 0xb4
    int number;                     // 0xb8
    unsigned char field_bc;         // 0xbc
    char field_bd[0x13];
    unsigned __int64 weight;        // 0xd0
};

struct tagFLOWGRAPH {
    tagBLOCK *first;                // 0x00
    tagBLOCK *last;                 // 0x04
    char field_8[4];
    tagBLOCK *dfoHead;              // 0x0c
};

struct tagFUNC {
    void *symbol;                   // 0x00
    int field_4;
    tagFLOWGRAPH *graph;            // 0x08
};

extern const unsigned __int64 BIT_masks[];

// Whether the block-number bit is set in a block set.
static __forceinline int IsInSet(tagBV *set, unsigned long bit)
{
    return (((unsigned __int64 *)set->words)[bit >> 6] & BIT_masks[bit & 0x3f]) != 0;
}

tagBV *FbvTestBit(tagBV *, unsigned long);
tagBLOCK *FgInsertBlock(tagFUNC *, tagBLOCK *, Tuple *, Tuple *);
tagARC *FgAddArc(tagFUNC *, tagBLOCK *, tagBLOCK *);
void FgChangeSink(tagARC *, tagBLOCK *, tagFUNC *);
void FgRedirectTransfer(tagFUNC *, tagARC *, tagBLOCK *);

// @ 0x101082b0 open 86% regalloc: the original saves ebx/esi at the entry where ours shrink-wraps them, and has one more frame slot (0x2c against 0x28); the first walk's bit test is inlined in both, the later ones call FbvTestBit in both
int __fastcall LpCanonicalizeLoops(tagFUNC *func)
{
    int changed = 0;
    for (tagBLOCK *block = func->graph->dfoHead; block; block = block->dfoNext) {
        if (block->number == -1)
            continue;
        tagARC *arc = block->incoming;
        tagBLOCK *cur = block;
        tagBLOCK *split = 0;
        int n = 0;
        if (!arc)
            continue;
        do {
            tagARC *next = arc->nextIn;
            tagBLOCK *pred = arc->source;
            if (pred->number != -1 && IsInSet(pred->dominators, block->number)) {
                n++;
                if (n > 1) {
                    changed = 1;
                    Tuple *t = Tuple::MakeBlock();
                    t->line = cur->marker->line;
                    Tuple::InsertBefore(cur->marker, t);
                    split = FgInsertBlock(func, cur, t, cur->marker);
                    unsigned __int64 weight = 0;
                    int flag = 1;
                    for (tagARC *a = block->incoming; a; a = a->nextIn) {
                        if (a->source->number == -1 ||
                            !FbvTestBit(a->source->dominators, block->number)) {
                            weight += a->weight;
                            flag &= a->field_20 != 0;
                        }
                    }
                    split->field_bc = (block->field_bc == 0 ? 0 : 0xff) & flag;
                    split->weight = weight;
                    FgRedirectTransfer(func, arc, split);
                    FgChangeSink(arc, cur, func);
                    FgAddArc(func, cur, split);
                    cur = split;
                }
            }
            arc = next;
        } while (arc);
        if (n > 1) {
            for (tagARC *a = block->incoming; a; a = a->nextIn) {
                tagBLOCK *pred = a->source;
                if (pred->number != -1 && FbvTestBit(pred->dominators, block->number)) {
                    if (cur->prev != pred)
                        FgRedirectTransfer(func, a, split);
                    FgChangeSink(a, cur, func);
                }
            }
        }
    }
    return changed;
}
