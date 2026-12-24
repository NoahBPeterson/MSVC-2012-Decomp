// build: /O2
// Freeing the old flow graph: drop the block markers, hand the memory pools' free lists back to the
// allocator, then build an empty graph again (fg.obj).
#include "tuple.h"

struct tagARC;
struct tagBLOCK {
    tagBLOCK *next;                // 0x00
    tagBLOCK *prev;                // 0x04
    char field_8[0x14];
    Tuple *marker;                 // 0x1c
    Tuple *last;                   // 0x20
    char field_24[0x94];
    int number;                    // 0xb8
    short field_bc;
    short field_be;                // 0xbe
    short field_c0;                // 0xc0
};
struct tagFLOWGRAPH {
    tagBLOCK *first;               // 0x00
    tagBLOCK *last;                // 0x04
    int field_8;
    int field_c;
    int pool;                      // 0x10
    int blockSize;                 // 0x14
    int arcSize;                   // 0x18
    tagBLOCK *freeBlocks;          // 0x1c
    tagARC *freeArcs;              // 0x20
    char field_24[0x10];
};
struct FuncInfo {
    char field_0[0x34];
    int field_34;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0xb2];
    FuncInfo *info;                // 0xb2
};
#pragma pack(pop)
struct tagFUNC {
    tagSYMBOL *symbol;             // 0x00
    int field_4;
    tagFLOWGRAPH *graph;           // 0x08
    char field_c[0xd8];
    int flags;                     // 0xe4
};

struct pool {
    pool *next;
    unsigned size;
};
struct pool_header {
    pool *first;
    unsigned field_4, field_8, field_c, field_10;
    __forceinline void Clear()
    {
        first = 0;
        field_4 = field_8 = 0;
        field_c = field_10 = 0;
    }
};
struct ThreadState {
    char pad_0[8];
    pool_header pools[47];         // 0x008
    char pad_3b4[0x450 - 0x3b4];
    unsigned used[47];             // 0x450
    unsigned peak[47];             // 0x50c
    unsigned count[47];            // 0x5c8
    char pad_684[0xdc48 - 0x684];
    int blocks;                    // 0xdc48
    int field_dc4c;
    int maxNumber;                 // 0xdc50
    char pad_dc54[0xdd30 - 0xdc54];
    int keepPools;                 // 0xdd30
};
extern __declspec(thread) ThreadState tls_0;
extern char g_103f9978[];          // MEMALLO::FreedPools
extern "C" __declspec(dllimport) void *__stdcall InterlockedPushEntrySList(void *, void *);
extern "C" __declspec(dllimport) void __cdecl free(void *);
extern "C" void *__cdecl memset(void *, int, unsigned);

char *__fastcall getmem(unsigned pool, unsigned size);

void __fastcall FgBuildNullFlowGraph(tagFUNC *, Tuple *, Tuple *, int);

// @ 0x100aa370 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,35,15,16,17,18,19,20,21,22,23,24,25,26,29,30,31,32,33,34~,27,28/36,37,47,48,38,39,40,41,42,43,44,45,46; counts entry=100000 fill L4#1=1/50 L6#1=95/5 L7#1=1/9 L9#1=1/9 L22#1=0/1 L22#2=1/0 L26#1=1/9 L31#1=1/5 L33#1=1/0 L42#1=1/9 L43#1=1/9 L57#1=3/1 L59#1=1/0 L68#1=1/9 L69#1=1/3 L96#1=1/0 L102#1=9/1 L114#1=9/1; frame align pad; copyprop L31#2 off; copyprop L57#2 off; prio next2$1 first; reg t694 ecx; reg t701 eax; reg t702 eax
void __fastcall FgFreeExistingGraph(tagFUNC *f)
{
    Tuple *end = f->graph->last->last;
    Tuple *next;
    for (Tuple *t = f->graph->first->marker->next; t != end; t = next) {
        next = t->next;
        if (t->kind == 0x19) {
            if (t->prev)
                t->prev->next = next;
            if (t->next)
                t->next->prev = t->prev;
            t->prev = 0;
            t->next = 0;
            Tuple::Free(t);
        }
    }
    tagBLOCK *head = f->graph->first;
    tagBLOCK *tail = f->graph->last;
    Tuple *first = head->marker;
    Tuple *last = tail->last;
    if ((f->flags & 0x80000)
        || (f->symbol->info
            && f->symbol->info->field_34)) {
        if (head != tail)
            FgBuildNullFlowGraph(f, first, last, 0);
    } else {
        if (!tls_0.keepPools) {
            // MEMALLO::freemem(3), inlined by the profile: hand the pool's blocks back, big ones to the heap.
            pool *first3 = tls_0.pools[3].first;
            pool *prev3 = 0;
            pool *next3;
            for (pool *p3 = first3; p3; p3 = next3) {
                next3 = p3->next;
                if (p3->size > 0xff8) {
                    if (prev3)
                        prev3->next = next3;
                    else
                        first3 = next3;
                    free(p3);
                } else
                    prev3 = p3;
            }
            if (prev3) {
                while (first3) {
                    next3 = first3->next;
                    InterlockedPushEntrySList(g_103f9978, first3);
                    first3 = next3;
                }
            }
            tls_0.pools[3].Clear();
            tls_0.used[3] = 0;
            tls_0.peak[3] = 0;
            tls_0.count[3] = 0;
            // MEMALLO::freemem(2) likewise.
            pool *first2 = tls_0.pools[2].first;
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
                } else
                    prev2 = p2;
            }
            if (prev2) {
                while (first2) {
                    next2 = first2->next;
                    InterlockedPushEntrySList(g_103f9978, first2);
                    first2 = next2;
                }
            }
            tls_0.pools[2].Clear();
            tls_0.used[2] = 0;
            tls_0.peak[2] = 0;
            tls_0.count[2] = 0;
        }
        // FgBuildNullFlowGraph with FgInitialize and FgInsertBlock inlined.
        tls_0.maxNumber = 0;
        tls_0.blocks = 0;
        tagFLOWGRAPH *graph = (tagFLOWGRAPH *)getmem(3, sizeof(tagFLOWGRAPH));
        graph->first = 0;
        graph->last = 0;
        graph->field_8 = 0;
        graph->field_c = 0;
        graph->pool = 3;
        graph->blockSize = 0xe0;
        graph->arcSize = 0x38;
        graph->freeBlocks = 0;
        graph->freeArcs = 0;
        f->graph = graph;
        tagFLOWGRAPH *into = f->graph;
        tagBLOCK *block = into->freeBlocks;
        if (block) {
            into->freeBlocks = block->next;
            memset(block, 0, into->blockSize);
        } else
            block = (tagBLOCK *)getmem(into->pool, into->blockSize);
        block->prev = into->last;
        if (into->first)
            into->last->next = block;
        else
            into->first = block;
        into->last = block;
        block->marker = first;
        block->last = last;
        block->number = -1;
        block->field_be = 0;
        block->field_c0 = -1;
        first->field_28 = (int)block;
        tagBLOCK *before = block->prev;
        if (before)
            before->last = first;
    }
}
