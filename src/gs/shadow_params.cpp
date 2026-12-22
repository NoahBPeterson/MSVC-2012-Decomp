// build: ltcg
#include "tuple.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
enum tagMEMPOOL { FunctionPool = 8 };
struct tagBV { void *head; unsigned char pool; };
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;
    unsigned char kind, field_9, flags, field_b;
    tagSYM *equiv;
    char field_10[16];
    unsigned long number;
    char field_24[0x14];
    int field_38, field_3c, field_40;
    tagBV *shadowParams;
    char field_48[0x1c];
};
struct SymbolChunk {
    SymbolChunk *next;
    tagSYM *end;
    int field_8;
    tagSYM symbols[1];
};
struct SymbolPool { char field_0[0x10]; SymbolChunk *chunks; };
// Keep the symbol store before the TLS head load when linking a new parameter.
struct ParamList { ParamList *next; tagSYM *volatile sym; };
#pragma pack(push, 1)
struct tagSYMBOL { char field_0[0x20]; unsigned flags; char field_24[0x17]; unsigned type; };
#pragma pack(pop)
struct tagFUNC { tagSYMBOL *symbol; };
struct ThreadState {
    char field_0[0xf5e4];
    ParamList *volatile params;
    tagBV *set;
    char field_f5ec[0x11534 - 0xf5ec];
    SymbolPool *symbols;
};
__declspec(thread) ThreadState tls_0;

// The linked pointer test preserves edx on the path that skips allocation.
__declspec(noinline) int GSIsPtr(tagSYM *s)
{
    if (s->flags & 8)
        return 1;
    tagSYMBOL *symbol = s->equiv->symbol;
    if (!symbol)
        return 0;
    unsigned type = symbol->type & 31;
    return type == 3 || type == 4 || type == 12;
}
void SbvSetBit(tagBV *, unsigned long);
tagBV *BvAllocPbv(tagMEMPOOL);
char *getmem(unsigned, unsigned);
static __forceinline tagBV *NewSet()
{
    tagBV *set = BvAllocPbv(FunctionPool);
    set->pool = FunctionPool;
    return set;
}

// @ 0x10051040 forced 0,6,7,8,14,9,11,12,13,1,5,2,4,3,15,10; reg t359 ebx; reg s edi; reg chunk ecx
void GSInitShadowParams(tagFUNC *func, Tuple *entry)
{
    unsigned special = func->symbol->flags & 0x40;
    for (SymbolChunk *chunk = tls_0.symbols->chunks; chunk; chunk = chunk->next) {
        for (tagSYM *symbol = chunk->symbols; symbol < chunk->end; ++symbol) {
            if (symbol->kind != 0x10) {
                symbol->field_3c = 0;
                symbol->field_38 = 0;
                symbol->shadowParams = 0;
                symbol->field_40 = 1;
            }
        }
    }
    tls_0.params = 0;
    _ReadWriteBarrier(); // Keep the list stores ahead of the following loads.
    for (Tuple *p = entry->parameters; p; p = p->next) {
        tagSYM *s = p->sym->equiv;
        if (special && !p->next)
            break;
        if (GSIsPtr(s)) {
            s->shadowParams = NewSet();
            SbvSetBit(s->shadowParams, s->number);
            ParamList *item = (ParamList *)getmem(FunctionPool, sizeof(ParamList));
            item->sym = s;
            item->next = tls_0.params;
            tls_0.params = item;
        }
    }
    tagBV *set = NewSet();
    _ReadWriteBarrier();
    tls_0.set = set;
}
