// One-time setup of the inliner's limits and tables.
#include "accesscontrolled.h"
extern AccessControlled<int, ValidateNoWorkerWrite> InliningVolume;
extern AccessControlled<int, ValidateNoWorkerWrite> MaxInlineeSize;
void __fastcall InlInitNative();
void __fastcall InlInitNativeByte();
void __fastcall InlInitWvm();

// @ 0x100fbee0 exact
void __fastcall InlInit()
{
    int volume = InliningVolume.value;
    if (volume <= 6) {
        MaxInlineeSize.value = 0x10 << volume;
        InlInitNative();
        InlInitNativeByte();
        InlInitWvm();
        return;
    }
    MaxInlineeSize.value = 1000;
    InlInitNative();
    InlInitNativeByte();
    InlInitWvm();
}
