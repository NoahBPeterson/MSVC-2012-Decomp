#include "ssa.h"
#include "context.h"

struct SsaUse {
    void *sym;                      // 0x00
    Tuple *use;                     // 0x04
};

struct SsaDefUses {
    unsigned count;                 // 0x00
    unsigned capacity;              // 0x04
    SsaUse *list;                   // 0x08
};

// Count the uses of a definition that are real instructions, following the uses that stand for other definitions.
// @ 0x101e4cc0 exact
int SsaCountRealUses(int defNo)
{
    int total = 0;
    for (unsigned i = 0; i < tlsContext.uses[defNo].count; i++) {
        Tuple *use = tlsContext.uses[defNo].list[i].use;
        Tuple *def = use->field_34;
        if (def && (def->field_14 >> 2)) {
            unsigned next = def->field_14 >> 2;
            unsigned char op = use->secondary_opcode;
            if (op == 1 || op == 0x12 || op == 2) {
                total += SsaCountRealUses(next);
                continue;
            }
        }
        total++;
    }
    return total;
}
