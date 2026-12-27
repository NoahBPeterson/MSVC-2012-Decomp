#include "tuple.h"
#include "context.h"

struct _eh_try_info;
struct _eh_info {
    _eh_info *hashNext, *next, *stackNext;
    int field_c;
    unsigned kind : 8;
    unsigned hasFlag : 1;
    unsigned field_11 : 1;
    int state, previousState;
    _eh_try_info *owner;
    int field_20;
    unsigned long flag;
    tagSYM *flagSymbol;
    char field_2c[0x18];
};
struct _eh_try_info {
    char field_0[8];
    _eh_info *info;
    char field_c[0x18];
    int popped;
};
struct ExceptData {
    int count;
    _eh_info *info;
    char field_8[8];
    _eh_try_info *tryInfo;
};
static __forceinline ExceptData *exceptData(Tuple *t)
{
    return (ExceptData *)t->field_3c;
}
char *getmem(unsigned, unsigned);
void allocate_ehflag(unsigned long *, tagSYM **);
void ehstate_push(_eh_info *);
_eh_info *ehstate_pop();

// @ 0x10193130 forced 0,2,1; frame align pad
_eh_info *new_ehinfo(unsigned kind, unsigned hasFlag, unsigned flag2)
{
    _eh_info *info = (_eh_info *)getmem(0, sizeof(_eh_info));
    info->next = tlsContext.tls_db3c;
    tlsContext.tls_db3c = info;
    info->kind = kind;
    info->hasFlag = hasFlag;
    if (hasFlag)
        allocate_ehflag(&info->flag, &info->flagSymbol);
    info->field_11 = flag2;
    return info;
}

// @ 0x101930d0 forced 0,1,5,6,2,3,8,7,4; frame align pad
void canon_OPEHTRYCATCH(Tuple *t)
{
    _eh_try_info *owner = exceptData(t)->tryInfo;
    switch (t->opcode) {
    case 0x57d: {
        _eh_info *info = new_ehinfo(6, 0, 0);
        ehstate_push(info);
        info->owner = owner;
        owner->popped = 0;
        owner->info = info;
        break;
    }
    case 0x57e:
        if (!owner->popped) {
            ehstate_pop();
            owner->popped = -1;
        }
        break;
    case 0x586:
    case 0x58b:
        ehstate_pop();
        break;
    }
}

struct StateEntry {
    Tuple *tuple;
    int state;
    StateEntry *next;
};
struct tagREGION {
    char field_0[8];
    Tuple *start;
};
enum REGIONKIND { TryRegion = 8 };
tagREGION *RgnFindContainingKind(tagREGION *, REGIONKIND);

// @ 0x10085280 forced 0,2,4,5,6,7,3,1
void EhPushState(Tuple *t, tagBLOCK *)
{
    int state;
    if (t->opcode == 0x548) {
        tagREGION *region = RgnFindContainingKind(Tuple::GetRegion(t), TryRegion);
        state = exceptData(region->start)->info->previousState;
    } else if (t->opcode == 0x57e) {
        state = exceptData(t)->info->state;
    } else {
        state = t->src->field_28;
    }
    StateEntry *entry = (StateEntry *)getmem(0x1a, sizeof(StateEntry));
    entry->tuple = t;
    entry->state = state;
    entry->next = 0;
    if (tlsContext.tls_dbfc)
        entry->next = tlsContext.tls_dbfc;
    tlsContext.tls_dbfc = entry;
    // Keep the current-state write after the new stack head is installed.
    (volatile int &)tlsContext.tls_dbf8 = state;
}

int RdrProcessPushState(Tuple *, int *, tagFUNC *);

// @ 0x101a2bc0 forced 0,1,2,3,7,8,10,4,5,6,9; speed off; counts entry=1000 bi@5.0=0:0:0 fill
Tuple *fix_function_popstate_early_ivmbarg(Tuple *pop, Tuple *arg, int, int count, tagFUNC *func)
{
    int remaining = exceptData(pop)->count - count;
    while (arg->prev) {
        if (RdrProcessPushState(arg, &count, func) && count)
            --remaining;
        arg = arg->prev;
    }
    if (remaining) {
        exceptData(pop)->count = remaining;
        return pop;
    }
    Tuple::Free(pop);
    return 0;
}
