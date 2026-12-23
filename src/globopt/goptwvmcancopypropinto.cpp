// Copy propagation: which expressions can be copied into which.
#include "globopt.h"

template<class T, class V> class AccessControlled { public: T value; };

static __forceinline bool IsRef(Tuple *x) { int base = x->type.BaseType(); return base == 6 || base == 7; }
// @ 0x101c3640 exact
unsigned char GoptWvmCanCopyPropInto(Tuple *t, Tuple *src)
{
    unsigned char kind = src->kind;
    if (kind == 6 && IsRef(src) && t->opcode != 0x525)
        return 0;
    if (src->kind == 2) {
        tagSYM *sym = (tagSYM *)src->field_24;
        if (sym != sym->field_c && IsRef(src) && t->opcode != 0x525)
            return 0;
    }
    if (t->opcode == 0x510) {
        int base = ((Tuple *)t->dst)->type.BaseType();
        if ((base == 6 || base == 7) && ((1u << kind) & 0x18) &&
            ((Tuple *)t->src)->kind != 6)
            return 0;
    }
    return 1;
}
