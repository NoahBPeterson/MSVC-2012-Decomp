// build: ltcg
// The debug checker's temporary expression list, indexed by the source symbol.
#include "tuple.h"
#include "symbol.h"
#include "context.h"

struct SymInfo {
    unsigned char pad[0x20];
    unsigned int field_20;
};
struct symlist {
    symlist *next;
    tagSYM *sym;
};
struct symtable {
    unsigned count;
    symlist *buckets[1021];     // the index keeps its low two bits clear
};

// The thread's free list of temporaries lives at offset 0xdb0c in its block.

// The pool is the same everywhere, so that the link puts it into the body and the caller leaves the argument alone.
template <class T> T *__fastcall MscListNew(int pool, T **freeList);

// @ 0x101bde10 exact
symlist *__fastcall DbTmpNew()
{
    return MscListNew<symlist>(0x15, &tlsContext.freeTemporaries);
}

char *__fastcall getmem(unsigned pool, unsigned size);

// @ 0x101bdce0 exact
template <class T> __declspec(noinline) T *__fastcall MscListNew(int pool, T **freeList)
{
    T *result;
    if (freeList && *freeList) {
        result = *freeList;
        *freeList = result->next;
        result->next = 0;
        result->sym = 0;
    } else {
        result = (T *)getmem(pool, sizeof(T));
    }
    return result;
}

// @ 0x101bde30 exact
int __fastcall addtmp(symtable *table, tagSYM *sym)
{
    unsigned short index = ((SymInfo *)sym->info_c_p)->field_20 & 0x3fc;
    symlist *tmp = DbTmpNew();
    tmp->sym = sym;
    tmp->next = table->buckets[index];
    table->buckets[index] = tmp;
    ++table->count;
    return 1;
}

// Puts a node back on a thread's free list.
template <class T> __forceinline void MscListFree(T *node, T **freeList)
{
    node->next = *freeList;
    *freeList = node;
}

// @ 0x101bde70 exact
int __fastcall removetmp(symtable *table, tagSYM *sym)
{
    if (table->count == 0)
        return 0;
    SymInfo *info = (SymInfo *)sym->info_c_p;
    unsigned index = info->field_20 & 0x3fc;
    symlist *p = table->buckets[index];
    if (p == 0)
        return 0;
    if (p->sym->info_c_p == info && p->sym->field_18_p == sym->field_18_p) {
        table->buckets[index] = p->next;
        MscListFree(p, &tlsContext.freeTemporaries);
        --table->count;
        return 1;
    }
    for (; p->next; p = p->next) {
        if (p->next->sym->info_c_p == info && p->next->sym->field_18_p == sym->field_18_p) {
            symlist *n = p->next;
            p->next = n->next;
            MscListFree(n, &tlsContext.freeTemporaries);
            --table->count;
            return 1;
        }
    }
    return 0;
}

enum tagMEMPOOL { POOL_DBCHECK = 0x15 };
void __fastcall freemem(tagMEMPOOL pool);

// Nonzero when the leaf is a register or temporary with a symbol to follow.
static __forceinline int IsSymLeaf(Tuple *leaf)
{
    int mask = (1 << leaf->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int CheckRange(Tuple *first, Tuple *last)
{
    CContext *state = &tlsContext;
    for (; first != last->next; first = first->next) {
        if (first->flags & TUPLE_IS_INSTR) {
            for (Tuple *leaf = first->src; leaf; leaf = leaf->next) {
                if (IsSymLeaf(leaf) && leaf->sym->field_18_p) {
                    if (!removetmp(state->temporaries, leaf->sym))
                        return 0;
                }
            }
            for (Tuple *leaf = first->dst; leaf; leaf = leaf->next) {
                if (((1 << leaf->kind) & 6) && leaf->sym->field_18_p)
                    addtmp(state->temporaries, leaf->sym);
            }
            if (!((1 << first->kind) & 0xa0000))
                continue;
        }
        if (state->temporaries->count > 0)
            return 0;
    }
    if (state->temporaries->count != 0)
        return 0;
    return 1;
}

// @ 0x101bdd10 forced 0,18,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,19,20,21; prio _ok$1 first; reg _ok$1 esi; reg s16 ebx
int __fastcall DbCheckSdsuRange(Tuple *first, Tuple *last)
{
    int ok = 0;
    CContext *state = &tlsContext;
    state->temporaries = (symtable *)getmem(POOL_DBCHECK, sizeof(symtable));
    state->freeTemporaries = 0;
    if (CheckRange(first, last))
        ok = 1;
    freemem(POOL_DBCHECK);
    return ok;
}
