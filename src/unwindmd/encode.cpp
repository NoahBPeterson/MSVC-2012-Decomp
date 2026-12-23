#include "unwind.h"
#include "accessors.h"

CHECKED_READ(slots)

struct UnwindOpCodes {
    int slots;
    unsigned short ops[4];
    UnwindOpCodes *next;
};

// @ 0x10192730 forced 0,1,6,2,3,4,5,7,8,9; frame align pad
void UWFlattenUnwindOps(tagWRAPRGN *region)
{
    unsigned slots = region->slots;
    unsigned size = (slots + (slots & 1)) * sizeof(unsigned short);
    if (!size)
        return;
    unsigned short *out = (unsigned short *)getmem(0, size);
    region->flatCodes = out;
    for (UnwindOpCodes *code = (UnwindOpCodes *)region->codes; code; code = code->next) {
        for (int i = 0; i < code->slots; ++i)
            *out++ = code->ops[i];
    }
    if (region->slots & 1)
        *out = 0;
}

struct RegisterInfo {
    char field_0[0x2c];
    unsigned index;
    char field_30[0x34];
};
extern __declspec(thread) RegisterInfo *tls_113f4;
extern __declspec(thread) tagUWLIST tls_119fc[32];

// @ 0x1019ef50 exact
void UWAddSaveItem(tagUWLIST *code, unsigned long reg)
{
    unsigned bank = reg > 16 ? 16 : 0;
    tagUWLIST *save = &tls_119fc[bank + tls_113f4[reg].index];
    if (!Read_slots(save))
        *save = *code;
    save->next = 0;
    save->offset = 0;
}
