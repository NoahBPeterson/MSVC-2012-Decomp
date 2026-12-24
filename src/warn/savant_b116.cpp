// warn.obj, except.obj and wpabu.obj pieces (batch 116).
// build: ltcg
#include "tuple.h"
#include "accessors.h"

CHECKED_READ(opcode)

struct tagSYMBOL {
    char field_0[0x34];
    unsigned char kind;                             // 0x34
};

// A symbol of the compiler: its type, the full symbol it comes from, and the
// symbol it is a part of (the root of its equivalence class; FindSrcSym calls
// the same field `base`, wpautl's symbols.cpp `info`).
struct tagSYM {
    int type;                                       // 0x00
    tagSYMBOL *symbol;                              // 0x04
    unsigned char field_8;                          // 0x08
    char field_9[3];
    tagSYM *root;                                   // 0x0c
    char field_10[8];
    Tuple *definition;                              // 0x18
    int field_1c;                                   // 0x1c
    unsigned long field_20;                         // 0x20
    int size;                                       // 0x24
    int offset;                                     // 0x28
};

// ---------------------------------------------------------------------------
// warn.obj
// ---------------------------------------------------------------------------

int __fastcall WrnIsMMIntrinApparentlyLegalUseBeforeDef(Tuple *t, Tuple *b);

static __forceinline int isMMAssign(Tuple *t)
{
    return t->opcode == 0x531 || t->opcode == 0x532 || t->opcode == 0x533;
}

static __forceinline bool overlaps(tagSYM *s, tagSYM *sym)
{
    return s->root == sym->root &&
        (s == sym || (s->offset < sym->size + sym->offset && sym->offset < s->size + s->offset));
}

// @ 0x100fa060 forced 0,1,9,10,17,18,3,4,14,15,16,22,23,24,2,5,6,7,8,29/11,12,13,19,20,21,26,27,28,25; counts entry=100000 @1=1 @2=99 bi@9.0=0:0:0 fill; speed off
int __fastcall ApparentlyLegalUseBeforeDef(Tuple *a, Tuple *b)
{
    // the whole body stands inside the test: an early `return 0` makes the compiler save esi after it
    if (!(b->operandFlags & 0x80)) {
        tagSYM *sym = b->sym;
        Tuple *use;
        Tuple *t = a;
        int assigned = isMMAssign(t);
        for (;;) {
            Tuple *dst = t->dst;
            if (!dst || !((1 << dst->kind) & 6) || !dst->sym->definition)
                break;
            t = Tuple::FindUse(t, &use);
            if (isMMAssign(t))
                assigned = 1;
        }
        if (assigned) {
            Tuple *dst = t->dst;
            if (dst && dst->kind == 2 && overlaps(dst->sym, sym))
                return 1;
        }
        return WrnIsMMIntrinApparentlyLegalUseBeforeDef(a, b) != 0;
    }
    return 0;
}

// ---------------------------------------------------------------------------
// except.obj
// ---------------------------------------------------------------------------

void __fastcall SehSymAddFilterDef(tagSYM *sym);

// @ 0x101a2260 forced 0,1,2,5,6,7,11,15,16,3,8,23,19,20,10,9,22,4,21/12,13,14,17,18; counts entry=12000 v@1=1:3000 bi@5.0=0:0:0 bi@21.0=0:0:0 fill; speed off; frame align pad
void __fastcall SehLookAssignsInFilter(Tuple *t)
{
    while (Read_opcode(t) != 0x575) {
        if ((t->flags & TUPLE_IS_INSTR) && Read_opcode(t) != 0x573) {
            for (Tuple *leaf = t->dst; leaf; leaf = leaf->next) {
                switch (leaf->kind) {
                case 2: {
                    tagSYM *sym = leaf->sym;
                    if (sym && sym->field_8 != 3)
                        SehSymAddFilterDef(sym);
                    break;
                }
                case 6: {
                    tagSYM *sym = leaf->indirectSym;
                    if (sym && sym->field_8 != 3)
                        SehSymAddFilterDef(sym);
                    break;
                }
                }
            }
            if (Read_opcode(t) == 0x50d || Read_opcode(t) == 0x524) {
                Tuple *src = t->src;
                if (src->kind == 3) {
                    tagSYM *sym = src->sym;
                    if (sym && sym->field_8 != 3)
                        SehSymAddFilterDef(sym);
                }
            }
        }
        t = t->next;
    }
}

// ---------------------------------------------------------------------------
// wpabu.obj
// ---------------------------------------------------------------------------

enum WPA_PHASE { WPAP_BEGIN, WPAP_BOTTOMUP = 2 };

void __fastcall WpaBUAddDef(tagSYM *sym, Tuple *def);
void __fastcall WpaBUAddUse(tagSYM *sym, Tuple *use);
unsigned __fastcall SSSetIsWpaNoRestrict(tagSYMBOL *symbol, unsigned value);
void __fastcall WpaBUMakeAsmConserv(Tuple *t, WPA_PHASE phase);
Tuple *__fastcall EhFuncletTuples(Tuple *t);

// The callee's body, so the whole-program link knows that the phase argument is never read
// (docs/codegen.md, "Calls and the whole-program link").
__declspec(noinline) void __fastcall WpaSetSymNoRestrict(tagSYM *sym, WPA_PHASE)
{
    tagSYMBOL *symbol = sym->root->symbol;
    if (symbol->kind == 1)
        SSSetIsWpaNoRestrict(symbol, 1);
}

// @ 0x10099770 forced 0,1,2,3,4,5,6,9,10,11,14,15,24,25,26,12,13,7,8,16/17,18,19,20,21,22,23; speed on; reg _leaf$1 edi
void __fastcall WpaBUEnterTupList(Tuple *t, WPA_PHASE phase)
{
    for (; t; t = t->next) {
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        switch (t->opcode) {
        case 0x555:
            for (Tuple *leaf = t->dst; leaf; leaf = leaf->next) {
                if (leaf->kind != 2)
                    continue;
                tagSYM *sym = leaf->sym;
                if (sym && sym->root->symbol)
                    WpaSetSymNoRestrict(sym, phase);
            }
            WpaBUMakeAsmConserv((Tuple *)t->field_3c, phase);   // 0x3c: a nested tuple list
            continue;
        case 0x579:
            WpaBUEnterTupList(EhFuncletTuples(t), phase);
            continue;
        }
        for (Tuple *leaf = t->dst; leaf; leaf = leaf->next) {
            if (leaf->kind != 2)
                continue;
            tagSYM *sym = leaf->sym;
            if (sym->field_8 != 3)
                continue;
            WpaBUAddDef(sym, t);
        }
        for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
            if (leaf->kind != 2)
                continue;
            tagSYM *sym = leaf->sym;
            if (sym->field_8 != 3)
                continue;
            WpaBUAddUse(sym, t);
        }
    }
}
