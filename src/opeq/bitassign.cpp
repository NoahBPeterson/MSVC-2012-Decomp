// Bit-assignment rewriting in the operator-equality pass.
#include "tuple.h"
#include "func.h"

struct OpeqBody { char pad[0x1c]; Tuple *first; };
struct OpeqFInner { OpeqBody *body; };

unsigned char __fastcall MscAvoidGlobalRefetching(Tuple *t);
void __fastcall OpeqTryBitAssignRewrite(Tuple *a, Tuple *b);

// @ 0x1009a970 forced 0,1,2,7,8,9,3,4,5,6
void __fastcall OpeqBitAssigns(tagFUNC *f)
{
    Tuple *t = ((OpeqFInner *)f->entry_8)->body->first;
    while (t) {
        Tuple *next = t->next;
        if (t->opcode == 0x510
         && t->dst->kind == 6
         && !MscAvoidGlobalRefetching(t->dst)
         && t->prev->opcode == 0x532)
            OpeqTryBitAssignRewrite(t, t->prev);
        t = next;
    }
}
