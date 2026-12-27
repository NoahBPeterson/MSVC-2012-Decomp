// Pushes an instruction onto the head of the loop-unrolling instruction list.
#include "context.h"
class Tuple;

struct LurInstrNode {
    Tuple *instr;       // 0x00
    int pad_04;         // 0x04
    LurInstrNode *next; // 0x08
};

char *__fastcall getmem(unsigned pool, unsigned size);

// @ 0x10089b90 forced 0,3,1,4,2; frame align pad; ftail L10#1 off
void __fastcall LurPushInstr(Tuple *instr)
{
    LurInstrNode *node = (LurInstrNode *)getmem(0x16, sizeof(LurInstrNode));
    node->instr = instr;
    if (((LurInstrNode *&)tlsContext.tls_efcc) || tlsContext.tls_efd0) {
        node->next = ((LurInstrNode *&)tlsContext.tls_efcc);
        ((LurInstrNode *&)tlsContext.tls_efcc) = node;
    } else {
        node->next = 0;
        ((LurInstrNode *&)tlsContext.tls_efcc) = node;
        tlsContext.tls_efd0 = node;
    }
}
