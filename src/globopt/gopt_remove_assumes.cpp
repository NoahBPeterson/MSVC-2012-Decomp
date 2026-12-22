// Removing assume tuples from the instruction stream during global optimisation.
// Walks every tuple of the function and drops the ones that are assumptions.
// @ 0x10155fc0 open 88%
#include "flowblocks.h"

extern "C" unsigned long __readfsdword(unsigned long offset);
extern int tls_index;                  // plain global: the module's TLS slot index

void GoptRemove(Tuple *t);             // 0x10156ee0, void __fastcall
void SymSetSyDef(tagSYM *sym, Tuple *unused); // 0x101137a0, void __fastcall
tagSYM *HshEnterAssign(Tuple *t, unsigned char flag); // 0x100d8d20, __fastcall

struct tagSYM {
    char pad_0[0xc];
    void *field_0c;                    // 0xc
    char pad_10[8];                    // 0x10-0x17
    void *field_18;                    // 0x18
};

struct tagSymInner {
    char pad_0[0x10];
    void *field_10;                    // 0x10
};

void GoptRemoveAssumes(tagFUNC *func)
{
    tagFLOWGRAPH *graph = func->graph;
    Tuple *end = graph->last->last;            // last block's last tuple
    Tuple *t = graph->first->marker->next;     // first block's first instruction
    if (t == end)
        return;
    int tls_slot = tls_index;            // the original keeps the TLS slot in ebx across the flags
    for (;;) {
        Tuple *next = t->next;
        if (t->opcode == 0x58d || t->opcode == 0x58e) {
            Tuple *dst = t->dst;
            if (dst) {
                if (((1u << dst->kind) & 6) != 0) {
                    tagSYM *sym = dst->sym;
                    if (sym->field_18) {
                        Tuple *found = 0;
                        Tuple::FindUse(t, &found);
                        if (found && found->opcode == 0x577) {
                            Tuple::Remove(found, 0);
                            Tuple::RemoveDst(t, dst);
                            dst = 0;
                        }
                    }
                }
                if (dst) {
                    Tuple *u = Tuple::MakeUnary(
                        0x510, *(TupleType *)&t->dst, *(Tuple **)&t->type,
                        t->src, Tuple::InsertBefore, t);
                    dst = u->dst;
                    if (((1u << dst->kind) & 6) != 0) {
                        tagSYM *sym = dst->sym;
                        if (sym->field_18) {
                            tagSymInner *inner = (tagSymInner *)sym->field_0c;
                            if (inner->field_10 == 0)
                                sym->field_18 = 0;
                            else
                                SymSetSyDef(sym, 0);
                        }
                    }
                    HshEnterAssign(u, 1);
                }
            }
            {
                Tuple *prev = Tuple::FindPrevInstrBB(t);
                Tuple *nxt = 0;
                if (!prev)
                    nxt = Tuple::FindNextInstrBB(t);
                if (!prev && !nxt)
                    *(unsigned char *)((char *)((void **)__readfsdword(0x2c))[tls_slot] + 0xde50) = 1;
                GoptRemove(t);
                *(unsigned char *)((char *)((void **)__readfsdword(0x2c))[tls_slot] + 0xde65) = 1;
            }
        } else if (((unsigned char *)(&t->field_24))[1] == 0x12) {
            GoptRemove(t);
            *(unsigned char *)((char *)((void **)__readfsdword(0x2c))[tls_slot] + 0xde65) = 1;
        }
        t = next;
        if (next == end)
            return;
    }
}
