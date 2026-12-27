#include "context.h"

struct RegInfo {
    char pad[0x20];
    unsigned number;                // +0x20
};
struct tagSYM {
    char pad[8];
    unsigned char kind;             // +8, 1: a register
    char pad2[3];
    RegInfo *info;                  // +0xc
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind;
    char pad[3];
    unsigned type;                  // +0x10
    char pad2[0x14];
    tagSYM *reg;                    // +0x28
    char pad3[4];
    Tuple *src;                     // +0x30
    Tuple *dst;                     // +0x34
};

int PpSsaCanRewrite(Tuple *t, Tuple *src, Tuple *dst);

static __forceinline bool IsRegister(Tuple *t)
{
    return t->kind == 1 && t->reg && t->reg->kind == 1;
}

static __forceinline bool HasSize(Tuple *t, unsigned short size)
{
    unsigned short own = (unsigned short)t->type & 0xfff;
    return size == own;
}

// A move from another register into eax (register 1), which a short sign extension can replace.
// @ 0x1019a0e0 forced 0,1,3,4,5,6,7,8,9,13,14,10,11,12,2~
int PpSsaTrySignExtendA(Tuple *t, Tuple **out)
{
    if (tlsContext.profileMode == 1)
        return 0;
    if (!HasSize(t, 8) && !HasSize(t, 4))
        return 0;
    if (IsRegister(t->dst) && IsRegister(t->src) && t->dst->reg->info->number == 1 && t->src->reg->info->number != 1
        && PpSsaCanRewrite(t, t->src, t->dst)) {
        *out = t;
        return 1;
    }
    return 0;
}
