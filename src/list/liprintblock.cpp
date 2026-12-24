// The listing's comment line in front of each basic block: its number, profile counts, predecessors and successors.
#include "fleet/tuple_s065.h"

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

struct tagBLOCK {
    int field_0;
    int field_4;
    PredEdge *preds;                                // 0x08
    SuccEdge *succs;                                // 0x0c
    char field_10[0xc];
    Tuple *head;                                    // 0x1c
    Tuple *end;                                     // 0x20
    char field_24[0x94];
    int number;                                     // 0xb8
    unsigned char hasCount;                         // 0xbc
    char field_bd[0x13];
    unsigned countLow;                              // 0xd0
    unsigned countHigh;                             // 0xd4
};

// The thread's block: the listing column is at 0x98a0, the listing level at 0x1073c.
#pragma pack(push, 1)
struct TlsState {
    char pad1[0x98a0];
    int column;
    char pad2[0x1073c - 0x98a4];
    int listLevel;
};
#pragma pack(pop)
extern __declspec(thread) TlsState tls_0;

int __cdecl LiPrint(const char *fmt, ...);
void __fastcall LiStartComment();
int __fastcall csize(tagFUNC *f, Tuple *t);

extern const char szNewline[];
extern char g_10028514[];
extern char g_10028520[];
extern char g_10028530[];
extern char g_10028538[];
extern char g_1002853c[];
extern char g_10028540[];
extern char g_10028548[];
extern char g_10028750[];

// Ends the listing line and starts the next at column 0.
__forceinline void LiNewline()
{
    tls_0.column = 0;
    LiPrint(szNewline);
}

// @ 0x101cef70 open 78% frame: with `conv ?csize@@YIHPAUtagFUNC@@PAVTuple@@@Z dead=0` three instructions are left: the original pops the arguments after each of the last three calls, ours once at the end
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
    tls_0.column += LiPrint(g_10028514, block->number);
    if (tls_0.listLevel == 2 && block->hasCount)
        tls_0.column += LiPrint(g_10028520, block->countLow, block->countHigh);
    if (block->preds) {
        tls_0.column += LiPrint(g_10028530);
        PredEdge *e = block->preds;
        while (e) {
            tls_0.column += LiPrint(g_10028750, e->from->number);
            if (e->next)
                tls_0.column += LiPrint(g_10028538);
            e = e->next;
        }
        tls_0.column += LiPrint(g_1002853c);
    }
    if (block->succs) {
        tls_0.column += LiPrint(g_10028540);
        SuccEdge *e = block->succs;
        while (e) {
            tls_0.column += LiPrint(g_10028750, e->to->number);
            if (e->next)
                tls_0.column += LiPrint(g_10028538);
            e = e->next;
        }
        tls_0.column += LiPrint(g_1002853c);
    }
    tls_0.column += LiPrint(g_10028548, instrs, bytes);
    LiNewline();
    LiNewline();
}
