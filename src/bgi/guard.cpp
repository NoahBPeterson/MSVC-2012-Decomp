// build: ltcg
// The two symbols that stand around the unsafe locals (bgi.obj). The whole-program link knows that MaxAlignment does not
// read its argument, and that both callers of CreateGuardSymbol pass a size of 16: it puts the 16 into the function and
// stops passing it, so the callers push whatever is in ecx.
#include "context.h"
struct tagSYMBOL {
    char field_0[0x40];
    unsigned char field_40 : 4;                     // 0x40
    unsigned char alignmentLog2 : 4;
};
struct tagSYM {
    char field_0[0xa];
    unsigned char flags_a;                          // 0x0a
    char field_b[0x30 - 0xb];
    unsigned char alignmentLog2Plus1;               // 0x30
};
struct tagSYMTAB;
struct tagFUNC {
    char field_0[0x18];
    tagSYMTAB *symbols;                             // 0x18
};
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *sym;
};
struct _tag_NSYMLIST {
    unsigned count;                                 // 0x00
    tagSYMLIST *head;
    tagSYMLIST *tail;
    unsigned pool;
};
enum tagMEMPOOL { POOL_0 };

tagSYMBOL *newnametabwithname(char *name, tagSYMTAB *table, unsigned, long size, unsigned short, tagMEMPOOL, int,
                              unsigned long, unsigned char, int, int);
unsigned SSSetPASIndex(tagSYMBOL *sym, unsigned index);
tagSYM *SymMakeUserVar(tagSYMBOL *sym);
void InsertSymbol(_tag_NSYMLIST *list, tagSYMBOL *sym);
void InsertSymbolTail(_tag_NSYMLIST *list, tagSYMBOL *sym);

// The real body (bgi/analysis.cpp, 0x101c8940).
__declspec(noinline) int MaxAlignment(_tag_NSYMLIST *)
{
    int max = 0;
    for (tagSYMLIST *p = ((tagSYMLIST *&)tlsContext.unsafeLocals[1]); p; p = p->next) {
        int align = 1 << p->sym->alignmentLog2;
        if (max <= align)
            max = align;
    }
    return max;
}

static __forceinline unsigned Log2(unsigned value)
{
    unsigned log = 0;
    while (value >>= 1)
        ++log;
    return log;
}

// @ 0x101c6ae0 forced frame align on
__declspec(noinline) tagSYMBOL *CreateGuardSymbol(tagFUNC *func, char *name, unsigned size, int align)
{
    tagSYMBOL *sym = newnametabwithname(name, func->symbols, 6, size, 1, POOL_0, 1, 0, 0, 1, 0);
    SSSetPASIndex(sym, 1);
    tagSYM *var = SymMakeUserVar(sym);
    var->flags_a |= 4;
    var->alignmentLog2Plus1 = Log2(align) + 1;
    sym->alignmentLog2 = Log2(align);
    return sym;
}

// @ 0x101c6b60 forced frame align pad
void CreateGuardSymbols(tagFUNC *func, _tag_NSYMLIST *list)
{
    int align = 16;
    if (list->count > 0)
        align = MaxAlignment(list);
    tagSYMBOL *sym = CreateGuardSymbol(func, "__$guard_first", 16, align);
    InsertSymbol(list, sym);
    sym = CreateGuardSymbol(func, "__$guard_last", 16, align);
    InsertSymbolTail(list, sym);
}
