// build: ltcg
// Marking the data symbols that a live symbol's initializer refers to.
#include "fesymbol.h"
extern "C" unsigned char _interlockedbittestandset(long volatile *, long);
#pragma intrinsic(_interlockedbittestandset)

struct tagMOD;

// One item of a data symbol's initializer.
struct initil {
    int kind;                       // +0; 2: the address of another symbol
    initil *next;                 // +4
    unsigned long key;              // +8
};

#pragma pack(push, 1)
#pragma pack(pop)

tagSYMBOL *symlook(unsigned long key, tagMOD *module);

// In this file so that the link knows it leaves ecx alone (src/p2symtab-accessors/symtab.cpp).
__declspec(noinline) bool SSMarkIsPogoLive(tagSYMBOL *sym)
{
    return !_interlockedbittestandset((long *)&sym->pogoLive, 0);
}

// @ 0x10213110 forced frame align on
void LayoutSetLiveInitData(tagSYMBOL *sym)
{
    for (initil *item = sym->initializer; item; item = item->next) {
        if (item->kind == 2) {
            tagSYMBOL *target = symlook(item->key, sym->module);
            if (target && target->storage == 1 && SSMarkIsPogoLive(target) && target->initializer)
                LayoutSetLiveInitData(target);
        }
    }
}
