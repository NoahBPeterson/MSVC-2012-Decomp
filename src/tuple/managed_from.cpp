#include "module.h"
#include "context.h"
#include "symbol.h"
#include "tuple.h"

// Whether the kind of the tuple has a symbol (the file's own test, not the one in tuple.h).
static __forceinline bool KindHasSymbol(const Tuple *t) { return ((1u << t->kind) & 0xe) != 0; }

// @ 0x1008cac0 forced 0,4,5,6,7,9,10,11,12,13,14,8,1,2,3
void Tuple::SetManagedInfoFromTuple(Tuple *dst, Tuple *src)
{
    if (tlsContext.module->flags_398_u8 & 2) {
        dst->set_isGcPtrRef(src->flags >> 7);
        if (KindHasSymbol(src) && KindHasSymbol(dst))
            dst->sym->gcFlags = (dst->sym->gcFlags & ~0x40) | ((src->flags >> 1) & 0x40);
    } else {
        unsigned char value = (src->allocationFlags & 2) || (KindHasSymbol(src) && (src->sym->managed & 1));
        value &= 1;
        dst->allocationFlags = (dst->allocationFlags & ~2) | (value << 1);
        if (KindHasSymbol(dst))
            dst->sym->managed = (dst->sym->managed & ~1) | value;
        if (KindHasSymbol(src) && KindHasSymbol(dst))
            dst->sym->lifetime = src->sym->lifetime;
    }
}
