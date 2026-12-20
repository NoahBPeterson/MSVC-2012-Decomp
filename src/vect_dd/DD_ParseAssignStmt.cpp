// Data-dependence: parse the memory operands of a block's statements.
#include "fleet/tuple_s087.h"

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;
    Tuple *last;
};

static inline unsigned char KindOf(Tuple *t) { return t->kind; }

enum { OP_LOAD_STMT = 0x510, OP_STORE_STMT = 0x512, KIND_INDIR = 6 };

class DataDependence {
    static void __fastcall DD_ParseAssignStmt(Tuple *, tagBLOCK *);
    static int __fastcall DD_ParseIndir(Tuple *, Tuple *, tagBLOCK *);
};

// @ 0x1015f700 open 64% regalloc: original keeps next in ebx and spills the loop end to [ebp-4], reloading kind via eax and the operand after it; ours keeps all in registers
void __fastcall DataDependence::DD_ParseAssignStmt(Tuple *, tagBLOCK *block)
{
    int index = 0;
    Tuple *t = block->first;
    while ((t = t->next) != block->last)
        t->field_2c = index++;

    Tuple *last = block->last;
    for (Tuple *stmt = block->first->next, *next; stmt != last; stmt = next) {
        next = stmt->next;
        if (stmt->opcode == OP_STORE_STMT) {
            if (KindOf(stmt->src) == KIND_INDIR)
                DD_ParseIndir(stmt->src->src, stmt, block);
        } else if (stmt->opcode == OP_LOAD_STMT) {
            if (KindOf(stmt->dst) == KIND_INDIR)
                DD_ParseIndir(stmt->dst->src, stmt, block);
        }
    }
}
