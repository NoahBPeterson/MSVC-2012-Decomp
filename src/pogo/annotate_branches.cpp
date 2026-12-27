// After the flow graph has its counts: each profiled branch gets how often it was taken and not taken.
#include "accessors.h"
#include "context.h"

CHECKED_READ(opcode)

struct tagPROBEINFO {
    char pad_0[0x16];
    unsigned short flags_16;             // 0x16, 0x10: the record has its counts already
};

struct tagARC {
    tagARC *next;                        // the block's next successor
    char pad_4[0x14];
    __int64 count;                       // 0x18
    unsigned char counted;               // 0x20
};

enum { KIND_BRANCH = 0x11, OPGOTO = 0x54d };

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;                     // 8
    unsigned char kind;                  // 0xc
    char pad_d[0xb];
    Tuple *prev;                         // 0x18
    char pad_1c[0xc];
    tagPROBEINFO *probe;                 // 0x28
    char pad_2c[0x10];
    Tuple *condition;                    // 0x3c
};

struct tagBLOCK {
    tagBLOCK *next;
    char pad_4[8];
    tagARC *successors;                  // 0xc
    char pad_10[0x10];
    Tuple *last;                         // 0x20
    char pad_24[0x98];
    unsigned char counted;               // 0xbc
    char pad_bd[0x13];
    __int64 count;                       // 0xd0
};
struct tagFLOWGRAPH {
    tagBLOCK *head;
};
struct tagFUNC {
    int field_0[2];
    tagFLOWGRAPH *blocks;                // 8
};

enum POGOBRANCHSTATUS { PBS_4 = 4 };

POGOBRANCHSTATUS __fastcall PogoGetBranchStatus(tagPROBEINFO *);
void __fastcall PogoTakenNotTaken(tagBLOCK *, tagARC **taken, tagARC **notTaken);
void __fastcall PogoAnnotateBranch(Tuple *, __int64 taken, __int64 notTaken);

#define IS_CBRANCH_OP(op)                                                                       \
    ((op) == OPGOTO || ((op) > 0x5bb && (op) < 0x71d && (op) != 0x627 && (op) != 0x63f &&      \
                        (op) != 0x6ae && (op) != 0x6af))

// The count of an arc or a block; asking for one that was never set shows that the counts do not add up.
static __forceinline __int64 CountOf(tagARC *arc)
{
    if (!arc->counted)
        tlsContext.badCounts = 1;
    return arc->count;
}
static __forceinline __int64 CountOf(tagBLOCK *block)
{
    if (!block->counted)
        tlsContext.badCounts = 1;
    return block->count;
}

// @ 0x10201b30 exact
// __restrict: the original reads half of the count before it stores notTaken, whose address is taken below.
void __fastcall PogoAnnotateBranches(tagFUNC *func)
{
    for (tagBLOCK *block = func->blocks->head; block; block = block->next) {
        Tuple *t = block->last->prev;
        if (t->kind != KIND_BRANCH || !(t->condition || IS_CBRANCH_OP(Read_opcode(t))) || Read_opcode(t) == OPGOTO)
            continue;
        if (t->probe->flags_16 & 0x10)
            continue;
        tagARC *taken, *notTaken;
        if (PogoGetBranchStatus(t->probe) == PBS_4 && !block->successors->next) {
            tagARC *__restrict only = block->successors;
            notTaken = only;
            PogoAnnotateBranch(t, 0, only->count);
            continue;
        }
        PogoTakenNotTaken(block, &taken, &notTaken);
        __int64 takenCount = CountOf(taken);
        __int64 notTakenCount;
        if (notTaken)
            notTakenCount = CountOf(notTaken);
        else
            notTakenCount = CountOf(block) - takenCount;
        PogoAnnotateBranch(t, takenCount, notTakenCount);
    }
}
