// build: ltcg /Ob1
// Whole-program analysis of assembly conservativeness.
#include "fleet/tuple_s085.h"

enum WPA_PHASE { WPAP_TOPDOWN = 1 };   // a guess: the callee does not read it, so the call passes nothing

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x34];
    unsigned char kind;                             // 0x34
    unsigned char field_35;
    unsigned char flags;                            // 0x36
};
#pragma pack(pop)

struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;                              // 0x4
    int field_8;
    tagSYM *root;                                   // 0xc
};

unsigned SSSetIsWpaNoRestrict(tagSYMBOL *symbol, unsigned);

// Bodies of two callees, so that the whole-program link knows which registers the calls keep and that the phase is
// not read. Their matched versions are in src/wpautl/symbols.cpp and src/wpabu/restrict.cpp.
__declspec(noinline) int WpaSymIsGlobal(tagSYM *sym)
{
    tagSYMBOL *symbol = sym->root->symbol;
    return symbol && (symbol->flags & 0x20);
}

__declspec(noinline) void WpaSetSymNoRestrict(tagSYM *sym, WPA_PHASE)
{
    tagSYMBOL *symbol = sym->root->symbol;
    if (symbol->kind == 1)
        SSSetIsWpaNoRestrict(symbol, 1);
}

// An invented accessor: with a plain read `p` gets its register before the two list cursors do.
static __forceinline unsigned char Flags(Tuple *t)
{
    unsigned char &flags = t->flags;
    __assume(&flags != 0);
    return flags;
}

// Takes the no-restrict decision for a symbol that is not global.
static __forceinline void DropRestrict(tagSYM *sym)
{
    if (sym && sym->root->symbol) {
        if (!WpaSymIsGlobal(sym))
            WpaSetSymNoRestrict(sym, WPAP_TOPDOWN);
    }
}

// @ 0x101ed140 exact
void __fastcall WpaTDMakeAsmConserv(Tuple *p)
{
    for (; p; p = p->next) {
        if (!(Flags(p) & 1))
            continue;
        for (Tuple *e = p->src; e; e = e->next) {
            tagSYM *sym;
            switch (e->kind) {
            case 2:
            case 3:
                sym = (tagSYM *)e->field_24;
                break;
            case 5:
                sym = (tagSYM *)e->field_2c;
                break;
            default:
                continue;
            }
            DropRestrict(sym);
        }
        for (Tuple *e = p->dst; e; e = e->next) {
            tagSYM *sym;
            switch (e->kind) {
            case 2:
                sym = (tagSYM *)e->field_24;
                break;
            case 6:
                sym = (tagSYM *)e->field_2c;
                break;
            default:
                continue;
            }
            DropRestrict(sym);
        }
    }
}
