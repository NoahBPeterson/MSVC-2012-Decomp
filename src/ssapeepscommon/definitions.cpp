#include "ssa.h"
#include "context.h"

void SsaRemoveAllUses(Tuple *);
void SsaAddAllUses(Tuple *);

// @ 0x1013f760 forced 0,2,3,1
unsigned CleanSsaBaseSet(unsigned set)
{
    while (tlsContext.parentSet[set])
        set = tlsContext.parentSet[set];
    return set;
}

// @ 0x100804f0 exact
Tuple *PpSsaFindDef(Tuple *use, Tuple **definition)
{
    Tuple *def = use->udLink;
    *definition = def;
    if (def) {
        // The tag is read as a value: the assume keeps the full-width `and ecx, 3` before the byte compare.
        int tag = def->field_14 & 3;
        __assume(tag <= 3);
        if ((unsigned char)tag == 2)
            return def->udLink;
    }
    return 0;
}

// @ 0x1008d490 forced frame align pad
void PpSsaTupAppendSrc(Tuple *instruction, Tuple *source)
{
    SsaRemoveAllUses(instruction);
    Tuple::AppendSrc(instruction, source);
    SsaAddAllUses(instruction);
}

// @ 0x1019e5b0 forced frame align pad
void PpSsaTupRemoveSrc(Tuple *instruction, Tuple *source)
{
    SsaRemoveAllUses(instruction);
    Tuple::RemoveSrc(instruction, source);
    SsaAddAllUses(instruction);
}
