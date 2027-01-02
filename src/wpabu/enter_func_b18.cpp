// WpaBUEnterFunc (wpabu.obj): enter a function into the bottom-up walk.
#include "fesymbol.h"
#include "func.h"
#include "block.h"
#include "context.h"
#include "symbol.h"
class Tuple;
struct Entry {
    char field_0[0x1c];
    Tuple *first;                      // +0x1c
};
enum WPA_PHASE { WPAP_BEGIN, WPAP_BOTTOMUP = 2 };

void __fastcall WpaInitialOptsAndSetup(tagFUNC *, WPA_PHASE, int, int);
void __fastcall WpaBUEnterTupList(Tuple *, WPA_PHASE);
int __fastcall WpaSymCanBeRestrict(struct tagSYM *);
int __fastcall WpaSymCanBeGlobConst(struct tagSYM *);
char *__fastcall getmem(unsigned, unsigned);

// The symbol a use record points to.
#pragma pack(push, 1)
#pragma pack(pop)
struct SymUse {
    void *field_0;
    tagSYMBOL *sym;                    // +4
};

// A chunk of symbol records; the records start 0xc bytes in.
struct SymChunk {
    SymChunk *next;                    // +0
    tagSYM *end;                       // +4
    char field_8[4];
    tagSYM symbols[1];                 // +0xc
};
struct tagBESYMTAB {
    char field_0[0x10];
    SymChunk *head;                    // +0x10
};

// An entry of the restrict-alias table.
struct WpaAliasNode {
    WpaAliasNode *next;                // +0
    tagSYMBOL *sym;                    // +4
    char field_8[8];
    unsigned char flags;               // +0x10
    char field_11[7];
};

// The alias table's entry of a symbol, made when there is none yet.
static __forceinline WpaAliasNode *WpaAliasEntry(CContext *state, tagSYMBOL *sym)
{
    unsigned index = sym->field_28 & 0x3ff;
    WpaAliasNode *node = ((WpaAliasNode **)state->symbolMap)[index];
    while (node && node->sym != sym)
        node = node->next;
    if (!node) {
        node = (WpaAliasNode *)getmem(0, sizeof(WpaAliasNode));
        node->sym = sym;
        node->next = ((WpaAliasNode **)state->symbolMap)[index];
        ((WpaAliasNode **)state->symbolMap)[index] = node;
    }
    return node;
}

static __forceinline unsigned SsrKind(tagSYMBOL *sym)
{
    unsigned kind = sym->ssrKind;
    __assume(kind < 16);
    return kind;
}

static __forceinline tagSYMBOL *SymOf(tagSYM *entry)
{
    tagSYMBOL *sym = ((SymUse *)entry->symbol_c)->sym;
    __assume(entry != 0);
    return sym;
}

static __forceinline int IsLocalStatic(tagSYMBOL *sym)
{
    return sym && sym->field_34 == 1 && SsrKind(sym) != 2 && !(sym->flags & 0x2000) && (sym->field_36 & 0x20);
}

static __forceinline void WpaMarkNotRestrict(tagSYMBOL *sym)
{
    if (sym && sym->field_34 == 1) {
        CContext *state = &tlsContext;
        if (state && state->tls_6ec)
            WpaAliasEntry(state, sym)->flags |= 1;
        else
            sym->field_40 |= 4;
    }
}

static __forceinline void WpaMarkNotConst(tagSYMBOL *sym)
{
    if (sym && sym->field_34 == 1) {
        CContext *state = &tlsContext;
        if (state && state->tls_6ec)
            WpaAliasEntry(state, sym)->flags |= 2;
        else
            sym->field_40 |= 8;
    }
}

// @ 0x1010e1e0 forced 0,1,2,37,38,39,3,36,4,5,35,6,7,8,9,10,11,13,15,17,18,19,20,23,24,25,26,27,28,30,32,34,21,22~,33,16,29,12/14,31; frame align pad
void __fastcall WpaBUEnterFunc(tagFUNC *func, WPA_PHASE phase)
{
    if (phase != WPAP_BOTTOMUP)
        WpaInitialOptsAndSetup(func, phase, 1, 1);
    CContext *state = &tlsContext;
    for (SymChunk *chunk = state->symtab->head; chunk; chunk = chunk->next) {
        for (tagSYM *entry = chunk->symbols; entry < chunk->end; entry++) {
            if (entry->kind == 0x10)
                continue;
            SymUse *use = (SymUse *)entry->symbol_c;
            entry->key_38 = 0;
            entry->index_3c = 0;
            entry->flags_44 &= 0xfc;
            entry->field_40_u = 0;
            tagSYMBOL *sym = use->sym;
            if (!sym)
                continue;
            if (!WpaSymCanBeRestrict(entry))
                WpaMarkNotRestrict(sym);
            // Two reads, as two inlined calls made them: with one, the second test for null goes away.
            tagSYMBOL *tested = SymOf(entry);
            tagSYMBOL *marked = SymOf(entry);
            if (IsLocalStatic(tested) && WpaSymCanBeGlobConst(entry))
                continue;
            WpaMarkNotConst(marked);
        }
    }
    WpaBUEnterTupList((*func->blocks_block)->first, phase);
}
