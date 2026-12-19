// Dispatches reader binary opcodes to RdrBinaryOp with their UTC opcode.
struct tagTUPSTACK;
enum p1opcodes_e {
    P1OP_2 = 2,
    P1OP_3 = 3,
    P1OP_4 = 4,
    P1OP_5 = 5,
    P1OP_6 = 6,
    P1OP_9 = 9,
    P1OP_10 = 10,
    P1OP_11 = 11,
    P1OP_12 = 12,
    P1OP_13 = 13
};

void __fastcall RdrBinaryOp(tagTUPSTACK **stack, unsigned long op, int flag);

// @ 0x101b0f70 open 25% layout: whole body; original uses a PGO-split jump table without the default ja bounds check, puts cases 3..13 in cold, and keeps a dead push ecx/pop ecx slot
void __fastcall RdrBinaryOps(tagTUPSTACK **stack, p1opcodes_e p1op)
{
    unsigned long op;
    switch (p1op) {
    case P1OP_2: op = 0x52c; break;
    case P1OP_3: op = 0x52d; break;
    case P1OP_4: op = 0x52e; break;
    case P1OP_5: op = 0x534; break;
    case P1OP_6: op = 0x535; break;
    case P1OP_9: op = 0x530; break;
    case P1OP_10: op = 0x537; break;
    case P1OP_11: op = 0x531; break;
    case P1OP_12: op = 0x532; break;
    case P1OP_13: op = 0x533; break;
    default: return;
    }
    RdrBinaryOp(stack, op, 0);
}
