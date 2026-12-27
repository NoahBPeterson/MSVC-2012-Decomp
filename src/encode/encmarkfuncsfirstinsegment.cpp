// Clears the visited mark of the function and its funclets, then flags each one whose symbol is not yet visited as first in its segment.
#include "context.h"
struct tagSYMBOL;
struct tagFUNC;
struct tagEHSTATE {
    int field_0;
    int kind;
    char field_8[0x40];
    tagFUNC *funclet;   // 0x48
};
struct tagEHLIST {
    tagEHSTATE *state;
    tagEHLIST *next;
};
// The next funclet of the function after f, walking the function's list of exception states.
static __forceinline tagFUNC *NextFunclet(tagFUNC *root, tagFUNC *f, tagEHLIST *&list)
{
    for (;;) {
        if (f == root)
            f = 0;
        else
            list = list->next;
        if (tlsContext.managed || !list)
            break;
        int kind = list->state->kind;
        if (kind == 7 || kind == 8 || kind == 6 || kind == 5)
            break;
    }
    return list && !tlsContext.managed ? list->state->funclet : 0;
}
struct FESYMMAP {
    struct MapEntry {
        MapEntry *next;
        tagSYMBOL *sym;
        void *beSym;
        unsigned pasIndex;
        unsigned char flags;
        char field_11[3];
        unsigned isVisited : 1;
    };
    MapEntry *buckets[0x400];
private:
    MapEntry *GetEntry(tagSYMBOL *sym, bool insert, bool expanding);
    friend void EncMarkFuncsFirstInSegment(tagFUNC *);
};
struct tagSYMBOL {
    char field_0[0x28];
    unsigned hash;
};
struct tagFUNCINFO {
    char field_0[0xc];
    tagSYMBOL *sym;
};
struct tagFUNC {
    tagFUNCINFO *info;
    char field_4[0x2c];
    tagEHLIST *states;          // 0x30
    char field_34[0xb4];
    unsigned flags;             // 0xe8
};
static __forceinline unsigned IsVisited(FESYMMAP *map, tagSYMBOL *sym)
{
    FESYMMAP::MapEntry *entry = map->buckets[sym->hash & 0x3ff];
    if (entry) {
        do {
            if (entry->sym == sym)
                break;
            entry = entry->next;
        } while (entry);
    }
    return entry ? entry->isVisited : 0;
}
// @ 0x1005fb00 forced 0,1,2,4,5,6,7,8,9,10,11,12,13,3,14,15,16,17,18,20,21,23,24,25,26,28,29,30,31,32,33,34,35,36,37,27,38,39,40,19,22
void EncMarkFuncsFirstInSegment(tagFUNC *func)
{
    tagFUNC *saved = tlsContext.func;
    tagEHLIST *list = func->states;
    tagFUNC *f = func;
    do {
        tlsContext.func = f;
        (*(FESYMMAP *)tlsContext.symbolMap).GetEntry(f->info->sym, true, false)->isVisited = 0;
        f = NextFunclet(func, f, list);
    } while (f);
    tlsContext.func = saved;
    saved = tlsContext.func;
    list = func->states;
    f = func;
    do {
        tlsContext.func = f;
        tagSYMBOL *sym = f->info->sym;
        if (!IsVisited(&(*(FESYMMAP *)tlsContext.symbolMap), sym)) {
            f->flags |= 0x40000000;
            (*(FESYMMAP *)tlsContext.symbolMap).GetEntry(sym, true, false)->isVisited = 1;
        }
        f = NextFunclet(func, f, list);
    } while (f);
    tlsContext.func = saved;
}
