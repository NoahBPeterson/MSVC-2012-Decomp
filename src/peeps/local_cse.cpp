// Replacing loads from memory that an earlier store in the same block has just written.
#include "peep_types.h"

extern __declspec(thread) int tls_dcf4;
extern __declspec(thread) int tls_1073c;

// Whether a store changes what an earlier one left in memory, or a register that is needed to use it.
static __forceinline int IsKilledBy(tagTUPLIST *store, Tuple *dst)
{
    Tuple *mem = store->tuple->dst;
    if (dst->get_kind() == KIND_REG) {
        Tuple *base = mem->src;
        Tuple *index = mem->dst;
        if (base && ItfPartialInterf(base, dst))
            return 1;
        if (index && ItfPartialInterf(index, dst))
            return 1;
    }
    if (ItfPartialInterf(store->tuple->dst, dst))
        return 1;
    if (ItfPartialInterf(store->tuple->src, dst))
        return 1;
    return 0;
}

// @ 0x10082390 open 91% other: rewritten from the listing, being refined
void PpLocalCSE(tagFUNC *func)
{
    if (!tls_dcf4 || FWvmSafe || tls_1073c == 1)
        return;

    tagTUPLIST *stores = 0;
    tagTUPLIST *freeList = 0;
    for (Tuple *t = func->blocks->first->first; t; t = t->next) {
        if (t->kind == KIND_LABEL) {
            while (stores) {
                tagTUPLIST *next = stores->next;
                stores->next = freeList;
                freeList = stores;
                stores = next;
            }
            stores = 0;
            continue;
        }
        if (!(t->flags & 1))
            continue;

        if (t->opcode < 0x4f5 && t->opcode > 0 && stores) {
            for (Tuple *src = t->src; src; src = src->next) {
                if (src->kind != KIND_INDIR || (src->operandFlags & 0x100))
                    continue;
                tagTUPLIST *store;
                for (store = stores; store; store = store->next) {
                    Tuple *mem = store->tuple->dst;
                    if (TupleType::EquivType(src->type, mem->type) && !Tuple::CmpLeafs(mem, src))
                        break;
                }
                if (store) {
                    if (MscCanReplaceMemWithReg(t, src, 0, 1))
                        Tuple::ReplaceSrcMemOpt(t, src, store->tuple->src);
                    break;
                }
            }
        }

        if (stores) {
            for (Tuple *dst = t->dst; dst; dst = dst->next) {
                tagTUPLIST **link = &stores;
                tagTUPLIST *next;
                for (tagTUPLIST *store = stores; store; store = next) {
                    next = store->next;
                    if (IsKilledBy(store, dst)) {
                        *link = next;
                        store->next = freeList;
                        freeList = store;
                    } else {
                        link = &store->next;
                    }
                }
            }
        }

        switch (t->opcode) {
        case 0x13b:
        case 0x154:
        case 0x159: {
            unsigned char kind = t->dst->kind;
            __assume(kind <= 0x1f);
            if (kind == KIND_INDIR && t->src->kind == KIND_REG) {
                tagTUPLIST *store = PpAllocateTuplist(&freeList);
                store->next = stores;
                store->tuple = t;
                stores = store;
            }
            break;
        }
        }
    }
}
