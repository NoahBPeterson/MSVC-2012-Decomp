// Checking that the duplicate-spill renames are legal: for every candidate, walk its instructions backwards,
// keeping the bits of the locations that are still live. A destination that is live is only safe when the
// instruction can be killed; otherwise the candidates that touch the location are deleted.
#include "fleet/tuple_s003.h"

struct PasNode {                                    // a node of the list ItfGetPas returns
    PasNode *next;                                  // 0
    struct tagSYM *sym;                             // 4
};

// What the function reads of a symbol.
struct tagSYM {
    char pad_0[8];
    unsigned char kind;                             // 8; 0xc: a group, its members are on field_38
    char pad_9[3];
    tagSYM *field_c;                                // the first of the symbols at this address, this one included
    tagSYM *field_10;                               // the next of them
    char pad_14[0x38 - 0x14];
    PasNode *field_38;
    int field_3c;                                   // its flags
    int field_40;
    int field_44;
};

// One candidate: the instructions from field_20 back to field_1c, and the bits live at its end.
struct Cand {
    Cand *next;                                     // 0
    char pad[0x1c - 4];
    Tuple *field_1c;
    Tuple *field_20;
    char pad_24[0x3c - 0x24];
    unsigned live;                                  // 3c
};

struct LiveSet {
    unsigned w;
};

struct CandList {
    Cand *head;
};

struct tagFUNC {
    char pad[8];
    CandList *field_8;
};

unsigned __fastcall NColDdsGetLeafBits(Tuple *);
void __fastcall NColDdsDeleteCand(tagSYM *);
int __fastcall NColDdsIsSafeKill(Tuple *, Tuple *);
int __fastcall NColDdsRemaining(void);
PasNode *__fastcall ItfGetPas(unsigned long);

// @ 0x1017a490 open 95% regalloc: the original keeps the candidate in ebx, the instruction in edi and the operand in esi with the live bits in memory; this build gives the live bits (a one-word struct here) a register and spills the candidate; the original also leaves the cand, instruction and operand loops unrotated
void __fastcall NColDdsVerifyLegalRenames(tagFUNC *func)
{
    Cand *cand;
    Tuple *s, *t;
    LiveSet live;                                       // a struct: it stays in memory, like the original's
    unsigned bits;
    for (cand = func->field_8->head; cand; cand = cand->next) {
        live.w = cand->live;
        for (s = cand->field_20->prev; s != cand->field_1c; s = s->prev) {
            if (!(s->flags & TUPLE_IS_INSTR))
                continue;
            for (t = s->dst; t; t = t->next) {
                bits = NColDdsGetLeafBits(t);
                if (!(live.w & bits))
                    continue;
                live.w &= ~bits;
                if (t->kind == 2 && ((tagSYM *)t->field_24)->field_44 && s->dst == t)
                    continue;
                if (s->prev && NColDdsIsSafeKill(s, s->prev))
                    continue;
                if (t->kind == KIND_PAS || t->kind == 6) {
                    PasNode *p = ItfGetPas(t->kind == 6 ? t->field_28 : t->field_24);
                    PasNode *outer = 0;
                    while (p) {
                        tagSYM *sym = p->sym;
                        if (sym->kind == 0xc) {
                            outer = p;
                            p = sym->field_38;
                            if (!p) {
                                p = outer->next;
                                continue;
                            }
                            sym = p->sym;
                        }
                        for (; sym; sym = sym->field_10) {
                            if (sym->field_3c | bits)
                                NColDdsDeleteCand(sym);
                        }
                        p = p->next;
                        if (!p && outer) {
                            p = outer->next;
                            outer = 0;
                        }
                    }
                } else {
                    for (tagSYM *sym = ((tagSYM *)t->field_24)->field_c; sym; sym = sym->field_10) {
                        if (sym->field_3c | bits)
                            NColDdsDeleteCand(sym);
                    }
                }
                if (!NColDdsRemaining())
                    return;
            }
            for (Tuple *u = s->src; u; u = u->next)
                live.w |= NColDdsGetLeafBits(u);
        }
    }
}
