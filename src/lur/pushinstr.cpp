// Pushes an instruction onto the head of the loop-unrolling instruction list.
class Tuple;

struct LurInstrNode {
    Tuple *instr;       // 0x00
    int pad_04;         // 0x04
    LurInstrNode *next; // 0x08
};

char *__fastcall getmem(unsigned pool, unsigned size);
extern __declspec(thread) LurInstrNode *tls_efcc;
extern __declspec(thread) LurInstrNode *tls_efd0;

// @ 0x10089b90 open 60% schedule: whole body; with layout:0,3,4,1,2 and ftail:L10#1=off every instruction matches except pop esi hoisted before loading tls_efcc instead of repeated before each ret
void __fastcall LurPushInstr(Tuple *instr)
{
    LurInstrNode *node = (LurInstrNode *)getmem(0x16, sizeof(LurInstrNode));
    node->instr = instr;
    if (tls_efcc || tls_efd0) {
        node->next = tls_efcc;
        tls_efcc = node;
    } else {
        node->next = 0;
        tls_efcc = node;
        tls_efd0 = node;
    }
}
