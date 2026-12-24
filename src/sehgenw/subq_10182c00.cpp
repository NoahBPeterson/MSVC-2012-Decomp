// @ 0x10182c00 forced 0,1,2,3,4,5,6,7,8,12,13,14,15,17,19,20,10,11,9,18,16/21; copyprop L30#1 off; counts entry=1000 bi@25.0=0:0:0 fill; speed off; reg _lc$1 ecx
// WvmEhRealignClauses from sehgenw.obj (also in the 2005 compiler, sehgenw.c 10c8d2f0): for each
// EH try marker, move the handler code out to where its clauses need it.
#include "tuple.h"

struct tagFUNC;
struct tagFG;
struct tagBLOCK;
struct AUX;
struct EHCATCH;
struct EHCLAUSE;
struct tagLABEL;

struct tagFUNC {
    char field_0[8];
    tagFG *fg;                                  // 8
};
struct tagG {
    void *first;                                // 0
};
struct tagFG {
    tagG g;
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                               // 0x1c
};
struct AUX {
    char field_0[0x10];
    struct EHTRY *f0c;                          // 0x10
};
struct EHCATCH {
    EHCATCH *next;                              // 0
    char field_4[0xc];
    tagLABEL *label;                            // 0x10
    char field_14[0xc];
    Tuple *scopeExit;                           // 0x20
};
struct EHCLAUSE {
    char field_0[4];
    tagLABEL *label;                            // 4
    char field_8[8];
    Tuple *scopeExit;                           // 0x10
};
struct EHTRY {
    char field_0[0x20];
    EHCATCH *catches;                           // 0x20
    char field_24[0x1c];
    EHCLAUSE *finally;                          // 0x40
    char field_44[4];
    Tuple *scopeExit;                           // 0x48
};
#pragma pack(push, 1)
struct tagLABEL {
    char field_0[0x37];
    Tuple *tuple;                               // 0x37
};
#pragma pack(pop)

// The original's call has h in ecx, the label in edx and the after tuple on the stack.
void __fastcall WvmEhMoveCodeOut(Tuple *h, Tuple *lab, Tuple *after);

void __fastcall WvmEhRealignClauses(tagFUNC *f)
{
    Tuple *t;

    for (t = ((tagBLOCK *)f->fg->g.first)->first; t; t = t->next) {
        if (t->opcode == 0x57d) {
            EHTRY *tr = ((AUX *)t->field_3c)->f0c;
            Tuple *h = Tuple::FindNextLabelOrInstr(tr->scopeExit);
            if (tr->finally != 0) {
                Tuple *lab = tr->finally->label->tuple;
                if (h != lab)
                    WvmEhMoveCodeOut(h, lab, tr->finally->scopeExit);
            } else {
                EHCATCH *c = tr->catches;
                EHCATCH *lc = c;
                Tuple *after;
                while (lc->next)
                    lc = lc->next;
                after = lc->scopeExit;
                if (after->kind != 0 && after->kind < 0x20) {
                    do {
                        Tuple *lab = c->label->tuple;
                        if (h != lab)
                            WvmEhMoveCodeOut(h, lab, after);
                        EHCATCH *next = c->next;
                        if (next) {
                            h = Tuple::FindNextLabelOrInstr(c->scopeExit);
                            next = c->next;
                        }
                        c = next;
                    } while (c);
                }
            }
        }
    }
}
