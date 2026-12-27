// build: ltcg
// The debug checker's temporary expression list, indexed by the source symbol.
#include "tuple.h"

struct SymInfo {
    unsigned char pad[0x20];
    unsigned int field_20;
};
struct tagSYM {
    unsigned char pad_c[0xc];
    SymInfo *field_c;
    unsigned char pad_18[0x18 - 0x10];
    void *field_18;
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
struct DbTmpState {                            // from offset 0x20 on
    unsigned char pad[0xdae0];
    symtable *table;
    unsigned char field_daf4[8];
    symlist *free;
};
extern __declspec(thread) DbTmpState tls_20;

// The pool is the same everywhere, so that the link puts it into the body and the caller leaves the argument alone.
template <class T> T *__fastcall MscListNew(int pool, T **freeList);

// @ 0x101bde10 exact
symlist *__fastcall DbTmpNew()
{
    return MscListNew<symlist>(0x15, &tls_20.free);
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
    unsigned short index = sym->field_c->field_20 & 0x3fc;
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
    SymInfo *info = sym->field_c;
    unsigned index = info->field_20 & 0x3fc;
    symlist *p = table->buckets[index];
    if (p == 0)
        return 0;
    if (p->sym->field_c == info && p->sym->field_18 == sym->field_18) {
        table->buckets[index] = p->next;
        MscListFree(p, &tls_20.free);
        --table->count;
        return 1;
    }
    for (; p->next; p = p->next) {
        if (p->next->sym->field_c == info && p->next->sym->field_18 == sym->field_18) {
            symlist *n = p->next;
            p->next = n->next;
            MscListFree(n, &tls_20.free);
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
    DbTmpState *state = &tls_20;
    for (; first != last->next; first = first->next) {
        if (first->flags & TUPLE_IS_INSTR) {
            for (Tuple *leaf = first->src; leaf; leaf = leaf->next) {
                if (IsSymLeaf(leaf) && leaf->sym->field_18) {
                    if (!removetmp(state->table, leaf->sym))
                        return 0;
                }
            }
            for (Tuple *leaf = first->dst; leaf; leaf = leaf->next) {
                if (((1 << leaf->kind) & 6) && leaf->sym->field_18)
                    addtmp(state->table, leaf->sym);
            }
            if (!((1 << first->kind) & 0xa0000))
                continue;
        }
        if (state->table->count > 0)
            return 0;
    }
    if (state->table->count != 0)
        return 0;
    return 1;
}

// @ 0x101bdd10 forced 0,18,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,19,20,21; prio _ok$1 first; reg _ok$1 esi; reg s16 ebx
int __fastcall DbCheckSdsuRange(Tuple *first, Tuple *last)
{
    int ok = 0;
    DbTmpState *state = &tls_20;
    state->table = (symtable *)getmem(POOL_DBCHECK, sizeof(symtable));
    state->free = 0;
    if (CheckRange(first, last))
        ok = 1;
    freemem(POOL_DBCHECK);
    return ok;
}
