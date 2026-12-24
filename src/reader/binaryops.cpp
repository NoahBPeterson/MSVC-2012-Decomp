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

// @ 0x101b0f70 open 55% layout: with frame align pad and layout 0,1,11/2,3,4,5,6,7,8,9,10 forced every instruction of the recorded 76 bytes agrees. The record lacks the original's cold piece with the other nine cases, so the check compares the jump tables as 5 entries against 1 and cannot confirm it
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
    default: __assume(0); // The caller dispatches only the binary opcodes.
    }
    RdrBinaryOp(stack, op, 0);
}
