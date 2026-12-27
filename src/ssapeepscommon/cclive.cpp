// Condition-code liveness check: does any later tuple conflict with the live condition codes?
#include "context.h"

struct tagSYM;

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    char pad[0x12];                 // 0x0e..0x1f
    static Tuple *__fastcall FindSrcRegInterf(Tuple *, tagSYM *);
    static Tuple *__fastcall FindDstRegInterf(Tuple *, tagSYM *);
};

// @ 0x1008e130 exact
int __fastcall PpCcLiveAtTuple(Tuple *t)
{
    for (Tuple *p = t->next; p; p = p->next) {
        if (p->kind == 0x1a)
            return 0;
        if (p->flags & 1) {
            tagSYM *sym = (tagSYM *)(((char *&)tlsContext.registers) + 0x89e4);
            if (Tuple::FindSrcRegInterf(p, sym))
                return 1;
            if (Tuple::FindDstRegInterf(p, sym))
                return 0;
        }
    }
    return 0;
}
