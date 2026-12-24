// Scheduler decision: whether to delay a node so a branch/test pair can macro-fuse.
#include "accessors.h"  // CHECKED_READ
#include "tuple.h"      // Tuple

// The operand tests of add, and and sub read the kind through a checked accessor: they load it for each
// source, and they compare the second one with a register after a constant although it cannot be both.
CHECKED_READ(kind)

struct MacroFusionGlobal {
    char pad[0x398];
    unsigned char flags_398;
};

struct MacroFusionTls8 {
    char pad[0x848];
    MacroFusionGlobal *global;
};

extern __declspec(thread) MacroFusionTls8 tls_8;

struct tagDAGNODE;

struct tagDAGEDGE {
    tagDAGEDGE *nextSucc;           // 0
    tagDAGEDGE *nextPred;           // 4
    tagDAGNODE *from;               // 8
    tagDAGNODE *to;                 // 0xc
};

struct tagDAGNODE {
    tagDAGNODE *next;
    tagDAGNODE *prev;
    tagDAGEDGE *predecessors;       // 8
    tagDAGEDGE *successors;         // 0xc
    tagDAGNODE *field_10;           // 0x10
    unsigned short field_14;        // 0x14
    unsigned short field_16;        // 0x16
    int field_18;
    Tuple *atom;                    // 0x1c
    int field_20;
    unsigned short predCount;         // 0x24
    unsigned short succCount;        // 0x26
};

struct MacroFusionSym {
    char pad[8];
    unsigned char kind;             // 8
};

// Of an operand in memory: a floating-point constant.
static __forceinline bool IsFloatOrDoubleConst(Tuple *op)
{
    unsigned char t = ((MacroFusionSym *)op->sym)->kind;
    return t == 7 || t == 8;
}

// For sign, parity and overflow conditions, only TEST and AND can fuse.
static __forceinline bool IsSignParityOrOverflow(unsigned char cond)
{
    if (cond < 0xb)
        return false;
    if (cond > 0x10)
        return false;
    return true;
}

// The unsigned conditions, which read the carry (inc and dec leave it alone).
static __forceinline bool IsUnsignedCondition(unsigned char cond)
{
    if (cond < 7)
        return false;
    if (cond > 0xa)
        return false;
    return true;
}

// @ 0x100e5a30 forced 0,2,4,5,6,51,52,53,54,3,7,8,9,10,11,13,14,15,16,17,18,19,20,23,25,28,38,39,40,41,42,43,44,45,47,50,21,22,24,48,49,46,32,33,34,35,36,37,26,27~,29,30,31,1,12; reg t375 bl
int __fastcall SchmdShouldDelayForMacroFusion(tagDAGNODE *node)
{
    MacroFusionTls8 *tls = &tls_8;
    if (tls->global->flags_398 & 0x40)
        return 0;
    // dag/controlpoint.cpp appends to the producer's successors and increments
    // its succCount and the consumer's predCount. Only a sole outgoing edge
    // to a branch with other inputs can make the scheduler delay this node.
    if (node->succCount != 1)
        return 0;

    tagDAGNODE *branch = node->successors->to;
    Tuple *branchAtom = branch->atom;
    if (!branchAtom || !(branchAtom->flags & TUPLE_IS_INSTR) || branchAtom->opcode != 0xff)
        return 0;
    if (branch->predCount == 1)
        return 0;

    Tuple *atom = node->atom;
    if (!atom || !(atom->flags & TUPLE_IS_INSTR))
        return 0;

    Tuple *src1 = atom->src;
    Tuple *src2 = src1 ? src1->next : 0;

    int op = atom->opcode;
    switch (op) {
    case 3:
    case 10:
    case 0x29e:
        if (Read_kind(src1) != 1)
            return 0;
        if (Read_kind(src2) == 2 && Read_kind(src2) != 1 && IsFloatOrDoubleConst(src2))
            return 0;
        break;
    case 0x32:
    case 0x2a4:
        if (src1->kind != 1 && src2->kind != 1)
            return 0;
        if (src1->kind == 2 && IsFloatOrDoubleConst(src1))
            return 0;
        if (src2->kind == 2 && IsFloatOrDoubleConst(src2))
            return 0;
        break;
    case 0x75:
    case 0xf7:
        if (src1->kind != 1)
            return 0;
        break;
    default:
        return 0;
    }

    unsigned char cond = branchAtom->condition & 0x1f;
    switch (op) {
    case 10:
    case 0x2a4:
        if (IsSignParityOrOverflow(cond))
            return 1;
        // fall through
    case 3:
    case 0x32:
    case 0x29e:
        if (IsUnsignedCondition(cond))
            return 1;
        // fall through
    case 0x75:
    case 0xf7:
        return cond >= 1 && cond <= 6;
    default:
        __assume(0);
    }
}
