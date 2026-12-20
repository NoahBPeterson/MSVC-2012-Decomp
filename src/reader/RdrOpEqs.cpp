// Reader: pick the equal-compare opcode for a node's kind and build it.

struct tagTUPSTACK;
struct tagNODE {
    int field_0;                                    // 0x00: the node kind
};

void RdrOpEq(tagTUPSTACK **stack, unsigned long op, tagNODE *node);

// @ 0x1008c500 layout
void RdrOpEqs(tagTUPSTACK **stack, tagNODE *node)
{
    unsigned long op;

    switch (node->field_0) {
    case 15: op = 0x52c; break;
    case 16: op = 0x52d; break;
    case 25: op = 0x532; break;
    case 17: op = 0x52e; break;
    case 23: op = 0x531; break;
    case 18: op = 0x534; break;
    case 19: op = 0x535; break;
    case 24: op = 0x533; break;
    case 21: op = 0x530; break;
    case 22: op = 0x537; break;
    default: __assume(0);
    }
    RdrOpEq(stack, op, node);
}
