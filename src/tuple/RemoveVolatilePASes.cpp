// tuple.obj: take the volatile pseudo-statements off an instruction.
#include "operand_lists.h"

extern __declspec(thread) int tls_ec38;

// Remove every volatile pseudo-statement (kind 0xb) from the sources of t when fromSrc is set, else from its
// destinations.
// @ 0x100994b0 open 84% frame: the original reserves a dead 4-byte stack slot (push ecx / pop ecx) and lays the two RemoveSrc/RemoveDst call blocks out of line after ret (profile order)
void __fastcall Tuple::RemoveVolatilePASes(Tuple *t, int fromSrc)
{
    if (!tls_ec38)
        return;
    Tuple *p, *next;
    if (fromSrc) {
        for (p = t->src; p; p = next) {
            next = p->next;
            if (p->kind == 0xb && (p->operandFlags & 0x100))
                RemoveSrc(t, p);
        }
    } else {
        for (p = t->dst; p; p = next) {
            next = p->next;
            if (p->kind == 0xb && (p->operandFlags & 0x100))
                RemoveDst(t, p);
        }
    }
}
