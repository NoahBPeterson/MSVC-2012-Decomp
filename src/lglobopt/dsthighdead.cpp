// Computing the high dead bits of a tuple's destination.
#include "tuple.h"
#include "context.h"

struct Use {
    Use *next;
    Tuple *leaf;
    Tuple *user;                // the instruction the leaf is in
};

unsigned __fastcall LmdComputeSrcHighDead(Tuple *, Tuple *);

// @ 0x101994b0 forced 0,1,2,3,4,6,7,9,5~,8; reg t205 ecx; reg _cache$1 eax; swap 24
unsigned __fastcall LgoGetDstHighDead(Tuple *t)
{
    unsigned idx = (unsigned)t->field_14 >> 2;
    if (tlsContext.tls_ed14[idx] == 0xff) {
        unsigned result = 0x40;
        Use *p = (Use *)tlsContext.chains[idx];
        while (p) {
            unsigned d = LmdComputeSrcHighDead(p->user, p->leaf);
            if (result >= d)
                result = d;
            if (!result)
                break;
            p = p->next;
        }
        tlsContext.tls_ed14[idx] = (unsigned char)result;
        return result;
    }
    unsigned char *cache = tlsContext.tls_ed14;
    __assume(cache != 0); // Keeps this read apart from the one in the test.
    return cache[idx];
}
