// Rebuild the alias sets shared by equivalent expressions and their offsets.
#include "tuple.h"
#include "context.h"

struct CseRef {
    int field_0;
    Tuple *tuple;
    long delta;
    CseRef *next;
    CseRef *offsets;
};

unsigned ItfPureNewValuePas(unsigned, unsigned);
unsigned ItfNewPAS(unsigned, long, unsigned);

// @ 0x10199d80 forced 0,14,1,2,3,12,13,4,5,9,10,11,6,7,8
void __fastcall ItfCSERewriteInterf()
{
    for (unsigned i = 0; i < tlsContext.refCount; ++i) {
        CseRef *first = tlsContext.tls_ecc8[i];
        if (first->next || first->offsets) {
            Tuple *t = first->tuple;
            unsigned short size = (unsigned short)t->type.bits & 0xfff;
            unsigned pas = ItfPureNewValuePas(t->field_28, size);
            for (CseRef *r = tlsContext.tls_ecc8[i]; r; r = r->next) {
                r->tuple->field_28 = pas;
                for (CseRef *d = r->offsets; d; d = d->next) {
                    unsigned short bytes = (unsigned short)t->type.bits & 0xfff;
                    d->tuple->field_28 = ItfNewPAS(pas, d->delta, bytes);
                }
            }
        }
    }
}
