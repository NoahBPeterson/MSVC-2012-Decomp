// build: /Ob1
#include "rwlock.h"
#include "mod.h"

extern rwlock *SsrMapLock;

// Once resolved, the entry holds a symbol instead of its L2 key.
struct tagSSRMAP {
    tagSSRMAP *next;
    unsigned long l1Key : 31;
    unsigned long resolved : 1;
    union { unsigned long l2Key; tagSYMBOL *symbol; };
    unsigned long GetL2Key() const;
    tagSYMBOL *GetL2Ssr(bool);
};

// @ 0x1011a700 forced 0,2,3,1
unsigned long tagSSRMAP::GetL2Key() const
{
    rwlock *lock = SsrMapLock;
    lock->AcquireShared();
    unsigned long key = resolved ? symbol->key : l2Key;
    lock->Release();
    return key;
}

// @ 0x1011db80 forced 0,2,5,3,4,6,7,1
tagSSRMAP *ModGetSsrMapFromL1Key(unsigned long key, tagMOD *module)
{
    if (!module)
        return 0;
    tagSSRMAP *entry = module->ssrMap[key & 0x3ff];
    while (entry && entry->l1Key != key)
        entry = entry->next;
    return entry;
}

// @ 0x100f4ea0 forced frame align pad
unsigned long ModGetL2KeyFromL1Key(unsigned long key, tagMOD *module)
{
    tagSSRMAP *entry = ModGetSsrMapFromL1Key(key, module);
    return entry ? entry->GetL2Key() : 0;
}

// @ 0x1018e790 forced frame align pad; conv ?GetL2Ssr@tagSSRMAP@@QAEPAUtagSYMBOL@@_N@Z dead=1
tagSYMBOL *ModSymLook(unsigned long key, tagMOD *module)
{
    tagSSRMAP *entry = ModGetSsrMapFromL1Key(key, module);
    return entry ? entry->GetL2Ssr(true) : 0;
}
