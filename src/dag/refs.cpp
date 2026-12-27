// Dependence graph: adding and checking references from sets of symbols.
#include "context.h"

struct tagDAGEDGE;
class Tuple;

struct tagDAGNODE {
    char field_0[0x1c];
    Tuple *atom;                // 0x1c
};

struct tagBV;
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
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    int field_10;
    int field_14;
    void *field_18;
    unsigned operandFlags;
    void *field_20;
    Tuple *field_24;
    int field_28;
    int field_2c;
    Tuple *field_30;
    Tuple *field_34;
    int field_38;
    int field_3c;
};

struct tagSYMLIST {
    tagSYM *sym;                // 0
    tagSYMLIST *next;           // 4
    int field_8;                // 8
    int field_c;
};

unsigned long SbvNext(tagBV *bv);
void DagAddSymRef(tagSYM *sym, tagDAGNODE *node);
void DagChkSymRefs(tagSYM *sym, tagDAGNODE *node, unsigned int mode, Tuple *tuple);
void DagChkSymDefs(tagSYM *sym, tagDAGNODE *node, unsigned int mode, Tuple *tuple);

// Add a dependence on every symbol in a bit vector.
// @ 0x101bdb70 forced frame align pad
void DagAddRegsetRef(tagBV *bv, tagDAGNODE *node)
{
    tagBV *b = bv;
    unsigned index = SbvNext(b);
    if (index == (unsigned)-1)
        return;
    do {
        tagSYM *sym = (tagSYM *)(((unsigned char *&)tlsContext.registers) + index * 0x64);
        DagAddSymRef(sym, node);
    } while ((index = SbvNext(0)) != (unsigned)-1);
}

// Check definitions of every symbol in a bit vector.
// @ 0x101bdc30 forced shrinkwrap off
void DagChkRegsetDefs(tagBV *bv, tagDAGNODE *node, unsigned int mode, Tuple *tuple)
{
    unsigned int index = SbvNext(bv);
    if (index == -1)
        return;
    do {
        tagSYM *sym = (tagSYM *)(((unsigned char *&)tlsContext.registers) + index * 0x64);
        DagChkSymDefs(sym, node, mode, tuple);
    } while ((index = SbvNext(0)) != -1);
}

// Placeholder for the three aliases at this address.
// @ 0x101bdcd0 exact
int DagGetNoFuncUnit(Tuple *)
{
    return 0;
}
// The linker keeps one copy of the two.
int DagGetNoLatency(tagDAGNODE *)
{
    return 0;
}

struct tagDAGMEMLIST {
    Tuple *tuple;               // 0
    tagDAGNODE *node;           // 4
    tagDAGMEMLIST *next;        // 8
};

typedef int (*InterfFn)(Tuple *, Tuple *);
int ItfInterfVolatileFilter(Tuple *a, Tuple *b, Tuple *c, Tuple *d, InterfFn e);
tagDAGEDGE *DagMakeOrUpdateDep(tagDAGNODE *on, tagDAGNODE *node, unsigned mode);
int ItfPartialInterf(Tuple *, Tuple *);

// Check interferences from memory references.
// @ 0x101bdbc0 forced frame align pad
void DagChkMemrefRefs(Tuple *tuple, tagDAGNODE *node, unsigned mode, Tuple *extra)
{
    for (tagDAGMEMLIST *entry = (*(tagDAGMEMLIST * *)tlsContext.memoryReads); entry; entry = entry->next) {
        if (((tuple->operandFlags & 0x2000) && (entry->tuple->kind != 6 || entry->tuple->field_28 != 3)) ||
            ItfInterfVolatileFilter(entry->tuple, entry->node->atom, tuple, extra, ItfPartialInterf))
            DagMakeOrUpdateDep(entry->node, node, 0x40);
    }
}
