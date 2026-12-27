// Marks the definition a dereferenced by-reference parameter stands for, so that the alias analysis sees the use.
#include "context.h"
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
struct tagCALLGRAPHNODE;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
#pragma pack(push, 1)
struct tagSYMBOL { char field_0[0x3b]; unsigned storage : 5; unsigned rest : 27; };
#pragma pack(pop)
struct tagBASE { char field_0[0x10]; int field_10; };
struct tagSYM { int field_0; tagSYMBOL *symbol; unsigned char kind; unsigned char flags; unsigned char field_a[2]; tagBASE *base; };
#pragma pack(push, 4)
struct tagSBV { unsigned first; unsigned __int64 bits; tagSBV *next; };
#pragma pack(pop)
struct tagBV;
extern const unsigned __int64 BIT_masks[64];
unsigned ItfGetDummyDefNo(tagSYM *);
tagSBV *SbvGetOrAddNode(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);

// @ 0x100d36e0 forced 0,2,3,1,4,5,6,8,10,11,9,7,12,13; frame align pad; counts entry=1000 fill; speed off
void ItfMarkParamDeref(tagSYM *sym)
{
    if (!CGnodes.value || tlsContext.tls_dd00)
        return;
    if (sym->kind != 5 || !(sym->flags & 8) || sym->base->field_10)
        return;
    unsigned storage = sym->symbol->storage;
    if (storage != 3 && storage != 0xc && storage != 4)
        return;
    if (((unsigned char &)tlsContext.tls_ec90) & 1)
        SbvSetBit(tlsContext.tls_ec94, ItfGetDummyDefNo(sym));
    if (((unsigned char &)tlsContext.tls_ec90) & 2) {
        unsigned number = ItfGetDummyDefNo(sym);
        tagSBV *node = SbvGetOrAddNode(tlsContext.tls_ec98, number);
        node->bits |= BIT_masks[number & 0x3f];
    }
}
