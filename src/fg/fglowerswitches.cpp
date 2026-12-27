// Lowers every switch jump table of the function, setting the current line for each.
#include "context.h"
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    unsigned short line;
    unsigned short field_22;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
};
struct tagARC {
    tagARC *nextOut;
    tagARC *nextIn;
    tagBLOCK *source;
    tagBLOCK *destination;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    unsigned char field_20;
    int field_24;
};
struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    tagARC *incoming;
    tagARC *outgoing;
    char field_10[0xc];
    Tuple *marker;
    Tuple *last;
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
    char field_8[8];
    unsigned pool;
    int field_14;
    unsigned arcSize;
    int field_1c;
    tagARC *freeArc;
};
struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    tagFLOWGRAPH *graph;
    char field_c[0x3c];
    unsigned firstLine;
};
#pragma pack(push, 1)
struct LabelSym {
    char field_0[0x37];
    Tuple *target;
    char field_3b[4];
    int refs;
    char field_43[4];
    unsigned short flags;
};
#pragma pack(pop)
// Whether a branch tuple is a conditional jump (or one of the few opcodes that count as one).
static __forceinline bool IsCondJump(Tuple *t)
{
    if (t->field_3c)
        return false;
    unsigned op = t->opcode;
    if (op == 0x54d)
        return false;
    if (op <= 0x5bb)
        return true;
    if (op >= 0x71d)
        return true;
    return op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}
void __fastcall SwMdLowerJumpTable(Tuple *t, tagFUNC *func);
// @ 0x1011b380 forced 0,1,5,6,2,3,4; frame align pad
void __fastcall FgLowerSwitches(tagFUNC *func)
{
    Tuple *end = func->graph->last->last;
    Tuple *next;
    for (Tuple *t = func->graph->first->marker->next; t != end; t = next) {
        next = t->next;
        if (t->opcode == 0x550) {
            ((unsigned &)tlsContext.line) = t->line;
            if (t->line)
                ((unsigned &)tlsContext.sourceLine) = t->line + func->firstLine;
            next = t->prev;
            SwMdLowerJumpTable(t, func);
        }
    }
}
