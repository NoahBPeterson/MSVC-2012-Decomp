// The listing's comment line in front of each basic block: its number, profile counts, predecessors and successors.
#include "fleet/tuple_s065.h"
#include "context.h"
#include "block.h"

struct tagFUNC;

// An edge of the flow graph as the block lists hold it.
struct PredEdge {
    int field_0;
    PredEdge *next;
    tagBLOCK *from;
};
struct SuccEdge {
    SuccEdge *next;
    int field_4;
    int field_8;
    tagBLOCK *to;
};

// The thread's block: the listing column is at 0x98a0, the listing level at 0x1073c.
#pragma pack(push, 1)
#pragma pack(pop)

int __cdecl LiPrint(const char *fmt, ...);
void __fastcall LiStartComment();
int __fastcall csize(tagFUNC *f, Tuple *t);

extern const char szNewline[];

// Ends the listing line and starts the next at column 0.
__forceinline void LiNewline()
{
    tlsContext.column = 0;
    LiPrint(szNewline);
}

// @ 0x101cef70 forced conv ?csize@@YIHPAUtagFUNC@@PAVTuple@@@Z dead=0; conv ?LiPrint@@YAHPBDZZ align
void __fastcall LiPrintBlock(tagFUNC *f, tagBLOCK *block, long n)
{
    int instrs = 0;
    unsigned bytes = 0;
    for (Tuple *t = block->head->next; t != block->end; t = t->next) {
        if ((t->flags & TUPLE_IS_INSTR) && (unsigned)t->opcode > 0 && (unsigned)t->opcode < 0x4f5) {
            instrs++;
            bytes += csize(f, t);
        }
    }
    LiNewline();
    LiStartComment();
    tlsContext.column += LiPrint(" Block(%d)", block->number);
    if (tlsContext.profileMode == 2 && block->hasCount)
        tlsContext.column += LiPrint(" Count(%I64d)", block->countLow, block->countHigh);
    if (block->preds) {
        tlsContext.column += LiPrint(" In(");
        PredEdge *e = (PredEdge *)block->preds;
        while (e) {
            tlsContext.column += LiPrint("%d", e->from->number);
            if (e->next)
                tlsContext.column += LiPrint(",");
            e = e->next;
        }
        tlsContext.column += LiPrint(")");
    }
    if (block->succs) {
        tlsContext.column += LiPrint(" Out(");
        SuccEdge *e = (SuccEdge *)block->succs;
        while (e) {
            tlsContext.column += LiPrint("%d", e->to->number);
            if (e->next)
                tlsContext.column += LiPrint(",");
            e = e->next;
        }
        tlsContext.column += LiPrint(")");
    }
    tlsContext.column += LiPrint(" Instrs(%d) Bytes(%d)", instrs, bytes);
    LiNewline();
    LiNewline();
}
