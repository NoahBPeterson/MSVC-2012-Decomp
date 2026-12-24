// build: ltcg
// Replacing loads from memory that an earlier store in the same block has just written.
#include "peep_types.h"

struct ThreadState {
    char field_70[0xdcf4 - 0x70];
    int field_dcf4;
    char field_dcf8[0x1073c - 0xdcf8];
    int field_1073c;
};
extern __declspec(thread) ThreadState tls_70;

// The original was linked knowing what these three do: which registers the first leaves alone, that the second does not
// keep the address of the list, and that the third leaves edx alone. (The third is matched in misc/subq_10074bf0.cpp.)
__declspec(noinline) unsigned char Tuple::get_kind() { return kind; }

extern void *getmem(unsigned size, int pool);

__declspec(noinline) tagTUPLIST *PpAllocateTuplist(tagTUPLIST **freeList)
{
    tagTUPLIST *entry = *freeList;
    if (entry)
        *freeList = entry->next;
    else
        entry = (tagTUPLIST *)getmem(8, 8);
    return entry;
}

extern const __int64 Opcode_dope[];

__declspec(noinline) int MscCanReplaceMemWithReg(Tuple *t, Tuple *use, tagSYM *reg, int isReg)
{
    if (t->opcode == 0 || t->opcode >= 0x4f5)
        return 1;
    int result = 1;
    switch (t->opcode) {
    case 0x1e: case 0xe7: case 0xe8: case 0xe9: case 0xea: case 0x10d: case 0x10e: case 0x118: case 0x11a:
    case 0x145: case 0x146: case 0x148: case 0x149: case 0x14c: case 0x14d: case 0x14e: case 0x14f: case 0x150:
    case 0x1d7: case 0x1d8: case 0x1d9: case 0x1da: case 0x1db: case 0x1dc: case 0x226: case 0x227: case 0x228:
    case 0x229: case 0x22f: case 0x230: case 0x249: case 0x287: case 0x28e: case 0x2c2: case 0x2c3: case 0x2c5:
    case 0x2c6: case 0x2c7: case 0x2c8: case 0x2c9: case 0x2ca: case 0x2ea: case 0x2eb: case 0x2ec: case 0x317:
    case 0x31a: case 0x31b: case 0x31c: case 0x31d: case 0x32d: case 0x32e: case 0x32f: case 0x330: case 0x332:
    case 0x333: case 0x334: case 0x335: case 0x338: case 0x339: case 0x33a: case 0x33b: case 0x33f: case 0x343:
    case 0x3db: case 0x4c5: case 0x4c6: case 0x4c7: case 0x4c8: case 0x4c9: case 0x4cf: case 0x4d0: case 0x4d1:
    case 0x4d2: case 0x4e8: case 0x4ef:
        return 0;
    case 0x66: case 0x67: case 0x13e: case 0x1b2: case 0x1c8: case 0x247: case 0x250: case 0x251: case 0x252:
    case 0x254: case 0x255: case 0x256: case 0x2ff: case 0x300: case 0x310: case 0x328: case 0x375: case 0x376:
    case 0x377: case 0x379: case 0x381: case 0x382: case 0x383: case 0x384: case 0x415: case 0x416:
        if (isReg) {
            if (!reg || (unsigned)reg->base->field_20 < 1 || (unsigned)reg->base->field_20 > 0x10)
                return 0;
        }
        break;
    case 0x64: case 0x69: case 0x6e: case 0x6f: case 0x2fd: case 0x302: case 0x307: case 0x308:
        if (isReg) {
            if (!reg)
                return 0;
            unsigned number = reg->base->field_20;
            if (!(number >= 0x70 && number <= 0x7f) && !(number >= 0x90 && number <= 0x15f))
                return 0;
        }
        break;
    }
    if (isReg && (Opcode_dope[t->opcode] & 0x40)) {
        unsigned op = t->opcode;
        switch (op) {
        case 0x22: case 0x23: case 0x24: case 0x25: case 0x26: case 0x27: case 0x28: case 0x29: case 0x2a: case 0x2b:
        case 0x2c: case 0x2d: case 0x2e: case 0x2f: case 0x30: case 0x31:
            return use != t->src->next->next;
        case 0x126:
            if (use == t->src || use == t->src->next)
                result = 0;
            return result;
        default:
            // 0x2b2 and 0x2b3 are handled as 0x126; as cases of the switch they become one range test
            if (op <= 0x2b1)
                return use != t->src;
            if (op > 0x2b3)
                return use != t->src;
            if (use == t->src || use == t->src->next)
                result = 0;
            return result;
        }
    }
    return result;
}

// Not in the original: it stands for the callers in globregs that pass a register, without which the linker would
// put this file's two constants into the function above and stop passing them.
int CanReplaceByRegister(Tuple *t, Tuple *mem, tagSYM *reg, int isReg)
{
    return MscCanReplaceMemWithReg(t, mem, reg, isReg) != 0;
}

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

// @ 0x10082390 forced 0,1,2,3,4,5,10,11,12,13,44,45,46,51,52,53,54,47,48,49,6,9,50,24,25,26,27,28,29,30,31,32,33,34,36,37,38,40,41,42,43,14,22,23,15,21,16,17,18,19,20~,35,39,7,8; speed off; reg t463 eax
void PpLocalCSE(tagFUNC *func)
{
    if (!tls_70.field_dcf4 || FWvmSafe || tls_70.field_1073c == 1)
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
                tagTUPLIST *known;
                for (known = stores; known; known = known->next) {
                    Tuple *def = known->tuple;
                    Tuple *mem = def->dst;
                    if (TupleType::EquivType(src->type, mem->type) && !Tuple::CmpLeafs(mem, src)) {
                        if (MscCanReplaceMemWithReg(t, src, 0, 1))
                            Tuple::ReplaceSrcMemOpt(t, src, def->src);
                        break;
                    }
                }
                if (known) {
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
