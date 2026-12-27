// build: /GS
// Allocating one value: can its definition be repeated at the uses, then a register for region after region.
#include "fleet/tuple_s003.h"
#include <malloc.h>
#include "context.h"

struct tagBV;
struct tagNCOLPHYSREGAVAILS;

struct tagSYM {
    char pad_0[0x20];
    unsigned index;                                 // 0x20
};
struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;                              // 0x4
};
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;
    tagNCOLTUPRGN *prev;
    unsigned start;                                 // 0x8
    unsigned end;                                   // 0xc
};
struct tagNCOLREGION {
    tagNCOLREGION *next;
    char pad_4[0xc];
    tagNCOLTUPRGN *ranges;                          // 0x10
    tagNCOLTUPNUMLIST *defs;                        // 0x14
    tagNCOLTUPNUMLIST *uses;                        // 0x18
    char pad_1c[8];
    unsigned start;                                 // 0x24
    unsigned end;                                   // 0x28
    char pad_2c[0x14];
};
enum {
    LIFE_FOLDED = 1,
    LIFE_RECALCULATED = 2,
    LIFE_MANY_DEFS = 0x40,
    LIFE_DONE = 0x100
};
struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;                                    // 0x4
    tagNCOLREGION *regions;                         // 0x8, those that are done
    char pad_c[4];
    tagNCOLTUPRGN *ranges;                          // 0x10
    tagNCOLTUPNUMLIST *defs;                        // 0x14
    tagNCOLTUPNUMLIST *uses;                        // 0x18
    char pad_1c[8];
    tagBV *needRegister;                            // 0x24, the uses that cannot do without a register
    char pad_28[0x10];
    tagSYM *wanted;                                 // 0x38, the register it would like
    tagNCOLTUPRGN *window;                          // 0x3c, where; on the list of that register until it has its turn
    unsigned start;                                 // 0x40
    unsigned end;                                   // 0x44
    char pad_48[4];
    unsigned flags;                                 // 0x4c
};
// What one use gains from finding the value in a register, against having the definition folded into it.
struct tagNCOLUSEBENEFITS {
    tagNCOLUSEBENEFITS *next;
    unsigned position;                              // 0x4
    int benefit;                                    // 0x8
};
enum { NEVER = 0x7fffffff };

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled {
    T value;
public:
    __forceinline operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

char *getmem(unsigned pool, unsigned size);
unsigned char SbvTestBit(tagBV *, unsigned long);
int NColMdIsFoldableDef(Tuple *);
int NColMdNoFoldBenefit(Tuple *, Tuple *, tagSYM *, unsigned char);
int NColCanRecalc(tagNCOLLIFETIME *, unsigned);
void NColCheckCanUseLoadedMemOpr(tagNCOLLIFETIME *);
tagNCOLPHYSREGAVAILS *NColIdentifyExtraPhysAvail(tagNCOLLIFETIME *);
void NColRestoreExtraPhysAvail();
void NColCalcFixupCodeForLifetime(tagNCOLLIFETIME *);
void NColHandleFolds(tagNCOLLIFETIME *);
void NColFoldRecalcs(tagNCOLLIFETIME *);
void NColUpdateRegisterUsage(tagNCOLLIFETIME *);
tagNCOLREGION *NColProcessCandidateRegion(tagNCOLLIFETIME *, tagNCOLREGION *, tagNCOLREGION *, tagNCOLUSEBENEFITS *, Tuple *, int);

static __forceinline tagNCOLTUPRGN *CopyRanges(tagNCOLTUPRGN *from)
{
    tagNCOLTUPRGN *head = 0, *tail = 0;
    for (; from; from = from->next) {
        tagNCOLTUPRGN *copy = (tagNCOLTUPRGN *)getmem(8, sizeof(tagNCOLTUPRGN));
        copy->start = from->start;
        copy->end = from->end;
        if (tail) {
            copy->prev = tail;
            tail->next = copy;
        } else {
            head = copy;
        }
        tail = copy;
    }
    return head;
}
static __forceinline tagNCOLTUPNUMLIST *CopyPositions(tagNCOLTUPNUMLIST *from)
{
    tagNCOLTUPNUMLIST *head = 0, *tail = 0;
    for (; from; from = from->next) {
        tagNCOLTUPNUMLIST *copy = (tagNCOLTUPNUMLIST *)getmem(8, sizeof(tagNCOLTUPNUMLIST));
        copy->position = from->position;
        if (tail)
            tail->next = copy;
        else
            head = copy;
        tail = copy;
    }
    return head;
}

static __forceinline Tuple *TupleAt(unsigned position) { return tlsContext.tuples[position]; }

// Lists what each use gains from a register. Returns whether the definition can be repeated at every use; *readsRegister
// is set when it reads one, which has to hold the same value there.
static __forceinline int FindUseBenefits(tagNCOLLIFETIME *life, Tuple *def, tagSYM *sym, int *readsRegister,
                                         tagNCOLUSEBENEFITS **list)
{
    if (NColMdIsFoldableDef(def) && NColCanRecalc(life, 0)) {
        tagBV *needRegister = life->needRegister;
        for (Tuple *src = def->src; src; src = src->next) {
            if (src->kind == KIND_REG) {
                *readsRegister = 1;
                break;
            }
        }
        tagNCOLUSEBENEFITS *tail = 0;
        if (!life->uses)                            // for the bytes: without it c2 keeps one variable for both results
            return 1;
        int foldable = 1;
        for (tagNCOLTUPNUMLIST *use = life->uses; use; use = use->next) {
            unsigned position = use->position;
            int benefit;
            if (needRegister && SbvTestBit(needRegister, position)) {
                benefit = NEVER;
                foldable = 0;
            } else {
                benefit = NColMdNoFoldBenefit(TupleAt(position), def, sym, 0);
                if (benefit == NEVER)
                    foldable = 0;
            }
            tagNCOLUSEBENEFITS *entry = (tagNCOLUSEBENEFITS *)_alloca(sizeof(tagNCOLUSEBENEFITS));
            entry->benefit = benefit;
            entry->position = position;
            entry->next = 0;
            if (*list)
                tail->next = entry;
            else
                *list = entry;
            tail = entry;
        }
        return foldable;
    }
    return 0;
}

static __forceinline Tuple *FirstDefinition(tagNCOLLIFETIME *life)
{
    if (!life->defs)
        return 0;
    CContext *state = &tlsContext;
    __assume(state != 0);                           // keeps the address in a register (docs/codegen.md)
    return state->tuples[life->defs->position];
}

// @ 0x10068300 forced 0,2,3,4,5,6,8,9,27,28,29,30,31,32,34,35,36,38,39,40,41,42,43,45,46,47,48,49,50,51,53,54,55,56,57,59,62,68,52,37,63,65,67,44,10,13,14,11,12,15,16,17,18,21,22,23,25,26,24,7,64,66,58,33,60,61,19,20,1; frame align pad
void NColProcessCandidate(tagNCOLLIFETIME *life)
{
    tagSYM *sym = life->sym;
    int readsRegister = 0;
    tagNCOLUSEBENEFITS *benefits = 0;
    Tuple *def = FirstDefinition(life);

    if (tlsContext.optimizing && !FWvmSafe && def) {
        if (life->defs->next)
            life->flags |= LIFE_MANY_DEFS;
        if (!FindUseBenefits(life, def, sym, &readsRegister, &benefits))
            NColCheckCanUseLoadedMemOpr(life);
    }
    if (tlsContext.optimizing && !FWvmSafe)
        tlsContext.extraRegs = NColIdentifyExtraPhysAvail(life);
    else
        tlsContext.extraRegs = 0;

    tagNCOLREGION *region = (tagNCOLREGION *)getmem(8, sizeof(tagNCOLREGION));
    region->ranges = CopyRanges(life->ranges);
    region->defs = CopyPositions(life->defs);
    region->uses = CopyPositions(life->uses);
    region->start = life->start;
    region->end = life->end;
    tagNCOLREGION *rest = region;
    do {
        region = rest;
        rest = rest->next;                          // on its own: it keeps `region` from being read through `rest`
        rest = NColProcessCandidateRegion(life, region, rest, benefits, def, readsRegister);
        region->next = life->regions;
        life->regions = region;
    } while (rest);

    NColCalcFixupCodeForLifetime(life);
    if (life->flags & LIFE_FOLDED)
        NColHandleFolds(life);
    if (life->flags & LIFE_RECALCULATED) {
        if (life->flags & LIFE_MANY_DEFS)
            NColFoldRecalcs(life);
    }
    NColUpdateRegisterUsage(life);
    tagNCOLTUPRGN *window = life->window;
    if (window) {
        if (window->next)
            window->next->prev = window->prev;
        if (window->prev)
            window->prev->next = window->next;
        else
            tlsContext.tls_f6a0[life->wanted->index] = window->next;
    }
    NColRestoreExtraPhysAvail();
    life->flags |= LIFE_DONE;
}
