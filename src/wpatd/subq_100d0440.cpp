// build: ltcg /Ob1
// WpaTDPrepareSSA from wpatd.obj (also in the 2005 compiler, wpatd.c): give every symbol of the list a
// start value at the function's entry, mark the scalars that can go into SSA form, and hang the
// globals a call may change or read on that call.
#include "tuple.h"

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;                 // 20
    char field_24[0x10];
    unsigned char kind;             // 34
    unsigned char field_35;
    unsigned char flags36;          // 36
    char field_37[4];
    unsigned typeInfo;              // 3b
};
#pragma pack(pop)
struct tagSYM {
    TupleType type;                 // 0
    tagSYMBOL *symbol;              // 4
    unsigned char kind;             // 8
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    tagSYM *base;                   // c
    tagSYM *next;                   // 10
    char field_14[0x30];
    unsigned char field_44;         // 44
};
struct tagBESYMLIST {
    tagBESYMLIST *next;             // 0
    tagSYM *sym;                    // 4
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                   // 1c
};
struct tagFLOWGRAPH {
    tagBLOCK *first;                // 0
};
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;            // 8
};
struct tagBV;
struct tagSSRTREE {
    int field_0;
    tagBV *bits;                    // 4
};
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagSSRTREE *, ValidateNoWorkerWrite> WpaModConservativeSummarySideEffect;
extern AccessControlled<tagSSRTREE *, ValidateNoWorkerWrite> WpaRefConservativeSummarySideEffect;
extern const unsigned long SymExtractOpcode[];
Tuple *WpaConstructGlobInitValue(tagFUNC *, tagSYM *);
int WpaCallAccessUnaliasedGlobal(Tuple *, tagBV *, tagSYM *, int);

// The two wpautl.obj callees stand here so that c2 sees which registers they keep (sym stays in edx).
__declspec(noinline) int WpaSymIsGlobal(tagSYM *sym)
{
    tagSYMBOL *symbol = sym->base->symbol;
    return symbol && (symbol->flags36 & 0x20);
}

__declspec(noinline) int WpaSymIsSafe(tagSYM *sym)
{
    tagSYMBOL *symbol = sym->base->symbol;
    return symbol && symbol->kind == 1 && (symbol->typeInfo & 0x1e0) != 0x40 &&
           !(symbol->flags & 0x2000);
}

static __forceinline bool IsScalarKind(tagSYM *sym)
{
    return sym->kind == 4 || sym->kind == 5 || sym->kind == 3 || sym->kind == 6;
}

static __forceinline Tuple *MakeSymLeaf(tagSYM *sym)
{
    return Tuple::MakeSym(SymExtractOpcode[sym->kind], sym->type, sym);
}

// @ 0x100d0440 forced 0,1,2,3,4,12,39,48,49,13,14,15,16,17,18,38,19,20,21,22,26,27,30,34,36,37,40,41,42,47,43,44,45,46,23,24,25,31,32,33,50,35,5,8,9,11,10,28,29,6/7; frame align pad
void WpaTDPrepareSSA(tagFUNC *func, tagBESYMLIST *list)
{
    Tuple *entry = func->graph->first->first;
    while (entry && entry->kind != 0x17)
        entry = entry->next;

    // Every start value goes right after the entry, so the first one made ends up last.
    Tuple *last = entry;
    for (tagBESYMLIST *item = list; item; item = item->next) {
        tagSYM *sym = item->sym;
        Tuple *start;
        Tuple *value;
        if ((sym->field_b & 0x80) && (value = WpaConstructGlobInitValue(func, sym)) != 0) {
            start = Tuple::MakeUnary(0x510, sym->type, Tuple::MakeSym(SymExtractOpcode[sym->kind], sym->type, sym),
                                     value, Tuple::InsertAfter, entry);
        } else {
            start = Tuple::MakeExcept(0x577, sym->type);
            Tuple::AppendDst(start, MakeSymLeaf(sym));
            Tuple::InsertAfter(entry, start);
            start->dst->operandFlags |= 0x20000;
        }
        if (last == entry)
            last = start;
    }

    for (Tuple *t = last->next; t; t = t->next) {
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        int pass = 0;
        for (Tuple *leaf = t->dst; leaf || (pass++ == 0 && (leaf = t->src) != 0); leaf = leaf->next) {
            if (leaf->kind != 2)
                continue;
            tagSYM *sym = leaf->sym;
            unsigned char flags = sym->field_44;
            if ((flags & 4) || sym->base->next)
                continue;
            if (!WpaSymIsGlobal(sym) && !IsScalarKind(sym))
                continue;
            if (leaf->operandFlags & 0x100)
                continue;
            if (WpaSymIsGlobal(sym)) {
                if (WpaSymIsSafe(sym))
                    sym->field_44 = flags | 4;
            } else if (IsScalarKind(sym) && (!(sym->field_9 & 2) || !(sym->field_a & 0x80))) {
                sym->field_44 = flags | 4;
            }
        }
        if (t->opcode != 0x545)
            continue;
        for (tagBESYMLIST *item = list; item; item = item->next) {
            tagSYM *sym = item->sym;
            tagSYMBOL *symbol = sym->base->symbol;
            if (!symbol || !(symbol->flags36 & 0x20))
                continue;
            if (WpaCallAccessUnaliasedGlobal(t, WpaModConservativeSummarySideEffect.value->bits, sym, 1)) {
                Tuple *leaf = MakeSymLeaf(sym);
                Tuple::AppendDst(t, leaf);
                leaf->operandFlags |= 0x20000;
            }
            if (WpaCallAccessUnaliasedGlobal(t, WpaRefConservativeSummarySideEffect.value->bits, sym, 0)) {
                Tuple *leaf = MakeSymLeaf(sym);
                Tuple::AppendSrc(t, leaf);
                leaf->operandFlags |= 0x20000;
            }
        }
    }
}
