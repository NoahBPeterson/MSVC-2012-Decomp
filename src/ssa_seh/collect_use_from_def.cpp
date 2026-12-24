// @ 0x101e53f0 open 90% regalloc: with speed off; counts entry=0 bi@13.0=0:0:0 bi@53.0=0:0:0 fill the original keeps the result in a frame slot (cached in ebx outside the store walk) and the use's destination in ebx, ours the reverse; its return 1 is placed last
// SsaSehCollectUseFromDef from ssa_seh.obj: collects the uses of a definition, following copies (0x529) into their
// own uses and stores of the same symbol back through further definitions; the bit vector stops cycles.
#include "tuple.h"

struct tagSYM {
    char field_0[8];
    unsigned char kind;                             // +8
    char field_9[0xf];
    int field_18;                                   // +0x18
    int field_1c;
    unsigned number;                                // +0x20
};

struct tagTUPLELIST {
    Tuple *tup;
    tagTUPLELIST *next;
};

struct SsaUse { void *sym; Tuple *use; };
struct SsaDefUses { unsigned count; unsigned capacity; SsaUse *list; };
// The thread's block: the use lists of the definitions are at 0x114cc.
#pragma pack(push, 1)
struct TlsState {
    char pad[0x114cc];
    SsaDefUses *uses;
};
#pragma pack(pop)
extern __declspec(thread) TlsState tls_0;

#define DefNumber(t) ((unsigned)(t)->field_14 >> 2)
#define Uses(t) (tls_0.uses[DefNumber(t)])
extern const unsigned long RegAttrib[];

unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
void __fastcall SsaAccumulate(Tuple *t, tagTUPLELIST **list, int *count);

int __fastcall SsaSehCollectUseFromDef(Tuple *def, tagTUPLELIST **list, tagBV *visited, int *count)
{
    unsigned number = DefNumber(def);
    int found = 0;
    if (SbvTestBit(visited, number))
        return 1;
    SbvSetBit(visited, number);
    for (unsigned i = 0; i < Uses(def).count; i++) {
        Tuple *use = Uses(def).list[i].use;
        if (use->opcode == 0x529) {
            found |= SsaSehCollectUseFromDef(use->dst, list, visited, count);
            continue;
        }
        SsaAccumulate(use, list, count);
        Tuple *dst = use->dst;
        if (!dst || !((1 << dst->kind) & 0x66))
            continue;
        if (dst->kind == 1 && dst->reg && dst->reg->kind == dst->kind && (RegAttrib[dst->reg->number] & 4))
            continue;
        for (unsigned j = 0; j < Uses(dst).count; j++) {
            Tuple *store = Uses(dst).list[j].use;
            if (store->opcode != 0x510 && store->opcode != 0x525)
                continue;
            Tuple *target = store->dst;
            if (target->kind != 2) {
                if (!((1 << target->kind) & 6))
                    continue;
                if (target->sym->kind != 3 || target->sym->field_18 != 0)
                    continue;
            }
            if (target->sym == def->sym)
                found |= SsaSehCollectUseFromDef(target, list, visited, count);
        }
    }
    return found;
}
