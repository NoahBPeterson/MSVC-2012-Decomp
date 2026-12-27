// Fold away the regions assigned to this physical register. A veto ends the whole scan.
#include "tuple.h"
#include <string.h>
#include "context.h"
#pragma intrinsic(memset)

struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;
};
struct tagNCOLLOAD {
    char pad_0[0x14];
    unsigned position;
    unsigned defPosition;
    unsigned char flags;
};
struct tagNCOLREGION {
    tagNCOLREGION *next;
    char pad_4[0x18];
    tagSYM *reg;
};
struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;
    tagNCOLREGION *regions;
    char pad_c[8];
    tagNCOLTUPNUMLIST *defs;
    tagNCOLTUPNUMLIST *uses;
    char pad_1c[8];
    tagBV *field_24;
    char pad_28[0x34];
};
tagSYM *MscGetCorrespondingXMMRegister(tagSYM *, int);
int NColMdNoFoldBenefit(Tuple *, Tuple *, tagSYM *, unsigned char);
int NColLoadCanBeRecalcd(tagNCOLLIFETIME *, tagNCOLLOAD *, unsigned);
void NColFoldAwayRegion(tagNCOLREGION *, tagNCOLLIFETIME *, Tuple *);

// @ 0x100ca950 forced 0,1,2,3,4,5,17,18,19,20,6,9,7,8,10,15,11,12,14,16,13~; frame align pad; reg t311 eax; reg _pos$1 edx; reg _pos$1#2 eax
void NColSpillAllocatedReg(tagSYM *sym)
{
    tagNCOLLOAD load;
    memset(&load, 0, sizeof(load));
    for (unsigned i = 1; i <= tlsContext.candidateCount; ++i) {
        tagNCOLLIFETIME *life = &tlsContext.candidates[i];
        if (life->field_24)
            return;
        for (tagNCOLREGION *r = life->regions; r; r = r->next) {
            if (!r->reg || MscGetCorrespondingXMMRegister(r->reg, 0) != sym)
                continue;
            unsigned def = life->defs->position;
            Tuple *instr = tlsContext.tuples[def];
            Tuple *src = instr->src;
            while (src && src->kind != KIND_REG)
                src = src->next;
            tagSYM *candidate = life->sym;
            for (tagNCOLTUPNUMLIST *use = life->uses; use; use = use->next) {
                unsigned pos = use->position;
                if (NColMdNoFoldBenefit(tlsContext.tuples[pos], instr, candidate, 0) == 0x7fffffff)
                    return;
                if (src) {
                    load.position = pos;
                    if (!NColLoadCanBeRecalcd(life, &load, def))
                        return;
                }
            }
            NColFoldAwayRegion(r, life, instr);
            r->reg = 0;
        }
    }
}
