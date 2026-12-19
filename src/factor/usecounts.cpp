// Recursively counts operand uses for factoring, skipping wrapper opcodes.
class Tuple {
public:
    int pad_00;
    Tuple *next;    // 0x04
    unsigned long opcode; // 0x08
    char pad_0c[0x24];
    Tuple *srcs;    // 0x30
};

void __fastcall FactHashAdd(Tuple *t);

// @ 0x10189a50 open 96% frame: whole body; with layout:0,1,2,4,6,7,8,9,5,3 every instruction matches except push edi shrink-wrapped inside the loop instead of in the prologue
void __fastcall FactUseCounts(Tuple *t, unsigned long recurseOp, unsigned long unwrapOp)
{
    for (Tuple *s = t->srcs; s; s = s->next) {
        Tuple *cur = s;
        if (cur->opcode == unwrapOp)
            cur = cur->srcs;
        if (cur->opcode == recurseOp)
            FactUseCounts(cur, 0x4f6, unwrapOp);
        else
            FactHashAdd(cur);
    }
}
