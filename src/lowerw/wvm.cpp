#include "fesymbol.h"
#include "fleet/lowerw_s007.h"

// A CORSIG is a small header (a 4-byte field then a byte) in a pool allocation.
struct CorsigSmall {
    unsigned field_0;
    unsigned char field_4;
};

// @ 0x101f2cf0 forced frame align pad
void __fastcall WvmEmitVerifiableByrefError(const unsigned short *p, int flag)
{
    if (flag)
        warning(1, 0x321, p);
}

// @ 0x101f3100 exact
tagCORSIG *__fastcall WvmGetNativeIntSig(int x)
{
    CorsigSmall *sig = (CorsigSmall *)getmem(0, 5);
    sig->field_0 = 1;
    sig->field_4 = (unsigned char)((x != 4) ? 0x0a : 8);
    return (tagCORSIG *)sig;
}

// @ 0x101f31f0 forced frame align pad
tagCORSIG *__fastcall WvmGetTypeFromNewArray(Tuple *t)
{
    Tuple *a = t->src;
    Tuple *b = (Tuple *)a->field_24;
    Tuple *c = b->prev;
    Tuple *d = c->src;
    Tuple *e = (Tuple *)d->field_24;
    tagSYMBOL *type = (tagSYMBOL *)e->next;
    unsigned token = type->token;
    tagMOD *module = type->module;
    return IMetaGetTypeSigFromToken(module, token, 1, CET_ARRAY);
}

