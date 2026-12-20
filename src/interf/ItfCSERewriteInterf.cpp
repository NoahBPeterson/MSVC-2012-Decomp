// Gives every indirect reference that has equal-offset partners a fresh value PAS (interf.obj).
#include "internal.h"

extern __declspec(thread) int tls_index;
extern __declspec(thread) struct EqIndirNode **tls_ecc8; // the table of records (see ItfCSERememberEqIndir)
extern __declspec(thread) unsigned tls_eccc;             // records used

// The tuple as this code reads it: the size bits at 0x10, the PAS at 0x28.
struct RwTuple {
    char pad_0[0x10];
    unsigned flags;
    char pad_14[0x14];
    unsigned pas;
    unsigned short Size() const { return (unsigned short)flags & 0xfff; }
};

struct EqIndirNode {
    Tuple *tuple;
    RwTuple *indir;
    int diff;
    EqIndirNode *next;
    EqIndirNode *same;
};

unsigned __fastcall ItfPureNewValuePas(unsigned a, unsigned b);
unsigned __fastcall ItfNewPAS(unsigned pas, long delta, unsigned extra);

// @ 0x10199d80 layout same instructions; the original puts the skip and loop-continue blocks in profile order (6 bytes of jumps differ). Size() as an inline unsigned short getter gives the and ax,cx form
void __fastcall ItfCSERewriteInterf()
{
    for (unsigned i = 0; i < tls_eccc; i++) {
        EqIndirNode *head = tls_ecc8[i];
        if (!head->next && !head->same)
            continue;
        RwTuple *t = head->indir;
        unsigned pas = ItfPureNewValuePas(t->pas, t->Size());
        for (EqIndirNode *n = tls_ecc8[i]; n; n = n->next) {
            n->indir->pas = pas;
            for (EqIndirNode *m = n->same; m; m = m->next)
                m->indir->pas = ItfNewPAS(pas, m->diff, t->Size());
        }
    }
}
