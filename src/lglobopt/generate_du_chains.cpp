// Building the def-use chains of a function (lglobopt.obj).
#include "tuple.h"
#include "symbol.h"
#include "context.h"
struct RegisterInfo {
    unsigned char field_0[8];
    unsigned char kind;             // 0x08
    unsigned char field_9[0x20 - 9];
    unsigned long number;           // 0x20
};


struct tagBLOCK {
    unsigned char field_0[0x1c];
    Tuple *first;                   // 0x1c
};

struct BlockList {
    tagBLOCK *head;
};

struct tagFUNC {
    unsigned char field_0[8];
    BlockList *blocks;              // 0x08
};

// One use of a definition.
struct Use {
    Use *next;                      // 0x00
    Tuple *leaf;                    // 0x04
    Tuple *user;                    // 0x08: the instruction the leaf is in
};

extern const unsigned long RegAttrib[];     // bit 2: a register the compiler does not follow

char *getmem(unsigned int pool, unsigned int size);
extern "C" void *__cdecl memset(void *to, int value, unsigned int size);

// @ 0x1007b8c0 forced 0,1,2,4,5,6,7,8,9,16,18,19,20,21,22,23,24,25,26,27,28,29,30,10,11,12,13,14,15/3,17; speed on; prio _t$1 first; reg _t$1 ebx; copyprop L4#13 off; reg t422 eax
void LgoGenerateDUChains(tagFUNC *func)
{
    tlsContext.chains = (void **)getmem(8, (((unsigned long &)tlsContext.lastDefinition) + 1) * sizeof(Use *));
    tlsContext.tls_ed14 = (unsigned char *)getmem(8, ((unsigned long &)tlsContext.lastDefinition) + 1);
    memset(tlsContext.tls_ed14, 0xff, ((unsigned long &)tlsContext.lastDefinition) + 1);
    for (Tuple *t = func->blocks->head->first; t; t = t->next) {
        if (!(t->flags & 1))
            continue;
        if (t->kind == 0x15 && t->opcode_u32 == 0x555)
            continue;
        unsigned long opcode = t->opcode_u32;
        if (opcode != 0x577) {
            if (opcode == 0x54e || opcode == 0x54d || opcode == 0x54c || opcode == 0x547)
                continue;
            if (t->kind == 0x14 && opcode != 0x574 && opcode != 0x58f && opcode != 0x583 && opcode != 0x571 &&
                opcode != 0x56f && opcode != 0x573)
                continue;
        }
        if (tlsContext.haveDead && t->field_25 == 0x12)
            continue;
        for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
            if (!((1 << leaf->kind) & 0x66))
                continue;
            if (leaf->kind == 1 && leaf->reg && leaf->reg->kind == 1 && (RegAttrib[leaf->reg->number] & 4))
                continue;
            if (leaf->tag)
                continue;
            Tuple *definition = leaf->udLink;
            if (!definition)
                continue;
            Use *use = (Use *)getmem(8, sizeof(Use));
            use->leaf = leaf;
            use->user = t;
            use->next = (Use *)tlsContext.chains[definition->defNo];
            tlsContext.chains[definition->defNo] = use;
        }
    }
}
