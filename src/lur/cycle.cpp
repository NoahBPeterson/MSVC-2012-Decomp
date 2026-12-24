// LurGatherCycle: mark the tuples of a cycle and recurse into nested cycles.

#include "lur.h"

class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

struct GCBlock { char pad_0[0xac]; void *field_ac; };  // 0xac

// The part of a loop symbol's record read by the indirect-base tests.
struct GCIndirSym {
    char pad_0[8];
    unsigned char byte_8;
    unsigned char flags_9;
    unsigned char flags_a;
    char pad_b;
    struct GCIndirInfo *info_c;
    char pad_10[0x44 - 0x10];
    unsigned char flags_44;
};
struct GCIndirInfo { char pad_0[0x10]; int field_10; };

void __fastcall LurPushInstr(Tuple *t);
void __fastcall LurGatherCycle(tagLOOP *loop, Tuple *t);

// volatile: the original reads these fields again at every use.
static __forceinline unsigned char StorageOf(GCIndirSym *s) { return *(volatile unsigned char *)&s->byte_8; }
static __forceinline Tuple *PrevOf(Tuple *t) { return *(Tuple *volatile *)&t->prev; }
static __forceinline unsigned char MarkOf(Tuple *t)
{
    unsigned char mark = *(unsigned char *)&t->field_24;
    __assume(t != 0);
    return mark;
}

static __forceinline bool IsCycleOperand(Tuple *t, unsigned char kind)
{
    if (NoCodeGenPass.value)
        return kind == 1 || (kind == 2 && (((GCIndirSym *)t->sym)->flags_44 & 4));
    if (kind == 1)
        return true;
    if (kind != 2)
        return false;
    GCIndirSym *s = (GCIndirSym *)t->sym;
    return !s->info_c->field_10 &&
        (StorageOf(s) == 4 || StorageOf(s) == 5 || StorageOf(s) == 3 || StorageOf(s) == 6) &&
        (!(s->flags_9 & 2) || !(s->flags_a & 0x80));
}

// @ 0x10089ad0 forced 0,1,22,23,24,32,10,2,3,6,11,12,13,14,25,26,28,8,9,19,20,21,4,5,29,30,31,33,34,17,18,27~/7,15,16; frame align pad; speed off; counts entry=1000 bi@17.0=0:0:0 bi@53.0=0:0:0 fill; copyprop L11#3 off; reg _header$1 ecx
void LurGatherCycle(tagLOOP *loop, Tuple *t)
{
    if (MarkOf(t)) {
        LurPushInstr(t);
        return;
    }
    *(unsigned char *)&t->field_24 = 1;
    LurPushInstr(t);
    for (Tuple *src = t->src; src; src = src->next) {
        // Kind 2 still follows its definition when the indirect-base test fails.
        unsigned char kind = src->kind;
        if (!IsCycleOperand(src, kind) && kind != 2)
            continue;
        Tuple *link = src->prev;
        if (!link || !PrevOf(link))
            continue;
        Tuple *header = PrevOf(link);
        if (header->kind == KIND_SSA_DEF)
            continue;
        while (header->kind != KIND_BLOCK)
            header = header->prev;
        GCBlock *block = (GCBlock *)header->field_28;
        if (block && block->field_ac == loop)
            LurGatherCycle(loop, PrevOf(link));
    }
}
