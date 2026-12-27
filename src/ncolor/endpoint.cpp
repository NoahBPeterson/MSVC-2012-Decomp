// Whether a physical register can be used at a lifetime's end point.
#include "context.h"

// A block as read here: bit 0 of flags at 0xd, the instruction list at 0x34.
struct tagBLOCK {
    char pad[0xd];
    unsigned char flags;                            // 0xd
    char pad_0e[0x26];
    void *field_34;                                 // 0x34
};

struct tagSYM;
struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *field_4;                                // 0x4
};

class Tuple {
public:
    static Tuple *FindDstSym(Tuple *t, tagSYM *sym);
};

int NColPhysregInOprList(Tuple *t, unsigned block, tagSYM *sym);

// Reached through the address of the thread's state, which the assumption keeps in a register of its own
// (docs/codegen.md, "Thread-local state").
static __forceinline tagBLOCK **&State_f654()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return ((tagBLOCK **&)state->tuples);
}

// @ 0x101925c0 forced 0,1,2,4,5,3
int NColCanUsePhysregAtEndPoint(unsigned block, tagSYM *sym, tagNCOLLIFETIME *life)
{
    tagBLOCK *b = State_f654()[block];
    if ((b->flags & 1) && NColPhysregInOprList((Tuple *)b->field_34, block, sym)) {
        if (Tuple::FindDstSym((Tuple *)b, life->field_4))
            return 0;
    }
    return 1;
}
