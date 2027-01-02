// build: ltcg
// Turn an immediate operand into a reference to a global register (globregs.obj).
#include "tuple.h"
#include "symbol.h"
#include "accessors.h"
#include "context.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

CHECKED_READ(kind)
CHECKED_READ(immediate)

// The same helper as CHECKED_READ(value) would write, for the member at 0x2c of tagSYM.
template<class T> static __forceinline auto Read_value(T *p) -> decltype(p->value_2c)
{
    __assume(p != 0);
    return p->value_2c;
}

enum tagMEMPOOL { DEFAULT_POOL = 0 };


// The Copy call takes a tagMEMPOOL. The generic tuple header declares an int.

// The out-of-line accessor in tupleGetSet/operands.cpp allows LTCG to
// keep a lookup pointer live across the call.
__declspec(noinline) unsigned char Tuple::get_kind() { return kind; }

struct ImmedInfo {
    unsigned long index;
    char pad_4[8];
    tagSYM *globreg;
    char pad_10[8];
};

struct tagIMMEDHASH {
    tagIMMEDHASH *next;
    tagSYM *sym;
    char pad_8[0x20];
};

// Stands in for the real one (grgimmedtuplehash.cpp): the link sees that its second argument is unused.
__declspec(noinline) unsigned GrgImmedTupleHash(Tuple *t, tagSYM *)
{
    unsigned v = 0;
    if (t) {
        if (t->get_kind() == 1 && t->sym->value_2c)
            t = t->sym->value_2c;
        if (t->get_kind() == 7) v = (unsigned)t->immediate;
        else v = t->sym->alignment;
    }
    return v & 0x3f;
}
tagIMMEDHASH *GrgAddToImmedHashTable(tagSYM *, unsigned);
tagSYM *GrgNewGlobreg(tagSYM *);
unsigned char MscRestrictAlign(TupleType, unsigned char);
char *getmem(unsigned pool, unsigned size);

static __forceinline unsigned char EncodeAlignment(unsigned bytes)
{
    unsigned log = 0;
    while (bytes >>= 1)
        ++log;
    return (unsigned char)log + 1;
}

// The original writes an integer's payload back to where it was read from. The barrier keeps that store.
static __forceinline void RefreshImmediate(Tuple *t)
{
    if (Read_kind(t) == 7) {
        __int64 v = Read_immediate(t);
        _ReadWriteBarrier();
        t->immediate = v;
    }
}

// @ 0x10188c00 forced 0,1,2,3,4,5,7,10,11,23,15,16,17,18,19,22,8,9,6,12,13,14,20/21; reg _info$1 edx; reg t486 ecx; reg t485 eax; order 5 5 < 2 < 3 < 6 < 4
Tuple *GrgRewriteImmedAsReg(Tuple *instr, Tuple *src, unsigned long *count)
{
    unsigned hash = GrgImmedTupleHash(src, 0);
    tagIMMEDHASH *entry;
    tagSYM *sym;
    Tuple *value;
    entry = tlsContext.immediates[hash];
    for (; entry; entry = entry->next) {
        unsigned char kind = Read_kind(src);
        sym = entry->sym;
        value = sym->value_2c;
        if (Read_kind(value) != kind)
            continue;
        unsigned char srcKind = src->get_kind();
        if (srcKind == 7) {
            if (Read_immediate(value) == Read_immediate(src))
                break;
        } else if (srcKind == 3) {
            if (value->sym == src->sym)
                break;
        } else if (value->address == src->address)
            break;
    }

    if (entry) {
        sym->flags |= 0x10;
        if (sym->type.size() < src->type.size()) {
            // A matching integer already has the same 64-bit payload.
            Tuple *t = Read_value(sym);
            RefreshImmediate(t);
            sym->type = src->type;
        }
    } else {
        sym = (tagSYM *)getmem(DEFAULT_POOL, sizeof(tagSYM));
        sym->kind = 13;
        sym->type = src->type;
        sym->value_2c = Tuple::Copy(src, DEFAULT_POOL);
        sym->base = sym;
        sym->size = 8;
        ImmedInfo *info = (ImmedInfo *)getmem(15, sizeof(ImmedInfo));
        unsigned long index = *count;
        sym->info = info;
        ((ImmedInfo *)sym->info)->index = index++;
        *count = index;
        GrgAddToImmedHashTable(sym, hash);
        ((ImmedInfo *)sym->info)->globreg = GrgNewGlobreg(sym);
        // Reading the size in the condition preserves the separate mask test.
        unsigned char align = sym->type.size() ? EncodeAlignment(sym->type.size() * 2 - 1) : EncodeAlignment(8);
        sym->alignment = MscRestrictAlign(sym->type, align);
    }

    Tuple *reg = Tuple::MakeReg(0x4fb, src->type, sym, &(*(tagSYM *)tlsContext.noreg));
    Tuple *replacement = Tuple::ReplaceAndUnlinkSrc(instr, src, reg);
    Tuple::Free(src);
    return replacement;
}
