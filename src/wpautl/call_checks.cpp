#include "tuple.h"
#include "context.h"

class BottomUpInformation {
public:
    bool get_ipIsRestrict();
};
struct GlobalAccess {
    tagBV *before, *after;
};
#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[0x50];
    BottomUpInformation bottomUp;
    char field_51[0x45];
    GlobalAccess *globals;
};
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
    int field_24;
    unsigned long key;
    char field_2c[8];
    unsigned char kind, field_35, flags_36;
    char field_37[4];
    unsigned attributes;
    char field_3f[0x19];
    tagCALLGRAPHNODE *entry;
};
#pragma pack(pop)
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *marker;
};
struct tagGRAPH { tagBLOCK *first; };
struct tagFUNC {
    char field_0[8];
    tagGRAPH *graph;
};
int WpaIsWvmRestrictCall(Tuple *);
int WpaIsCtorThisParam(tagFUNC *, Tuple *, tagSYM *);
int WpaSymIsHiddenParam(tagFUNC *, Tuple *, tagSYM *);
tagCALLGRAPHNODE *WpaChkCallCG(Tuple *);
int WpaCallHasUnknownUnaliasedSideEffect(Tuple *);
unsigned char SbvTestBit(tagBV *, unsigned long);

// @ 0x10103640 forced 0,3,4,5,6,7,8,9,11,12,2,1,10
int WpaTupIsRestrictCall(Tuple *t)
{
    if (t->opcode == 0x553 && t->intrinNum == 0xd8)
        return 1;
    if (t->kind == 0xe) {
        tagSYMBOL *sym = Tuple::GetCallFeSym(t);
        if (sym && sym->kind == 4) {
            if (sym->flags & 0x4000000)
                return 1;
            if (sym->attributes & 0x8000) {
                tagCALLGRAPHNODE *entry = sym->entry;
                if (entry->bottomUp.get_ipIsRestrict())
                    return 1;
            }
        }
        if (tlsContext.managed && WpaIsWvmRestrictCall(t))
            return 1;
    }
    return 0;
}

// @ 0x101976c0 forced 0,3,5,4/1,2
int WpaIsRestrictByDesignParam(tagFUNC *func, tagSYM *sym)
{
    Tuple *params = Tuple::FindNext(func->graph->first->marker, 0x17);
    return (tlsContext.managed && WpaIsCtorThisParam(func, params, sym)) ||
           WpaSymIsHiddenParam(func, params, sym);
}

static __forceinline int TestSym(tagBV *bv, tagSYM *sym)
{
    int bit = SbvTestBit(bv, sym->symbol->key);
    if (!bit)
        return 0;
    return bit;
}

// @ 0x100d19f0 forced 0,1,2,4,5,7,8,10,11,13,14,3,12,9,6
int WpaCallAccessUnaliasedGlobal(Tuple *call, tagBV *globals, tagSYM *sym, int after)
{
    tagCALLGRAPHNODE *node = WpaChkCallCG(call);
    if (node) {
        tagBV *access = after ? node->globals->after : node->globals->before;
        if (access ? SbvTestBit(access, sym->symbol->key) : 1)
            return 1;
        if (!WpaCallHasUnknownUnaliasedSideEffect(call))
            return 0;
    }
    return !globals || TestSym(globals, sym);
}
