// Replacing the loads of a spilled candidate by computing its value again at every use.
#include <string.h>
#pragma intrinsic(memset)
#include "tuple.h"
#include "context.h"

struct SymHome {
    char pad_0[0x38];
    unsigned candidate;                             // 0x38
};
struct tagSYM {
    unsigned short type;                            // the register's type; its low 12 bits are the size
    char pad_2[0xa];
    SymHome *home;                                  // 0xc
};
struct tagBV;
struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;                              // 0x4
};
struct tagNCOLLOAD {
    tagNCOLLOAD *next;
    int field_4;
    Tuple *def;                                     // 0x8: the definition it reloads
    int field_c;
    unsigned block;                                 // 0x10: for a load at a block's start, the block
    unsigned position;                              // 0x14
    unsigned defPosition;                           // 0x18
    unsigned char flags;                            // 0x1c
};
enum {
    LOAD_AT_BLOCK = 1,                              // at the start of a block (tlsContext.blockData[block].firstPosition)
    LOAD_2 = 2,
    LOAD_8 = 8,
    LOAD_10 = 0x10,
};
struct tagNCOLREGION {
    tagNCOLREGION *next;
    char pad_4[0x10];
    tagNCOLTUPNUMLIST *defs;                        // 0x14
    tagNCOLTUPNUMLIST *uses;                        // 0x18
    int field_1c;
    tagNCOLLOAD *loads;                             // 0x20
    char pad_24[0x14];
    unsigned char flags;                            // 0x38
};
enum { REGION_FLAG_2 = 2 };
struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;                                    // 0x4
    tagNCOLREGION *regions;                         // 0x8: none when the candidate has no register anywhere
    char pad_c[0x14];
    tagBV *field_20;                                // 0x20: positions tested by SbvTestBit
    tagBV *field_24;                                // 0x24
    char pad_28[0x24];
    unsigned flags;                                 // 0x4c
    char pad_50[0xc];
};
enum { LIFE_FLAG_2 = 2, LOAD_FLAG_4 = 4 };
struct BlockData {
    char pad_0[0x24];
    unsigned firstPosition;                         // 0x24
    char pad_28[0xc];
};
struct FuncInfo {
    char pad_0[0xe4];
    unsigned flags;                                 // 0xe4
};
enum { FUNC_HAS_EH = 0x800000, FUNC_HAS_SEH = 0x4000000 };
enum { OP_114 = 0x114, KIND_MEM = 2, KIND_5 = 5, KIND_6 = 6 };

tagSYM *NColGetPhysregAssignedAtAppear(unsigned, tagNCOLLIFETIME *);
int NColInSpillRange(tagSYM *, unsigned);
int NColCanExtendAlreadyProcessed(unsigned, tagNCOLLIFETIME *, Tuple *, tagNCOLLIFETIME *);
int NColHasLoadAtPoint(tagNCOLLIFETIME *, unsigned);
tagREGION *MscGetNearestEnclosingTryRegion(Tuple *, tagREGION *);
int NColMdIsFoldableDef(Tuple *);
int NColMdNoFoldBenefit(Tuple *, Tuple *, tagSYM *, unsigned char);
void NColRemoveDummyComponentUses(Tuple *, Tuple *, unsigned);
void NColFoldAwayRegion(tagNCOLREGION *, tagNCOLLIFETIME *, Tuple *);
unsigned char SbvTestBit(tagBV *, unsigned long);
int NColCanRecalc(tagNCOLLIFETIME *, unsigned);
int NColLoadCanBeRecalcd(tagNCOLLIFETIME *, tagNCOLLOAD *, unsigned);

#define CANDIDATE(sym) (&tlsContext.candidates[(sym)->home->candidate])
// The register has the operand's size.
#define SAME_SIZE(op, reg) (!((unsigned short)((op)->type.bits ^ (reg)->type) & 0xfff))

// The weight of a point: 1 << its loop depth.
#define WEIGHT(position) (1u << tlsContext.zoneDepth[position])

// For each region of a spilled candidate with one definition: repeat the definition at every use instead of loading
// the value, when every use can take it (NColLoadCanBeRecalcd) and the uses weigh no more than the loads they replace.
// @ 0x100ca6f0 forced 0,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,7,1,2,3,4,5,6,44,45,8,46,39,40,41,42,43/47,48,49,50,51,52,53,54,55,56; speed off; frame align on; counts entry=1600 fill L12#1=4800/1100 L14#1=1100/0 L17#1=1100/0 @23=1000 @24=100 L35#2=1200/0 @79=0 @80=1200 L41#1=1600/0 L44#1=1100/500 L56#1=0/400 L57#1=400/1 L30#1=3200/1600 L32#1=1500/1700 L32#2=100/1600 L35#1=0/100 L21#2=0/300 L23#1=100/0 L47#1=1100/0
void NColFoldRecalcs(tagNCOLLIFETIME *life)
{
    tagNCOLREGION *region = life->regions;
    tagNCOLLOAD load;
    memset(&load, 0, sizeof load);
    tagSYM *sym = life->sym;
    tagBV *noFold = life->field_24;
    for (; region; region = region->next) {
        if (!region->field_1c)
            continue;
        unsigned def;
        Tuple *defTuple;
        if (!region->defs) {
            // no definition in the region: every load reloads the same one
            if (!(region->flags & REGION_FLAG_2))
                continue;
            tagNCOLLOAD *first = region->loads;
            if (!(first->flags & LOAD_FLAG_4))
                continue;
            def = first->defPosition;
            tagNCOLLOAD *l = first->next;
            while (l && (l->flags & LOAD_FLAG_4) && l->defPosition == def)
                l = l->next;
            if (l)
                continue;
            defTuple = first->def;
            if (!NColMdIsFoldableDef(defTuple))
                continue;
        } else {
            def = region->defs->position;
            if (region->defs->next)
                continue;
            if (region->loads || SbvTestBit(life->field_20, def))
                continue;
            defTuple = tlsContext.tuples[def];
            if (!NColMdIsFoldableDef(defTuple) || !NColCanRecalc(life, def))
                continue;
        }
        tagNCOLTUPNUMLIST *use;
        for (use = region->uses; use; use = use->next) {
            unsigned position = use->position;
            if (noFold && SbvTestBit(noFold, position))
                break;
            Tuple *user = tlsContext.tuples[position];
            if (NColMdNoFoldBenefit(user, defTuple, sym, 0) == 0x7fffffff)
                break;
            load.position = position;
            if (!NColLoadCanBeRecalcd(life, &load, def))
                break;
        }
        if (use)
            continue;
        // what the loads cost against what computing again at every use costs: by count when optimising for size,
        // weighted by loop depth for speed
        unsigned loads;
        unsigned uses;
        if (tlsContext.favorSpeed) {
            if (region->defs)
                loads = WEIGHT(def);
            else {
                loads = 0;
                for (tagNCOLLOAD *l = region->loads; l; l = l->next)
                    loads += WEIGHT(l->position);
            }
            uses = 0;
            for (use = region->uses; use; use = use->next)
                uses += WEIGHT(use->position);
        } else {
            if (region->defs)
                loads = 1;
            else {
                loads = 0;
                for (tagNCOLLOAD *l = region->loads; l; l = l->next)
                    loads++;
            }
            uses = 0;
            for (use = region->uses; use; use = use->next)
                uses++;
        }
        if (uses > loads)
            continue;
        for (tagNCOLLOAD *l = region->loads; l; l = l->next)
            if (!(l->flags & (LOAD_AT_BLOCK | LOAD_2 | LOAD_8)))
                NColRemoveDummyComponentUses(tlsContext.tuples[l->position], defTuple, l->position);
        NColFoldAwayRegion(region, life, defTuple);
        region->loads = 0;
        region->field_1c = 0;
    }
}
