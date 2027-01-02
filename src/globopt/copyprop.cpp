extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// Copy propagation: which expressions can be copied into which.
#include "globopt.h"
#include "accessors.h"

extern int IMetaIsByRefOrPinned(tagCORSIG *sig);
extern int IMetaIsPtrOrByRef(tagCORSIG *sig);
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

// @ 0x101c35f0 exact
unsigned char GoptWvmCanCopyProp(Tuple *t, Tuple *src)
{
    if (t->kind == 0xe) {
        if (!src || src->src->kind != 4 ||
            (((tagSYM *)src->src->field_24)->flags_20 & 0x440))
            return 0;
        return 1;
    }
    if (!src || src->kind != 0xe)
        return 1;
    {
        tagSYM *sym = (tagSYM *)t->dst->field_24;
        return !WvmSymRequiresIndir(sym);
    }
}

// The fields of a signature through accessors with an assertion (accessors.h). Invented: with them, the symbol gets the
// original's register.
CHECKED_READ(field_20)
CHECKED_READ(field_55)

// @ 0x101c36d0 exact
unsigned char GoptWvmCanCopyPropValue(tagSYM *a, tagSYM *b, Tuple *t)
{
    unsigned base = (a->type.bits >> 12) & 0x1f;
    if (base == 6 || base == 7) {
        unsigned base2 = (b->type.bits >> 12) & 0x1f;
        if (base2 != 6 && base2 != 7)
            return 0;
    }
    unsigned char kind = t->kind;
    if (kind == 3) {
        tagSYM *s = (tagSYM *)t->field_24;
        if (s->field_a & 0x40)
            return 0;
    }
    if ((b->field_a & 0x40) && kind == 2) {
        tagSYM *s = (tagSYM *)t->field_24;
        if (s->field_a & 0x40) {
            tagCORSIG *sig2 = (tagCORSIG *)b->symbol_p;
            tagCORSIG *sig1;
            if (sig2 && (sig1 = (tagCORSIG *)s->symbol_p) != 0) {
                if ((Read_field_20(sig1) & 0x2000000) && (Read_field_20(sig2) & 0x2000000)) {
                    if (!IMetaIsByRefOrPinned((tagCORSIG *)Read_field_55(sig1)) &&
                        IMetaIsByRefOrPinned((tagCORSIG *)Read_field_55(sig2)))
                        return 0;
                }
            }
        }
    }
    // Reload the tuple kind after the signature probes.
    kind = t->kind;
    if (kind == 7 && (t->flags & 0x80))
        return 0;
    if (FWvmSafe.value && kind == 7 && b->symbol_p) {
        tagCORSIG *sig = (tagCORSIG *)b->symbol_p;
        if (sig->field_55 && IMetaIsPtrOrByRef((tagCORSIG *)sig->field_55))
            return 0;
    }
    return 1;
}
