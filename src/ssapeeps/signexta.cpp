#include "symbol.h"
#include "tuple.h"
#include "context.h"

struct RegInfo {
    char pad[0x20];
    unsigned number;                // +0x20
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
    if (IsRegister(t->dst) && IsRegister(t->src) && t->dst->reg->info_c->number == 1 && t->src->reg->info_c->number != 1
        && PpSsaCanRewrite(t, t->src, t->dst)) {
        *out = t;
        return 1;
    }
    return 0;
}
