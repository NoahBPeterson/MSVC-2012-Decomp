// Pogo flowgraph probability computation.

#include "fleet/tuple_s080.h"

extern "C" long __cdecl allmul(long, long, long, long);
extern "C" long __cdecl alldiv(long, long, long, long);

struct BpInstr {
    BpInstr *next;                                  // 0x0
    char pad_4[0x18 - 0x4];
    __int64 count;                                  // 0x18
    char pad_20[0x28 - 0x20];
    __int64 prob;                                   // 0x28
};
struct BpBlock {
    BpBlock *next;                                  // 0x0
    char pad_4[0xc - 0x4];
    BpInstr *head;                                  // 0xc
};
struct BpFuncBody {
    BpBlock *first;                                 // 0x0
};
struct tagFUNC {
    char pad_0[8];
    BpFuncBody *field_8;                            // 0x8
};

// @ 0x10222ce0 exact
void __fastcall BpComputeFlowgraphPogoProbabilities(tagFUNC *func)
{
    for (BpBlock *block = func->field_8->first; block; block = block->next) {
        __int64 sum = 0;
        int count = 0;
        for (BpInstr *instr = block->head; instr; instr = instr->next) {
            count++;
            sum += instr->count;
        }
        // Each instruction gets its share of 100,000,000; a block whose
        // counts sum to zero splits the total evenly.
        for (BpInstr *instr = block->head; instr; instr = instr->next) {
            if (sum)
                instr->prob = instr->count * 100000000 / sum;
            else
                instr->prob = 100000000 / count;
        }
    }
}
