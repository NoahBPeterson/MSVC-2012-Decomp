// fgopt.obj: the minimal flow graph build; inline.obj: the inliner's size test.
// The compiler-internal records are known only from the code that reads them, so their member names are inferred;
// the public function names and their mangled types are exactly those of c2.dll 17.00.61030.
#include "tuple.h"

struct tagFUNC;
struct tagFGDAGGRAPH;
struct tagDAGNODE;
struct tagSYMBOL;
struct tagFLOWGRAPH;
struct tagBLOCK;

// A node of the fg DAG (offsets read off the code here and of FgDagUseTailNode/FgDagRemoveFromReadyList).
struct tagDAGNODE {
    char pad_0[4];
    tagDAGNODE *field_4;        // 0x04
    char pad_8[8];
    tagDAGNODE *next;          // 0x10
    tagDAGNODE *prev;          // 0x14
    Tuple *link18;             // 0x18
    Tuple *atom;               // 0x1c
};

struct tagFGDAGGRAPH {
    char pad_0[4];
    tagDAGNODE *field_4;       // 0x04
    tagDAGNODE *ready;         // 0x08
    char pad_c[0x2c];
    Tuple *field_38;           // 0x38
    unsigned char field_3c;    // 0x3c
};

struct tagFUNC {
    tagSYMBOL *symbol;         // 0x00
    int field_4;               // 0x04
    tagFLOWGRAPH *graph;       // 0x08
    char pad_c[0x48 - 0xc];
    int field_48;              // 0x48
    char pad_4c[0xe4 - 0x4c];
    unsigned flags;            // 0xe4
};

// The tuple a symbol points at from +0x37 (packed: it sits unaligned).
#pragma pack(push, 1)
struct tagSYM {
    char pad_0[8];
    unsigned char field_8;     // 0x08
    char pad_9[3];
    struct SymInfo *field_c;   // 0x0c
    char pad_10[8];
    Tuple *field_18;           // 0x18
    char pad_1c[0x37 - 0x1c];
    Tuple *field_37;           // 0x37
};
#pragma pack(pop)

struct SymInfo {
    char pad_0[0x10];
    int field_10;              // 0x10
};

// A record of the branch list hung off that tuple: next at +4, the branch tuple at +0x10.
struct BranchRecord {
    char pad_0[4];
    BranchRecord *next;        // 0x04
    char pad_8[8];
    Tuple *branch;             // 0x10
};

struct LabelTuple {
    char pad_0[0x30];
    BranchRecord *records;     // 0x30
};

extern int tls_index;
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) int tls_dd08;
extern __declspec(thread) int tls_dcbc;
extern __declspec(thread) int tls_dcb0;

// ---------------------------------------------------------------------------------------------------------------
// FgBuildFlowGraphMinimal (fg.obj): building the minimal flow graph of a function.
// ---------------------------------------------------------------------------------------------------------------
#include <stdlib.h>
#include <string.h>

struct tagFLOWGRAPH {
    tagBLOCK *first;           // 0x00
    tagBLOCK *last;            // 0x04
    tagBLOCK *field_8;         // 0x08
    tagBLOCK *field_c;         // 0x0c
    int field_10;              // 0x10: pool number of the block pool
    int field_14;              // 0x14: size of one block
    int field_18;              // 0x18
    tagBLOCK *freeBlocks;      // 0x1c
    tagBLOCK *field_20;        // 0x20
};

struct tagBLOCK {
    tagBLOCK *next;            // 0x00 (the free-list link while it is free)
    tagBLOCK *field_4;         // 0x04
    char pad_8[0x1c - 8];
    Tuple *marker;             // 0x1c
    Tuple *last;               // 0x20
    char pad_24[0xb8 - 0x24];
    int number;                // 0xb8
    char pad_bc[0xbe - 0xbc];
    unsigned short field_be;   // 0xbe
    unsigned short field_c0;   // 0xc0
};

// A symbol: only what this file reads. The pointer at 0xb2 sits unaligned.
#pragma pack(push, 1)
struct tagSYMBOL {
    char pad_0[0xb2];
    struct SymbolAux *field_b2; // 0xb2
};
#pragma pack(pop)

struct SymbolAux {
    char pad_0[0x34];
    int field_34;              // 0x34
};

// The compiler's thread block: only the allocator state this function touches, named by its offset.
struct pool {
    pool *next;                // 0x00
    unsigned size;             // 0x04
};

struct pool_header {
    pool *first;               // 0x00
    unsigned field_4;          // 0x04
    unsigned field_8;          // 0x08
    unsigned field_c;          // 0x0c
    unsigned field_10;         // 0x10
};

struct TlsState {
    char pad_0[0x30];
    pool_header poolA;         // 0x30
    pool_header poolB;         // 0x44
    char pad_58[0x458 - 0x58];
    unsigned field_458;        // 0x458
    unsigned field_45c;        // 0x45c
    char pad_460[0x514 - 0x460];
    unsigned field_514;        // 0x514
    unsigned field_518;        // 0x518
    char pad_51c[0x5d0 - 0x51c];
    unsigned field_5d0;        // 0x5d0
    unsigned field_5d4;        // 0x5d4
    char pad_5d8[0xdc48 - 0x5d8];
    int field_dc48;            // 0xdc48
    int field_dc4c;            // 0xdc4c
    int field_dc50;            // 0xdc50
    char pad_dc54[0xdd30 - 0xdc54];
    int field_dd30;            // 0xdd30
    char pad_dd34[0x1073c - 0xdd34];
    int field_1073c;           // 0x1073c
};

extern __declspec(thread) TlsState tls_0;
extern "C" __declspec(dllimport) void *__stdcall InterlockedPushEntrySList(void *head, void *entry);
extern char g_103f9978[];      // MEMALLO::FreedPools

char *__fastcall getmem(unsigned pool, unsigned size);
void __fastcall FreePoolList(pool *first, pool *last);
void __fastcall FgBuildNullFlowGraph(tagFUNC *func, Tuple *first, Tuple *last, int flag);
void __fastcall FgBuildBasicBlocks(tagFUNC *func);
void __fastcall FgAddAllArcs(tagFUNC *func);
int __fastcall PogoFgAnnotateFlowGraph(tagFUNC *func);

// @ 0x100aa060 open 72% other: the full body is here; the inlined pool allocator and the profile's block order differ
void __fastcall FgBuildFlowGraphMinimal(tagFUNC *func, bool)
{
    // Drop the block markers that stand in the tuple list.
    Tuple *end = func->graph->last->last;
    for (Tuple *t = func->graph->first->marker->next; t != end;) {
        Tuple *next = t->next;
        if (t->kind == KIND_BLOCK) {
            if (t->prev)
                t->prev->next = next;
            if (next)
                next->prev = t->prev;
            t->prev = t->next = 0;
            Tuple::Free(t);
        }
        t = next;
    }

    Tuple *firstMarker = func->graph->first->marker;
    Tuple *lastTuple = func->graph->last->last;
    if ((func->flags & 0x80000) || (func->symbol->field_b2 && func->symbol->field_b2->field_34)) {
        if (func->graph->first != func->graph->last)
            FgBuildNullFlowGraph(func, firstMarker, lastTuple, 0);
    } else {
        if (tls_0.field_dd30 == 0) {
            pool *first = tls_0.poolB.first;
            pool *prev = 0;
            pool *next;
            for (pool *p = first; p; p = next) {
                next = p->next;
                if (p->size > 0xff8) {
                    if (prev)
                        prev->next = next;
                    else
                        first = next;
                    free(p);
                } else {
                    prev = p;
                }
            }
            if (prev) {
                while (first) {
                    next = first->next;
                    InterlockedPushEntrySList(g_103f9978, first);
                    first = next;
                }
            }
            tls_0.poolB.first = 0;
            tls_0.poolB.field_8 = 0;
            tls_0.poolB.field_4 = 0;
            tls_0.poolB.field_10 = 0;
            tls_0.poolB.field_c = 0;
            tls_0.field_45c = 0;
            tls_0.field_518 = 0;
            tls_0.field_5d4 = 0;

            first = tls_0.poolA.first;
            prev = 0;
            pool *p = first;
            while (p) {
                next = p->next;
                if (p->size > 0xff8) {
                    if (!prev)
                        first = next;
                    else
                        prev->next = next;
                    free(p);
                } else {
                    prev = p;
                }
                p = next;
            }
            if (prev)
                FreePoolList(first, prev);
            tls_0.poolA.first = 0;
            tls_0.poolA.field_8 = 0;
            tls_0.poolA.field_4 = 0;
            tls_0.poolA.field_10 = 0;
            tls_0.poolA.field_c = 0;
            tls_0.field_458 = 0;
            tls_0.field_514 = 0;
            tls_0.field_5d0 = 0;
        }
        tls_0.field_dc50 = 0;
        tls_0.field_dc48 = 0;

        tagFLOWGRAPH *graph = (tagFLOWGRAPH *)getmem(3, 0x34);
        graph->first = 0;
        graph->last = 0;
        graph->field_8 = 0;
        graph->field_c = 0;
        graph->field_10 = 3;
        graph->field_14 = 0xe0;
        graph->field_18 = 0x38;
        graph->freeBlocks = 0;
        graph->field_20 = 0;
        func->graph = graph;

        tagBLOCK *block;
        if (graph->freeBlocks) {
            block = graph->freeBlocks;
            graph->freeBlocks = block->next;
            memset(block, 0, graph->field_14);
        } else {
            block = (tagBLOCK *)getmem(graph->field_10, graph->field_14);
        }
        block->field_4 = graph->last;
        if (!graph->first)
            graph->first = block;
        else
            graph->last->next = block;
        graph->last = block;
        block->last = lastTuple;
        block->field_be = 0;
        block->field_c0 = 0xffff;
        block->marker = firstMarker;
        block->number = -1;
        firstMarker->field_28 = (int)block;
        if (block->field_4)
            block->field_4->last = firstMarker;
    }

    tls_0.field_dc4c = 1;
    FgBuildBasicBlocks(func);
    FgAddAllArcs(func);
    if (tls_0.field_1073c == 2)
        PogoFgAnnotateFlowGraph(func);
}

// ---------------------------------------------------------------------------------------------------------------
// InlineeIsTooBig (inline.obj): whether the inliner's cost estimate for one inlinee passes its volume.
// ---------------------------------------------------------------------------------------------------------------
class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
public:
    T value;
    operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> InliningVolume;
extern __declspec(thread) tagFUNC *tls_dccc;
int __fastcall GoptIntCmpEval(__int64 a, __int64 b, int c, unsigned int d, unsigned char e);

// The kind bitmask test, kept as a mask in a local so that the compiler keeps the `and`.
static __forceinline int KindMask(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// Whether the function carries one of the flags that make the inliner use the profile's cost.
static __forceinline int HasSpecialFlags(tagFUNC *func)
{
    if (func->flags & 0x200000)
        return 1;
    if (func->flags & 0x800000)
        return 1;
    return 0;
}

// @ 0x101980b0 open 81% other: the full body is here; the profile's block order and some inlined condition checks differ
int __fastcall InlineeIsTooBig(tagFUNC *func, Tuple *t1, Tuple *t2)
{
    int regCount = 0;
    Tuple *src = t1->src;
    for (Tuple *s = src->next; s; s = s->next) {
        if (KindMask(s->kind) && s->sym->field_18 != 0)
            ++regCount;
    }
    int volume = InliningVolume;
    int cost = (regCount + 2) * volume;
    if (tls_dd08)
        cost += volume;
    int extra = 0;
    tagFUNC *cur = tls_dccc;
    if (HasSpecialFlags(cur)) {
        if (cur->flags & 0x20) {
            cost += 2 * volume;
            extra = 1;
        }
    }

    int acc = 0;
    Tuple *t = func->graph->first->marker;
    if (!t)
        return 0;
    for (;;) {
        switch (t->kind) {
        case 0xc:
            ++acc;
            if (t->opcode == 0x53d) {
                Tuple *x = t->src;
                if (x->kind == 2 && x->sym->field_8 == 5 && x->next->kind == 7) {
                    Tuple *y = t->next;
                    if (y->opcode == 0x546) {
                        tagSYM *sym = x->sym;
                        if (sym->field_c->field_10 == 0) {
                            Tuple *u = src->next;
                            if (func->field_4)
                                u = u->next;
                            Tuple *v = t2->parameters;
                            while (u) {
                                if (((1 << u->kind) & 6) && u->sym->field_18) {
                                    unsigned op = u->sym->field_18->opcode;
                                    if (op == 0x50d || op == 0x524) {
                                        if (v->sym == sym) {
                                            Tuple *z = u->sym->field_18->src;
                                            if (z->kind == 7 &&
                                                TupleType::EquivType(z->type, t->type)) {
                                                int cmp = GoptIntCmpEval(
                                                    ((__int64)(t->type.bits & 0xfff) << 32) |
                                                        (unsigned)((t->type.bits & 0x1f000) == 0x1000),
                                                    *(__int64 *)&z->field_28,
                                                    x->next->field_28,
                                                    x->next->field_2c,
                                                    (unsigned char)(y->condition & 0x1f));
                                                if (cmp != 0) {
                                                    Tuple *q = y;
                                                    Tuple *target = y->src->sym->field_37;
                                                    while (q != target && q->next)
                                                        q = q->next;
                                                    t = q ? q : t;
                                                }
                                            }
                                        }
                                        u = u->next;
                                        v = v->next;
                                        continue;
                                    }
                                }
                                u = u->next;
                            }
                        }
                    }
                }
            }
            break;
        case 0xe:
            if (extra) {
                extra = 0;
                cost -= 2 * volume;
            }
            acc += 2;
            break;
        case 0x12:
            acc += 2;
            break;
        }
        if (acc > cost)
            return 1;
        t = t->next;
        if (!t)
            return 0;
    }
}
