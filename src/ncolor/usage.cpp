// build: ltcg
// Updating how often each register is used, and folding or spilling the values.
#include "fleet/ncolor_internal_s003.h"
#include "accessors.h"
CHECKED_READ(flags)
CHECKED_READ(end)

struct tagSYM;

struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;
    int field_4;
    unsigned start;                                 // 0x8
    unsigned end;                                   // 0xc
};

struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;                              // 0x4
};

struct tagNCOLREGION {
    tagNCOLREGION *next;
    char pad[0xc];
    tagNCOLTUPRGN *ranges;                          // 0x10
    tagNCOLTUPNUMLIST *defs;                        // 0x14
    tagNCOLTUPNUMLIST *uses;                        // 0x18
    tagSYM *physreg;                                // 0x1c
    char pad2[0x18];
    unsigned flags;                                 // 0x38
};

struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;                                    // 0x4
    tagNCOLREGION *regions;                         // 0x8
    char pad[0x14];
    tagBV *field_20;                                // 0x20
    char pad2[0x28];
    unsigned flags;                                 // 0x4c
};

struct AllocatorTls {
    char pad_0[0xdcec];
    int canFold;
    char pad_dcf8[0xf650 - 0xdcf8];
    unsigned *blockOf;
    Tuple **instructions;
};
struct ThreadBlock {
    char pad_0[8];
    AllocatorTls state;
};
__declspec(thread) ThreadBlock tls_0;
// The original reads the thread state again where one plain access would be read once. Reached through a checked pointer
// (State) a field is a value of its own beside the direct read; which read uses which form was found by comparing the code.
static __forceinline AllocatorTls *State()
{
    AllocatorTls *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

int NColIsFoldableSingleton(tagNCOLREGION *, tagNCOLLIFETIME *);
void NColReserveRange(tagSYM *, tagNCOLTUPRGN *, tagNCOLLIFETIME *, int);
// A stand-in for the body in src/ncolor/update_physreg.cpp; it shows c2 what the link knew: the last argument is not read.
// (NColReserveRange and NColReserveRegion belong to the stand-in; the original has no such functions.)
__declspec(noinline) void NColUpdatePhysregAvail(tagSYM *reg, tagNCOLREGION *region, tagNCOLLIFETIME *life, int reserveStart, int)
{
    for (tagNCOLTUPRGN *range = region->ranges; range; range = range->next)
        NColReserveRange(reg, range, life, reserveStart);
}

// A second caller, as other files have them: without it the link writes this file's one value of reserveStart into the stand-in.
void NColReserveRegion(tagSYM *reg, tagNCOLREGION *region, tagNCOLLIFETIME *life, int reserveStart)
{
    NColUpdatePhysregAvail(reg, region, life, reserveStart, 0);
}
// The matched text is in walks.cpp; the body stands here again because the code below depends on the compiler knowing that
// it changes nothing.
__declspec(noinline) int NColOnlySingletonTupRgns(tagNCOLREGION *region)
{
    for (tagNCOLTUPRGN *range = region->ranges; range; range = range->next)
        if (range->start != range->end)
            return 0;
    return 1;
}
void NColDoReplaceWithMem(tagNCOLREGION *, tagSYM *, tagNCOLLIFETIME *);
unsigned char SbvTestBit(tagBV *, unsigned long);

// @ 0x10069e00 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,23,24,27,19,20,17,18~,21,22,25,26; speed off; recalc k0#1 off; counts entry=10000000 fill L4#1=20000/9980000 L4#2=19960/9960040 L7#1=9385386/637431 L10#1=18771/9366615 L10#2=18733/9347882 L10#3=6944851/2403031 L14#1=1508010/5437582 L14#2=10875/5426707 L14#3=5393775/32932 L5#1=9960040/10022817 L10#4=2385613/17418 L10#5=16677/741 L14#4=18871/14061 L14#5=1850/12211; prio s22 15; reg t364 edx; reg start$1#1 ecx; recalcload start$1 off; order 10 4 < 3
void NColUpdateRegisterUsage(tagNCOLLIFETIME *life)
{
    tagSYM *sym = life->sym;
    tagNCOLREGION *region = life->regions;
    if (tls_0.state.canFold && !FWvmSafe.value) {
        for (; region; region = region->next) {
            tagSYM *physreg = region->physreg;
            if (!physreg)
                continue;
            if (!(Read_flags(region) & 0x20) && !(Read_flags(region) & 2) &&
                (!region->ranges->next || (!region->defs && NColOnlySingletonTupRgns(region)))) {
                unsigned start = region->ranges->start;
                if (tls_0.state.blockOf[start] == tls_0.state.blockOf[Read_end(region->ranges)] && (State()->instructions[start]->flags & TUPLE_IS_INSTR) &&
                    NColIsFoldableSingleton(region, life) &&
                    (region->uses || SbvTestBit(life->field_20, region->defs->position))) {
                    NColDoReplaceWithMem(region, sym, life);
                    region->physreg = 0;
                    life->flags |= 4;
                    continue;
                }
            }
            NColUpdatePhysregAvail(physreg, region, life, 0, 0);
        }
    } else {
        for (; region; region = region->next)
            if (region->physreg)
                NColUpdatePhysregAvail(region->physreg, region, life, 0, 0);
    }
}
