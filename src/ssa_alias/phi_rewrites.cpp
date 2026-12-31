// SSA phi and use-list rewrites.
#include "tuple.h"
#include "context.h"

struct tagBLOCK { int field_0; int field_4; Tuple *field_8; };
enum tagMEMPOOL { MP_1b = 0x1b };


// Build a phi for a simple definition: one copy of the original for each use, then a final definition.
// @ 0x10112650 exact
Tuple *SsaOptMakeSimplePhiNode(Tuple *t1, tagBLOCK *block)
{
    Tuple *phi = Tuple::MakePhi(t1->type);
    phi->field_14 = 0;
    phi->field_2c = (int)block;
    *(unsigned char *)&phi->field_24 = 0;
    Tuple *p = block->field_8;
    while (p) {
        Tuple *copy = Tuple::Copy(t1, MP_1b);
        copy->field_14 = 0;
        copy->prev = 0;
        Tuple::AppendSrc(phi, copy);
        p = p->next;
    }
    Tuple *last = Tuple::Copy(t1, MP_1b);
    last->field_14 = 0;
    last->prev = 0;
    Tuple::AppendDst(phi, last);
    return phi;
}

struct SsaUse {
    Tuple *sym;                     // 0x00
    int field_4;                    // 0x04
};
struct SsaDefUses {
    unsigned count;                 // 0x00
    unsigned capacity;              // 0x04
    SsaUse *list;                   // 0x08
};
extern "C" __declspec(dllimport) void *__cdecl memmove(void *dst, const void *src, unsigned n);

// Remove one use from the thread's per-definition use list, shifting the tail down.
// @ 0x1019b520 forced 0,2,1,3
void __fastcall SsaRemoveUse(unsigned int index, Tuple **t)
{
    SsaDefUses *def = &tlsContext.uses[index];
    unsigned count = def->count;
    SsaUse *uses = def->list;
    unsigned i = 0;
    SsaUse *p = uses;
    for (;;) {
        if (p->sym == (Tuple *)t)
            break;
        ++i;
        ++p;
    }
    memmove(p, p + 1, (count - i - 1) * sizeof(SsaUse));
    def->count = count - 1;
}
