#include "tuple.h"
#include "context.h"

struct OpInfo {
    int field_0;
    int field_4;
    int field_8;
};

// @ 0x10253980 exact
int __fastcall SchmdBlockNeedPreSchedule(Tuple *first, Tuple *last)
{
    int instructions = 0;
    int type5Count = 0;
    int qualifying = 0;
    for (Tuple *t = first; t != last; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR) {
            ++instructions;
            if (t->type.BaseType() == 5) {
                ++type5Count;
                unsigned opcode = t->opcode;
                int cost = opcode < 0x4f5 ? ((OpInfo *)((void *&)tlsContext.opInfo))[opcode].field_4 : 0;
                int latency = opcode < 0x4f5 ? ((OpInfo *)((void *&)tlsContext.opInfo))[opcode].field_0 : 0;
                if (cost < latency)
                    ++qualifying;
            }
        }
    }
    if (qualifying >= 1 && type5Count > 0.5 * instructions)
        return 1;
    return 0;
}
