// Dispatches reader node opcodes to RdrOpEq with their UTC opcode.
struct tagTUPSTACK;
struct tagNODE {
    unsigned long opcode;
};

void __fastcall RdrOpEq(tagTUPSTACK **stack, unsigned long op, tagNODE *node);

// @ 0x1008c500 forced 0,1,11,2,10,3,8,4,5,9,6,7
void __fastcall RdrOpEqs(tagTUPSTACK **stack, tagNODE *node)
{
    unsigned long op;
    switch (node->opcode) {
    case 0xf: op = 0x52c; break;
    case 0x10: op = 0x52d; break;
    case 0x11: op = 0x52e; break;
    case 0x12: op = 0x534; break;
    case 0x13: op = 0x535; break;
    case 0x15: op = 0x530; break;
    case 0x16: op = 0x537; break;
    case 0x17: op = 0x531; break;
    case 0x18: op = 0x533; break;
    case 0x19: op = 0x532; break;
    default: __assume(0);
    }
    RdrOpEq(stack, op, node);
}
