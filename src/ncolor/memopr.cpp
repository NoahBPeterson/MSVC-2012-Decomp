// Does any source of a tuple have a memory operand modified in a lifetime?
#include "tuple.h"

struct tagNCOLLIFETIME;
struct tagSYM;

int NColMemOprModifiedInLife(Tuple *, tagNCOLLIFETIME *, tagSYM *);

// @ 0x101874c0 forced 0,5,6,1,3,4,8,9,7,2; frame align pad
int NColAnySrcMemOprModifiedInLife(Tuple *t, tagNCOLLIFETIME *life, tagSYM *sym)
{
    for (Tuple *src = t->src; src; src = src->next) {
        unsigned char kind = src->kind;
        if (kind == 2 || kind == 6) {
            if (NColMemOprModifiedInLife(src, life, sym))
                return 1;
        }
    }
    return 0;
}
