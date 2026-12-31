// Lowers every switch jump table of the function, setting the current line for each.
#include "func.h"
#include "block.h"
#include "tuple.h"
#include "context.h"
struct tagSYM;
struct tagSYMBOL;
struct tagPROBEINFO;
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
                ((unsigned &)tlsContext.sourceLine) = t->line + func->firstLine_u;
            next = t->prev;
            SwMdLowerJumpTable(t, func);
        }
    }
}
