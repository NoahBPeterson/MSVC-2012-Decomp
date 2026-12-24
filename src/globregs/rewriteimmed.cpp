// build: ltcg
// Turn an immediate operand into a reference to a global register (globregs.obj).
#include "accessors.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

CHECKED_READ(kind)
CHECKED_READ(immediate)
CHECKED_READ(value)

struct tagSYM;
enum tagMEMPOOL { DEFAULT_POOL = 0 };

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short size() const { return bits & 0xfff; }
};

// The Copy call takes a tagMEMPOOL. The generic tuple header declares an int.
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    char pad_d[3];
    TupleType type;
    char pad_14[0x10];
    union { tagSYM *sym; unsigned field_24; };   // 0x24
    __int64 immediate;                       // 0x28

    unsigned char get_kind();
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *MakeReg(unsigned long, TupleType, tagSYM *, tagSYM *);
    static Tuple *ReplaceAndUnlinkSrc(Tuple *, Tuple *, Tuple *);
    static void Free(Tuple *);
};

// The out-of-line accessor in tupleGetSet/operands.cpp allows LTCG to
// keep a lookup pointer live across the call.
__declspec(noinline) unsigned char Tuple::get_kind() { return kind; }

struct ImmedInfo {
    unsigned long index;
    char pad_4[8];
    tagSYM *globreg;
    char pad_10[8];
};

struct tagSYM {
    TupleType type;
    char pad_4[4];
    unsigned char kind;
    unsigned char flags;
    char pad_a[2];
    tagSYM *base;
    char pad_10[0x14];
    int size;                                // 0x24
    char pad_28[4];
    Tuple *value;                            // 0x2c
    unsigned char alignment;
    char pad_31[7];
    ImmedInfo *info;                         // 0x38
    char pad_3c[0x28];
};

struct tagIMMEDHASH {
    tagIMMEDHASH *next;
    tagSYM *sym;
    char pad_8[0x20];
};

struct ThreadState {
    char field_80[0xdf34 - 0x80];
    tagSYM dummyReg;                         // 0xdf34
    char field_df98[8];
    tagIMMEDHASH *immedHash[64];             // 0xdfa0
};
extern __declspec(thread) ThreadState tls_80;

// Stands in for the real one (grgimmedtuplehash.cpp): the link sees that its second argument is unused.
__declspec(noinline) unsigned GrgImmedTupleHash(Tuple *t, tagSYM *)
{
    unsigned v = 0;
    if (t) {
        if (t->get_kind() == 1 && t->sym->value)
            t = t->sym->value;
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
    entry = tls_80.immedHash[hash];
    for (; entry; entry = entry->next) {
        unsigned char kind = Read_kind(src);
        sym = entry->sym;
        value = sym->value;
        if (Read_kind(value) != kind)
            continue;
        unsigned char srcKind = src->get_kind();
        if (srcKind == 7) {
            if (Read_immediate(value) == Read_immediate(src))
                break;
        } else if (srcKind == 3) {
            if (value->sym == src->sym)
                break;
        } else if (value->field_24 == src->field_24)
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
        sym->value = Tuple::Copy(src, DEFAULT_POOL);
        sym->base = sym;
        sym->size = 8;
        ImmedInfo *info = (ImmedInfo *)getmem(15, sizeof(ImmedInfo));
        unsigned long index = *count;
        sym->info = info;
        sym->info->index = index++;
        *count = index;
        GrgAddToImmedHashTable(sym, hash);
        sym->info->globreg = GrgNewGlobreg(sym);
        // Reading the size in the condition preserves the separate mask test.
        unsigned char align = sym->type.size() ? EncodeAlignment(sym->type.size() * 2 - 1) : EncodeAlignment(8);
        sym->alignment = MscRestrictAlign(sym->type, align);
    }

    Tuple *reg = Tuple::MakeReg(0x4fb, src->type, sym, &tls_80.dummyReg);
    Tuple *replacement = Tuple::ReplaceAndUnlinkSrc(instr, src, reg);
    Tuple::Free(src);
    return replacement;
}
