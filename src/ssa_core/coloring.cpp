// build: /O2
#include "block.h"
#include "tuple.h"
#include "context.h"


struct tagBESYMTAB {
    char field_0[0x10];
    void *head_10;
};


struct tagFUNC {
    char field_0[8];
    tagBLOCK **blocks;
};

// @ 0x10178fe0 forced 0,1,2,3,4,5,6,7,8,9,10,12,13,14,11; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; reg _b$1 ecx; shrinkwrap off
void SsaColor(tagFUNC *func)
{
    tlsContext.tls_114e4 = 0;
    tagBESYMTAB *state = tlsContext.symtab;
    for (void *b = state->head_10; b; b = *(void **)b) {
        for (unsigned char *e = (unsigned char *)b + 0xc;
             e < *(unsigned char **)((char *)b + 4); e += 0x64) {
            if (e[8] == 0x10)
                continue;
            *(int *)(e + 0x58) = 0;
        }
    }
    for (tagBLOCK *block = *func->blocks; block; block = block->next) {
        Tuple *last = block->last;
        Tuple *t = block->first->next;
        while (t != last) {
            Tuple *next = t->next;
            if (t->flags & 1) {
                unsigned op = t->opcode;
                if (op == 0x529 || op == 0x52a)
                    Tuple::Remove(t, 0);
            }
            t = next;
        }
        block->flags &= ~2;
    }
}
