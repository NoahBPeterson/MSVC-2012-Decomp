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

static __forceinline bool IsCycleOperand(Tuple *t)
{
    if (NoCodeGenPass.value)
        return t->kind == 1 || (t->kind == 2 && (((GCIndirSym *)t->sym)->flags_44 & 4));
    if (t->kind == 1)
        return true;
    if (t->kind != 2)
        return false;
    GCIndirSym *s = (GCIndirSym *)t->sym;
    return !s->info_c->field_10 &&
        (s->byte_8 == 4 || s->byte_8 == 5 || s->byte_8 == 3 || s->byte_8 == 6) &&
        (!(s->flags_9 & 2) || !(s->flags_a & 0x80));
}

// @ 0x10089ad0 open 84% layout: the NoCodeGenPass path, repeated kind tests and recursive call are placed differently
void LurGatherCycle(tagLOOP *loop, Tuple *t)
{
    unsigned char &mark = *(unsigned char *)&t->field_24;
    if (mark) {
        LurPushInstr(t);
        return;
    }
    mark = 1;
    LurPushInstr(t);
    for (Tuple *src = t->src; src; src = src->next) {
        // Kind 2 still follows its definition when the indirect-base test fails.
        if (!IsCycleOperand(src) && src->kind != 2)
            continue;
        Tuple *link = src->prev;
        if (!link || !link->prev || link->prev->kind == KIND_SSA_DEF)
            continue;
        Tuple *header = link->prev;
        while (header->kind != KIND_BLOCK)
            header = header->prev;
        GCBlock *block = (GCBlock *)header->field_28;
        if (block && block->field_ac == loop)
            LurGatherCycle(loop, link->prev);
    }
}
