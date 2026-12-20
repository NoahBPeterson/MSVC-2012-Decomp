// Records, for each indirect reference in a run of tuples, the symbol offsets that differ by a constant.
#include "internal.h"

extern __declspec(thread) int tls_index;
extern __declspec(thread) unsigned tls_ec60;             // the index limit for an indirect reference
extern __declspec(thread) struct EqIndirNode **tls_ecc8; // the table of records
extern __declspec(thread) unsigned tls_eccc;             // records used

struct EqIndirSym {
    char pad_0[8];
    unsigned char storage;                               // 3: a symbol with a known offset
    char pad_9[0x2f];
    int offset;
};

struct EqIndirNode {
    Tuple *tuple;
    Tuple *indir;
    int diff;
    EqIndirNode *next;
    EqIndirNode *same;
};

char *__fastcall getmem(unsigned pool, unsigned size);
int __fastcall ItfCSEConstDiff(int a, int b, int *diff);

// @ 0x100a4850 open 84% layout: original puts the kind==6 body and the cold ConstDiff-match block out of line (profile order); test al,6 vs and eax,6; tls_index load order
void __fastcall ItfCSERememberEqIndir(Tuple *first, Tuple *end)
{
    Tuple *t = first;
    for (;;) {
        if (t->flags & TUPLE_IS_INSTR) {
            int pass = 0;
            for (Tuple *p = t->dst;; p = p->next) {
                if (!p) {
                    if (pass++)
                        break;
                    p = t->src;
                    if (!p)
                        break;
                }
                if (p->kind != 6)
                    continue;
                Tuple *addr = p->src;
                if (!addr || !((1 << addr->kind) & 6))
                    continue;
                EqIndirSym *sym = (EqIndirSym *)addr->sym;
                if (sym->storage != 3)
                    continue;
                int offset = sym->offset;
                int index = p->field_28;
                if (index == 1 || (unsigned)index >= tls_ec60)
                    continue;
                EqIndirNode *node = (EqIndirNode *)getmem(8, 0x14);
                node->diff = 0;
                node->tuple = t;
                node->indir = p;
                unsigned i;
                int diff;
                for (i = 0; i < tls_eccc; i++) {
                    Tuple *q = tls_ecc8[i]->indir;
                    if (ItfCSEConstDiff(offset, ((EqIndirSym *)q->src->sym)->offset, &diff)) {
                        if (p->type.bits == q->type.bits && index == q->field_28)
                            break;
                    }
                }
                if (i == tls_eccc) {
                    if (tls_eccc == 0x400)
                        return;
                    tls_ecc8[tls_eccc] = node;
                    tls_eccc++;
                } else if (diff == 0) {
                    node->next = tls_ecc8[i];
                    tls_ecc8[i] = node;
                } else {
                    node->diff = diff;
                    node->next = tls_ecc8[i]->same;
                    tls_ecc8[i]->same = node;
                }
            }
        }
        if (t == end)
            return;
        t = t->next;
    }
}
