// Scheduler atom predicates: decisions made for one instruction or one graph edge.
#include <stddef.h>

// The graph structures, with the field offsets used by 17.00.61030.
struct Tuple;
struct tagDAGNODE;
struct tagSYM {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
};

class Tuple {
public:
    int field_0;
    int field_4;
    int opcode;                 // 8
    unsigned char kind;         // 0xc
    unsigned char flags;        // 0xd
    unsigned char field_e;
    unsigned char condition;
    int field_10;               // 0x10
    int field_14;
    void *field_18;
    void *field_1c;
    void *field_20;
    Tuple *field_24;            // 0x24
    int field_28;
    int field_2c;
    Tuple *field_30;            // 0x30
    Tuple *field_34;            // 0x34
};

struct tagDAGEDGE {
    tagDAGEDGE *field_0;        // 0
    tagDAGEDGE *next;           // 4
    tagDAGNODE *node;           // 8
    tagDAGNODE *field_c;        // 0xc
    int field_10;               // 0x10
    unsigned char field_14;     // 0x14
    unsigned char field_15;
    unsigned char field_16;     // 0x16
    unsigned char field_17;
};

struct tagDAGNODE {
    int field_0;
    int field_4;
    tagDAGEDGE *successors;     // 8
    tagDAGEDGE *predecessors;   // 0xc
    tagDAGNODE *field_10;       // 0x10
    unsigned short field_14;    // 0x14
    unsigned short field_16;    // 0x16
    int field_18;
    Tuple *atom;                // 0x1c
    int field_20;
    unsigned short count_a;     // 0x24
    unsigned short field_26;
    unsigned short count_b;     // 0x28
    unsigned short field_2a;
    int heuristic;              // 0x2c
    int priority;               // 0x30
    int position;               // 0x34
    int field_38;
    unsigned char field_3c;     // 0x3c
    unsigned char field_3d;
    unsigned short func_unit;   // 0x3e
};

extern __declspec(thread) unsigned char *tls_113f4;   // base of the register-symbol table
extern __declspec(thread) int tls_11448;             // incremented for every node SchRemoveDag takes out of the graph
extern __declspec(thread) int tls_11c14;             // in schedmd/units.cpp's per-cycle unit table (tls_11c00): the dword of unit 1, short 4

void SchAddToReadyList(tagDAGNODE *node);
void SchRemoveFromReadyList(tagDAGNODE *node);
void DagRemoveDep(tagDAGEDGE *edge);
int SchmdFuncUnitAvailable(int unit);

// True when a condition-code producer can stall the pair being formed.
// @ 0x10225f70 exact
int SchAtomCCFlagStall(tagDAGEDGE *edge, tagSYM *sym)
{
    for (;;) {
        if (sym->field_c != (void *)(tls_113f4 + 0x89e4))
            break;
        Tuple *atom = edge->field_c->atom;
        if (atom->kind == 0x11)
            break;
        return 1;
    }
    return 0;
}

// Resolve one incoming dependence, making the node ready when its last one goes.
// @ 0x10226320 exact
void SchResolveDep(tagDAGEDGE *edge)
{
    tagDAGNODE *node = edge->field_c;
    unsigned short before_a = node->count_a;
    unsigned short before_b = node->count_b;
    int equal = before_a == before_b;
    if (edge->field_16 & 0x1f)
        node->count_b = before_b - 1;
    node->count_a = before_a - 1;
    if (equal)
        return;
    if (node->count_a == node->count_b)
        SchAddToReadyList(node);
}

// Take a node out of the graph: off the ready list when it was ready, then its outgoing edges are removed and its
// incoming ones resolved. The successors walk `next`, the predecessors the edge's first field.
// @ 0x102262d0 exact
void SchRemoveDag(tagDAGNODE *node)
{
    tls_11448++;
    if (node->count_a == node->count_b)
        SchRemoveFromReadyList(node);
    for (tagDAGEDGE *edge = node->successors; edge; edge = edge->next)
        DagRemoveDep(edge);
    for (tagDAGEDGE *edge = node->predecessors; edge; edge = edge->field_0)
        SchResolveDep(edge);
}

// True for the few opcodes that update the stack pointer implicitly.
// @ 0x102260a0 exact
int SchAtomHasImplicitSPUpdate(Tuple *atom)
{
    switch ((unsigned)atom->opcode) {
    case 0x18:
    case 0x80:
    case 0x81:
    case 0x82:
    case 0x115:
    case 0x1d4:
    case 0x1fd:
    case 0x1fe:
    case 0x212:
    case 0x213:
    case 0x214:
        return 1;
    default:
        return 0;
    }
}

int SchmdDagIssuePort(tagDAGNODE *node);

// Whether the two atoms can issue in the same cycle.
// @ 0x10225fb0 open
// other: the compiler merges return blocks that the original keeps separate.
int SchAtomCanBePaired(tagDAGNODE *a, tagDAGNODE *b)
{
    int pb = SchmdDagIssuePort(b);
    int pa = SchmdDagIssuePort(a);
    // Pairs are allowed when the second atom uses port 0x40, or when both use port 0x30.
    switch (pa) {
    case 0x10:
        if (pb == 0x40) return 1;
        if (pb == 0x10) return 0;
        return 0;
    case 0x20:
        if (pb == 0x40) return 1;
        if (pb == 0x10) return 0;
        return 0;
    case 0x30:
        if (pb == 0x40) return 1;
        if (pb == 0x20) return 1;
        return 1;
    default:
        return 0;
    }
}

// The functional unit this atom issues on, or -1 when none is free this cycle: its own unit has to be free, then the
// other units its unit needs. `pair` is the atom it may be paired with; `check` says whether to test that pairing.
// @ 0x10226000 exact
short __fastcall SchAtomGetFuncUnit(tagDAGNODE *node, tagDAGNODE **pair, int check)
{
    unsigned unit = node->func_unit;
    if (!SchmdFuncUnitAvailable(unit))
        return -1;
    // `default` stands before `case 1`: the front end emits the case bodies in source order, and the compiler then
    // shares the second SchmdFuncUnitAvailable call into the default body's block, with case 1 jumping back into it.
    // The other way round the shared call lands in case 1's block, and the bytes differ.
    switch (unit) {
    case 0:
        if (tls_11c14 > 0)
            return -1;
        if (!SchmdFuncUnitAvailable(2) && node->field_3c > 1)
            return -1;
        break;
    default:
        if (!SchmdFuncUnitAvailable(0) || !SchmdFuncUnitAvailable(1))
            return -1;
        break;
    case 1:
        if (!SchmdFuncUnitAvailable(0) || !SchmdFuncUnitAvailable(2))
            return -1;
        break;
    }
    // No cast on the returns: an explicit `(short)` makes the compiler share the other of the two identical tails.
    if (check == 0)
        return unit;
    if (!SchAtomCanBePaired(*pair, node))
        return -1;
    return unit;
}

// The atom fields read when deciding a load-to-use stall.
struct LoadAtom {
    int field_0;
    int field_4;
    int opcode;
    int field_c;
    unsigned short field_10;
    unsigned short field_12;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    LoadAtom *field_24;
    int field_28;
    int field_2c;
    LoadAtom *field_30;
};

int SchmdAgiStall(tagDAGEDGE *edge, tagSYM *sym);

// Load-to-use delay: -1 when the load feeds a consumer in the next cycle.
// @ 0x102260f0 open
// other: the build negates the call result into -1/0 instead of testing it and
// using `or eax, -1`, and the first failure branch has an inverted polarity.
int SchAtomLoadToUseStall(tagDAGEDGE *edge, tagSYM *sym)
{
    LoadAtom *a = (LoadAtom *)edge->node->atom;
    if (a->opcode != 0x13b)
        return 0;
    if ((a->field_10 & 0xfff) != 4)
        return 0;
    LoadAtom *mid = a->field_30;
    LoadAtom *b = (LoadAtom *)edge->field_c->atom;
    if (b && (unsigned char)b->field_c == 2) {
        LoadAtom *c = b->field_24;
        if (c->field_c == (int)sym->field_c)
            return 0;
    }
    char k = (char)mid->field_c;
    if (((1 << k) & 0x60) != 0)
        return 0;
    if (k != 2)
        return 0;
    if (!SchmdAgiStall(edge, sym))
        return -1;
    return 0;
}
