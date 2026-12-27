// CSE leaf value numbering. The two symbol cases use different inline
// decisions for the number allocator and the valued-symbol list.
#include "tuple.h"
#include "context.h"

struct tagSYM {
    char pad_0[0x38];
    unsigned value;
};
struct ItfSymNode {
    ItfSymNode *next;
    tagSYM *sym;
};
struct CseEntry {
    unsigned char kind;
    char pad_1[3];
    tagSYM *sym;
    char pad_8[8];
};
char *getmem(unsigned, unsigned);
unsigned ItfCSEGetNextValNum();
void ItfCSEAddSymValued(tagSYM *);
unsigned ItfCSEGetConstVal(Tuple *);
unsigned ItfCSEGetIndirVal(unsigned, Tuple *);
unsigned ItfCSEGetDataAddrVal(tagSYM *);
unsigned ItfCSEGetCodeAddrVal(tagSYMBOL *);

// @ 0x100a6090 forced 0,1,5,6,7,9,10,11,13,14,15,25,26,2,3,4,23,17,19,21,22,16,12,18,8,20,24; frame align on; reg t338 ecx; reg t339 eax
unsigned ItfCSEGetLeafVal(Tuple *t)
{
    unsigned value;
    switch (t->kind) {
    case 1: {
        tagSYM *sym = t->sym;
        value = sym->value;
        if (!value) {
            value = ItfCSEGetNextValNum();
            if (value) {
                sym->value = value;
                ItfCSEAddSymValued(sym);
                tlsContext.valueTable[value].kind = 2;
                tlsContext.valueTable[value].sym = sym;
            }
        }
        break;
    }
    case 2: {
        tagSYM *sym = t->sym;
        value = sym->value;
        if (!value) {
            value = tlsContext.nextValue < 255 ? tlsContext.nextValue++ : 0;
            if (value) {
                sym->value = value;
                ItfSymNode *node = tlsContext.freeList;
                if (node)
                    tlsContext.freeList = node->next;
                else
                    node = (ItfSymNode *)getmem(8, sizeof(ItfSymNode));
                if (!tlsContext.tls_ecbc)
                    tlsContext.tls_ecbc = node;
                node->sym = sym;
                node->next = tlsContext.tls_ecb8;
                tlsContext.tls_ecb8 = node;
                tlsContext.valueTable[value].kind = 2;
                tlsContext.valueTable[value].sym = sym;
            }
        }
        break;
    }
    case 3:
        value = ItfCSEGetDataAddrVal(t->sym);
        break;
    case 4:
        value = ItfCSEGetCodeAddrVal((tagSYMBOL *)t->sym);
        break;
    case 5:
    case 6:
        if (!t->src)
            return 0;
        value = ItfCSEGetLeafVal(t->src);
        if (value)
            value = ItfCSEGetIndirVal(value, t);
        break;
    case 7:
    case 8:
        value = ItfCSEGetConstVal(t);
        break;
    default:
        value = 0;
    }
    return value;
}
