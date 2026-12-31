// Restrict qualifiers and side effects seen by whole-program analysis: the
// bottom-up mark that a symbol may not be restrict, and whether a call tuple
// has a side effect the analysis knows.
// build: ltcg
#include "tuple.h"

struct tagBV;
struct tagCALLGRAPHNODE;
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x34];
    unsigned char kind;                             // 0x34
    unsigned char field_35;
    unsigned char flags;                            // 0x36
    char field_37[4];
    unsigned attributes;                            // 0x3b
    unsigned char functionFlags;                    // 0x3f
    char field_40[0x18];
    tagCALLGRAPHNODE *entry;                        // 0x58
};
#pragma pack(pop)

// The WPA symbol: type at 0, the full symbol at +4 through the root link.
struct tagSYM {
    int type;
    tagSYMBOL *symbol;                              // 0x04
    int field_8;
    tagSYM *root;                                   // 0x0c
};


enum WPA_PHASE { WPAP_BEGIN, WPAP_BOTTOMUP = 2 };

int WpaSymCanBeRestrict(tagSYM *sym);
unsigned SSGetIsWpaNoRestrict(tagSYMBOL *symbol);
unsigned SSSetIsWpaNoRestrict(tagSYMBOL *symbol, unsigned);
int WpaSymIsRestrict(tagSYM *sym, int user);
int WpaCallHasUnknownUnaliasedSideEffect(Tuple *t);

// Bodies of the wpautl callees, so the whole-program link knows which
// arguments they read and which registers the calls keep.
void WpaSetSymNoRestrict(tagSYM *sym, WPA_PHASE)
{
    tagSYMBOL *symbol = sym->root->symbol;
    if (symbol->kind == 1)
        SSSetIsWpaNoRestrict(symbol, 1);
}

int WpaSymIsGlobal(tagSYM *sym)
{
    tagSYMBOL *symbol = sym->root->symbol;
    return symbol && (symbol->flags & 0x20);
}

struct tagSSRTREE {
    tagBV *reads;
    tagBV *writes;
};
#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[0x96];
    tagSSRTREE *unaliased;                          // 0x96
};
#pragma pack(pop)

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;

// The real wpautl bodies (wpautl/entries.cpp: 0x100cf4c0, 0x100cead0, 0x1016a590): none of them writes ecx after
// reading the symbol from it, which WpaSideEffectOfCalleeKnown relies on.
int WpaEntryIsInWPAScope(tagSYMBOL *sym)
{
    if (!Ltcg.value || !sym || sym->kind != 4 || !(sym->attributes & 0x8000))
        return 0;
    unsigned storage = (sym->attributes >> 5) & 15;
    if (storage != 5 && storage != 3)
        return 0;
    return 1;
}

tagCALLGRAPHNODE *WpaChkEntryCG(tagSYMBOL *sym)
{
    if (Ltcg.value && WpaEntryIsInWPAScope(sym))
        return sym->entry;
    return 0;
}

tagBV *WpaGetEntryUnaliasedGlobalsAccessed(tagSYMBOL *sym, int writes)
{
    tagCALLGRAPHNODE *node = WpaChkEntryCG(sym);
    if (node) {
        tagSSRTREE *effects = node->unaliased;
        if (writes)
            return effects->writes;
        return effects->reads;
    }
    return 0;
}

// Bottom-up phase: clear the no-restrict mark of a symbol, first asking
// whether the symbol is global and, if so, whether it is restrict at all.
// @ 0x100ceaf0 forced 0,1,3,2
void WpaBottomUpSetSymNoRestrict(tagSYM *sym, Tuple *t, WPA_PHASE phase)
{
    if (phase == WPAP_BOTTOMUP && WpaSymIsGlobal(sym))
        WpaSymIsRestrict(sym, 0);
    WpaSetSymNoRestrict(sym, phase);
}

// 1 when nothing is known about the callee's stores to unaliased globals.
// @ 0x1016a550 forced 0,2,3,4,1
int WpaSideEffectOfCalleeKnown(Tuple *t)
{
    tagSYMBOL *entry = Tuple::GetCallFeSym(t);
    if (!WpaGetEntryUnaliasedGlobalsAccessed(entry, 1))
        return 0;
    if (!WpaGetEntryUnaliasedGlobalsAccessed(entry, 0))
        return 0;
    return WpaCallHasUnknownUnaliasedSideEffect(t) == 0;
}
