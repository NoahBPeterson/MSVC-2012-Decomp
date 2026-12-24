// fg.obj: the minimal flow graph build. The original favours speed here (the profile found it hot).
// The compiler-internal records are known only from the code that reads them, so their member names are inferred;
// the public function names and their mangled types are exactly those of c2.dll 17.00.61030.
#include "tuple.h"

#pragma optimize("t", on)
struct tagFUNC;
struct tagSYMBOL;
struct tagFLOWGRAPH;
struct tagBLOCK;

struct tagFUNC {
    tagSYMBOL *symbol;         // 0x00
    int field_4;               // 0x04
    tagFLOWGRAPH *graph;       // 0x08
    char pad_c[0x48 - 0xc];
    int field_48;              // 0x48
    char pad_4c[0xe4 - 0x4c];
    unsigned flags;            // 0xe4
};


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
    short field_c0;            // 0xc0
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
union _SLIST_HEADER;
class NoValidation;
template <class T, class V> class AccessControlled;
struct MEMALLO {
    static AccessControlled<_SLIST_HEADER, NoValidation> FreedPools;
    static void FreePoolList(pool *first, pool *last);
};

char *__fastcall getmem(unsigned pool, unsigned size);
void __fastcall FgBuildNullFlowGraph(tagFUNC *func, Tuple *first, Tuple *last, int flag);
void __fastcall FgBuildBasicBlocks(tagFUNC *func);
void __fastcall FgAddAllArcs(tagFUNC *func);
int __fastcall PogoFgAnnotateFlowGraph(tagFUNC *func);

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

static __forceinline void Unlink(Tuple *t)
{
    if (t->prev)
        t->prev->next = t->next;
    if (t->next)
        t->next->prev = t->prev;
    t->prev = 0;
    t->next = 0;
}

static __forceinline void FreeList(pool_header *header)
{
    pool *first = header->first;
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
            InterlockedPushEntrySList(&MEMALLO::FreedPools, first);
            first = next;
        }
    }
}

static __forceinline void FreeListHelper(pool_header *header)
{
    pool *first2 = header->first;
    pool *prev2 = 0;
    pool *next2;
    for (pool *p2 = first2; p2; p2 = next2) {
        next2 = p2->next;
        if (p2->size > 0xff8) {
            if (prev2)
                prev2->next = next2;
            else
                first2 = next2;
            free(p2);
        } else {
            prev2 = p2;
        }
    }
    if (prev2)
        MEMALLO::FreePoolList(first2, prev2);
}

// @ 0x100aa060 open 89% regalloc: the function for speed, registers, block counts, padding and FreePoolList's dead argument forced, two things are left: the second list walk tests the list head where the original tests the cursor, and -1 is stored into `number` from eax where the original writes it as an immediate
void __fastcall FgBuildFlowGraphMinimal(tagFUNC *func, bool)
{
    // Drop the block markers that stand in the tuple list.
    Tuple *end = func->graph->last->last;
    for (Tuple *t = func->graph->first->marker->next; t != end;) {
        Tuple *next = t->next;
        if (t->kind == KIND_BLOCK) {
            Unlink(t);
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
            FreeList(&tls_0.poolB);
            tls_0.poolB.first = 0;
            tls_0.poolB.field_8 = 0;
            tls_0.poolB.field_4 = 0;
            tls_0.poolB.field_10 = 0;
            tls_0.poolB.field_c = 0;
            tls_0.field_45c = 0;
            tls_0.field_518 = 0;
            tls_0.field_5d4 = 0;

            FreeListHelper(&tls_0.poolA);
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
        _ReadWriteBarrier();   // keeps the stores in the order of the fields, as the original has them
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
        _ReadWriteBarrier();   // two stores of 16 bits, not one of 32
        block->field_c0 = -1;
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

