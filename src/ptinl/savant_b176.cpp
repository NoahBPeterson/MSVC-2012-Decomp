// Functions of ptinl.obj and codew.obj (batch 176).
#include "tuple.h"
#include "accessors.h"
CHECKED_READ(offset)
CHECKED_READ(field_28)

struct tagSYM {
    char field_0[8];
    unsigned char kind;         // 0x08
    char field_9[3];
    tagSYM *equiv;              // 0x0c
    tagSYM *nextEquiv;          // 0x10
    int field_14;               // 0x14
    Tuple *definition;          // 0x18
    int field_1c;               // 0x1c
    unsigned long key;          // 0x20
    long size;                  // 0x24
    long offset;                // 0x28
    char field_2c[8];           // 0x2c
    unsigned char field_34;     // 0x34
    unsigned char field_35;     // 0x35
};

struct tagBV;
struct tagARC;
struct tagBLOCK {
    tagBLOCK *next;             // 0x00
    tagBLOCK *prev;             // 0x04
    tagARC *incoming;           // 0x08
    tagARC *outgoing;           // 0x0c
    char field_10[8];           // 0x10
    unsigned flags;             // 0x18
    Tuple *first;               // 0x1c
    Tuple *last;                // 0x20
    char field_24[0x84];        // 0x24
    tagBV *field_a8;            // 0xa8
    char field_ac[0xc];         // 0xac
    unsigned long field_b8;     // 0xb8
};
struct tagARC {
    tagARC *nextOut;            // 0x00
    tagARC *nextIn;             // 0x04
    tagBLOCK *source;           // 0x08
    tagBLOCK *destination;      // 0x0c
};
struct tagFLOWGRAPH {
    tagBLOCK *first;            // 0x00
    tagBLOCK *last;             // 0x04
};
struct tagFUNC {
    tagSYMBOL *symbol;          // 0x00
    char field_4[4];
    tagFLOWGRAPH *graph;        // 0x08
    char field_c[0xd8];
    unsigned field_e4;          // 0xe4
};
struct tagBLOCKLIST {
    tagBLOCK *block;            // 0x00
    tagBLOCKLIST *next;         // 0x04
    int field_8;                // 0x08
};

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// ---- codew.obj ----

// A short-form opcode: the long opcode it maps to, and the forms that fit in a byte.
struct tagSHOPENTRY {
    unsigned opcode;            // 0x00
    int value;                  // 0x04
};
struct tagSHOPMAP {
    unsigned opcode;            // 0x00
    unsigned mapped;            // 0x04
    tagSHOPENTRY *entries;      // 0x08
};

extern const tagSHOPMAP WvmShortOpcodeMap[];
// The opcode tables. The byte table is volatile so that its load stays a separate movzx.
extern volatile unsigned char g_10004e1d[];
extern unsigned g_10003e7c[];
extern const unsigned short g_1003ac28[];

unsigned long __fastcall MapOpcode(unsigned long op);
__declspec(noreturn) void __fastcall assert(const unsigned short *, int);

static __forceinline int LowWord(Tuple *t)
{
    int v = t->field_28;
    __assume(t != 0);
    return (short)v;
}

// @ 0x101a6670 forced 0,1,2,3,4,5,6,7,8,9,10,16,18,19,20,21,22,25,26,23,24,27,28,29,31,32,11,12,13,17~/14,15,30; reg t340 ecx
void __fastcall WvmOptimizeOpcodes(tagFUNC *func)
{
    for (Tuple *t = func->graph->first->first; t; t = t->next) {
        if (!(t->flags & 1))
            continue;
        if (t->kind == 0x11)
            continue;
        unsigned op = t->opcode;
        int info = g_10004e1d[op];
        if (!(info & 1))
            continue;
        Tuple *src = t->src;
        int value = -2;
        switch (g_10003e7c[op]) {
        case 3:
            value = LowWord(src);
            break;
        case 4:
            if (src->kind == 7)
                value = src->field_28;
            else
                value = src->sym->offset - src->sym->equiv->offset;
            break;
        case 7:
            value = src->sym->offset;
            break;
        case 9: {
            tagSYM *sym = src->sym;
            if (*(volatile long *)&sym->offset > 0xffff)
                assert(g_1003ac28, 0x43b);
            value = sym->offset;
            break;
        }
        }
        if ((value & 0xffffff80) != 0 && (value & 0xffffff80) != 0xffffff80)
            continue;
        const tagSHOPMAP *map = WvmShortOpcodeMap;
        unsigned shortOpcode = 0x5c8;
        do {
            if (shortOpcode == op)
                break;
            shortOpcode = (++map)->opcode;
        } while (shortOpcode != 0x5bb);
        t->opcode = MapOpcode(map->mapped);
        if (map->entries) {
            for (const tagSHOPENTRY *e = map->entries; e->opcode != 0x5bb; e++) {
                if (e->value == value) {
                    t->opcode = MapOpcode(e->opcode);
                    break;
                }
            }
        }
    }
}

// ---- ptinl.obj ----

extern __declspec(thread) int tls_1073c;
extern __declspec(thread) int tls_dd30;

char *__fastcall getmem(unsigned pool, unsigned size);
unsigned char __fastcall FbvTestBit(tagBV *bv, unsigned long bit);
void __fastcall LgFreeReachInfoGraph(tagFLOWGRAPH *graph);
void __fastcall LgFindReachableGraph(tagFLOWGRAPH *graph);
int __fastcall FgNumberBlocksHelper(tagFLOWGRAPH *graph, tagSYMBOL *symbol, int number);
void __fastcall PtInlDupInlineeBlock(tagFUNC *func, tagBLOCK *block);
void __fastcall PtInlFixDupBlockFlow(tagFUNC *func, tagBLOCK *block);

static __forceinline bool IsBranchOpcode(unsigned op)
{
    return op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}


struct tagGRAPHNODE;
struct tagGRAPHEDGE;

int __fastcall PtInlBlockNotRealRmdrEntry(tagBLOCK *block);
unsigned char __fastcall FgLabelHasFallThrough(Tuple *label);
tagBLOCK *__fastcall FgSplitBlock(tagFUNC *func, tagBLOCK *block, Tuple *at);
tagBLOCK *__fastcall FgBreakFallThrough(tagBLOCK *from, tagBLOCK *to, Tuple *last, tagFUNC *func);
tagARC *__fastcall FgAddArc(tagFUNC *func, tagBLOCK *from, tagBLOCK *to);
tagGRAPHEDGE *__fastcall GrFindEdge(tagGRAPHNODE *from, tagGRAPHNODE *to);
void __fastcall PtInlRedirect(tagFUNC *func, tagARC *arc, tagBLOCK *block);

// @ 0x1017d5c0 open 93% layout: the profile moves the first split and the block-list allocation into the cold area and numbers the stack slots differently (entry at [ebp-4], changed at [ebp-8], p at [ebp-0x10], next at [ebp-0x18])
void __fastcall PtInlCreateUniqueEntries(tagFUNC *func, tagBLOCKLIST **list, unsigned long *count)
{
    int changed = 0;
    tagBLOCKLIST *entry = *list;
    while (entry) {
        tagBLOCK *b = entry->block;
        if (PtInlBlockNotRealRmdrEntry(b))
            continue;
        if (!b->incoming || !b->incoming->nextIn)
            continue;
        if (FgLabelHasFallThrough(b->first) && (b->prev->flags & 1)) {
            tagBLOCK *prev = b->prev;
            tagARC *edge = (tagARC *)GrFindEdge((tagGRAPHNODE *)prev, (tagGRAPHNODE *)b);
            tagBLOCK *nb = FgSplitBlock(func, prev, b->first);
            changed = 1;
            nb->flags |= 2;
            PtInlRedirect(func, edge, nb);
            nb->flags |= 0x10;
            FgAddArc(func, nb, b);
            entry->block = nb;
        }
        tagARC *arc = b->incoming;
        while (arc) {
            tagARC *next = arc->nextIn;
            tagBLOCK *src = arc->source;
            if (!(src->flags & 1)) {
                arc = next;
                continue;
            }
            if (src != b->prev && FgLabelHasFallThrough(b->first)) {
                tagBLOCK *brk = FgBreakFallThrough(b->prev, b, b->prev->last->prev, func);
                if (brk) {
                    brk->flags |= 0x10;
                    if (brk->prev->flags & 1)
                        brk->flags |= 1;
                    if (brk->prev->flags & 2)
                        brk->flags |= 2;
                }
            }
            tagBLOCK *nb = FgSplitBlock(func, b->prev, b->first);
            changed = 1;
            nb->flags |= 2;
            PtInlRedirect(func, arc, nb);
            nb->flags |= 0x10;
            FgAddArc(func, nb, b);
            if (b == entry->block) {
                entry->block = nb;
            } else {
                tagBLOCKLIST *n = (tagBLOCKLIST *)getmem(8, sizeof(*n));
                n->block = nb;
                n->next = *list;
                *list = n;
                (*count)++;
            }
            arc = next;
        }
        entry = entry->next;
    }
    if (changed) {
        LgFreeReachInfoGraph(func->graph);
        FgNumberBlocksHelper(func->graph, func->symbol, 1);
        LgFindReachableGraph(func->graph);
    }
}
