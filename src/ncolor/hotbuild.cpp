// Building the hot zones from a function's blocks.
#include "context.h"

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled {
public:
    T value;
    __forceinline operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

struct tagBLOCK;

struct LoopInfo {
    char pad_0[0x14];
    tagBLOCK *tail;                                 // 0x14
    tagBLOCK *header;                               // 0x18
};

struct tagHOTZONE {
    tagHOTZONE *parent;                             // 0x00
    char pad_4[0x14];
    __int64 count;                                  // 0x18
};

struct tagBLOCK {
    tagBLOCK *prev;                                 // 0x00
    tagBLOCK *next;                                 // 0x04
    char pad_8[0xa4];
    LoopInfo *loop;                                 // 0xac
    int field_b0;                                   // 0xb0
    tagHOTZONE *zone;                               // 0xb4
    int number;                                     // 0xb8
    short field_bc;                                 // 0xbc
    short loopDepth;                                // 0xbe
    char pad_c0[0x10];
    __int64 pogoCount;                              // 0xd0
};

struct tagFUNC {
    char pad_0[0x8];
    tagBLOCK *firstBlock;                           // 0x08
};

unsigned int __fastcall PogoFgScaleCount(__int64);
tagHOTZONE *__fastcall NColLeaveLoopZone(tagHOTZONE *, tagBLOCK *);
tagHOTZONE *__fastcall NColEnterHotZone(tagHOTZONE *, tagBLOCK *, long);
tagHOTZONE *__fastcall NColLeaveHotZone(tagHOTZONE *, tagBLOCK *, unsigned int);
void __fastcall NColFindHotZoneEntryExits(tagHOTZONE *);

// @ 0x10082040 forced 0,1,2,22,23,26,32,33,36,24,25,27,28,30,31,29,34/3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,35; frame align on
void __fastcall NColBuildHotZones(tagFUNC *func)
{
    tagHOTZONE *zone = 0;
    unsigned curWeight = 0;

    for (tagBLOCK *blk = func->firstBlock->next; blk; blk = blk->next) {
        if (tlsContext.profileMode == 2 && tlsContext.optimizing && !FWvmSafe && tlsContext.favorSpeed) {
            tagBLOCK *prev = blk->prev;
            if (prev && prev->loop && prev->loop->tail == prev) {
                zone = NColLeaveLoopZone(zone, prev);
                curWeight = (unsigned)(zone ? zone->count : 0);
            }
            unsigned count = PogoFgScaleCount(blk->pogoCount);
            if (blk->loop && blk->loop->header == blk) {
                zone = NColEnterHotZone(zone, blk, 0);
                curWeight = 0;
            }
            while (count < curWeight) {
                zone = NColLeaveHotZone(zone, blk->prev, count);
                curWeight = (unsigned)(zone ? zone->count : 0);
            }
            if (count > curWeight) {
                zone = NColEnterHotZone(zone, blk, (long)count);
                curWeight = count;
            }
        } else {
            tagBLOCK *prev = blk->prev;
            if (prev && prev->loop && prev->loop->tail == prev)
                zone = NColLeaveLoopZone(zone, prev);
            if (blk->loop && blk->loop->header == blk) {
                long depth = blk->loopDepth < 5 ? blk->loopDepth : 5;
                zone = NColEnterHotZone(zone, blk, depth);
            }
        }
        blk->zone = zone;
    }

    while (zone)
        zone = NColLeaveHotZone(zone, func->firstBlock->prev, 0);

    NColFindHotZoneEntryExits(tlsContext.zones);
}
