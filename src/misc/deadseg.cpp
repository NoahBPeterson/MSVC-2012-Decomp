// Dead-segment remapping in misc.obj.
#include "tuple.h"
#include "accesscontrolled.h"


extern AccessControlled<int, ValidateNoWorkerWrite> PogoDataLayout;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Data;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Const;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Bss;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> DeadData;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> DeadConst;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> DeadBss;

// @ 0x101d63a0 exact
void __fastcall MscSetDeadSegment(tagSYMBOL *sym)
{
    tagSYMBOL *seg = *(tagSYMBOL **)((char *)sym + 0xc);
    if (!PogoDataLayout.value)
        return;
    if (!(*(unsigned char *)((char *)sym + 0x20) & 0x20)) {
        // Untagged symbol: point its segment at the matching dead segment.
        tagSYMBOL *value;
        if (seg == Data.value)
            value = DeadData.value;
        else if (seg == Const.value)
            value = DeadConst.value;
        else if (seg == Bss.value)
            value = DeadBss.value;
        else
            return;
        *(tagSYMBOL **)((char *)sym + 0xc) = value;
        return;
    }
    // Tagged segment: retag it as the dead kind of segment it currently names.
    int tag = (signed char)*(char *)((char *)seg + 0x4c);
    tagSYMBOL *dead;
    switch (tag) {
    case 1:
        if (*(tagSYMBOL **)((char *)seg + 0x5e) != Data.value)
            return;
        dead = DeadData.value;
        *(unsigned char *)((char *)seg + 0x4c) = 0x22;
        *(tagSYMBOL **)((char *)seg + 0x5e) = dead;
        return;
    case 3:
        if (*(tagSYMBOL **)((char *)seg + 0x5e) != Bss.value)
            return;
        dead = DeadBss.value;
        *(unsigned char *)((char *)seg + 0x4c) = 0x24;
        *(tagSYMBOL **)((char *)seg + 0x5e) = dead;
        return;
    case 4:
        if (*(tagSYMBOL **)((char *)seg + 0x5e) != Const.value)
            return;
        dead = DeadConst.value;
        *(unsigned char *)((char *)seg + 0x4c) = 0x23;
        *(tagSYMBOL **)((char *)seg + 0x5e) = dead;
        return;
    default:
        return;
    }
}
