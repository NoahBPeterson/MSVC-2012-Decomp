// The use lists of the definitions: adding and removing the operand slots of an instruction.
#include "accessors.h"

struct tagSYM {
    char field_0[8];                                    // 0x00
    unsigned char kind;                                 // 0x08, 1: a register
    char field_9[0x17];                                 // 0x09
    unsigned number;                                    // 0x20
};

class Tuple {
public:
    void *vtable;                                       // 0x00
    Tuple *next;                                        // 0x04
    unsigned opcode;                                    // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char flags;                                // 0x0d
    unsigned char field_e[6];                           // 0x0e
    unsigned ssaState : 2;                              // 0x14
    unsigned defNo : 30;                                // 0x14, the number of the definition, 0: none
    Tuple *ud_link;                                     // 0x18
    int field_1c[3];                                    // 0x1c
    tagSYM *reg;                                        // 0x28
    int field_2c;                                       // 0x2c
    Tuple *src;                                         // 0x30
};

struct SsaUse {
    Tuple **slot;                                       // 0x0, the link that points at the operand
    Tuple *instr;                                       // 0x4
};

struct SsaDefUses {
    unsigned count;                                     // 0x0
    unsigned capacity;                                  // 0x4
    SsaUse *list;                                       // 0x8
};

extern __declspec(thread) SsaDefUses *tls_114cc;        // by definition number
extern const unsigned long RegAttrib[];

char *getmem(unsigned pool, unsigned size);
extern "C" void *__cdecl memcpy(void *dst, const void *src, unsigned n);
extern "C" __declspec(dllimport) void *__cdecl memmove(void *dst, const void *src, unsigned n);

CHECKED_READ(ud_link)
CHECKED_READ(defNo)

// The mask is kept in a local for the original's `and`.
static __forceinline int IsKind(Tuple *t, int kinds)
{
    int mask = (1 << t->kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

// Whether the operand takes part in SSA form: a register or memory operand, but not one of the reserved registers.
static __forceinline bool HasUseList(Tuple *t)
{
    if (!IsKind(t, 6) && !IsKind(t, 0x60))
        return false;
    if (t->kind == 1 && t->reg && t->reg->kind == 1 && (RegAttrib[t->reg->number] & 4))
        return false;
    return true;
}

static __forceinline void AddUse(unsigned defNo, Tuple **slot, Tuple *instr)
{
    SsaDefUses *uses = &tls_114cc[defNo];
    unsigned count = uses->count;
    if (count == uses->capacity) {
        unsigned capacity = count ? count * 2 : 1;
        SsaUse *list = (SsaUse *)getmem(0x1a, capacity * sizeof(SsaUse));
        memcpy(list, uses->list, count * sizeof(SsaUse));
        uses->list = list;
        uses->capacity = capacity;
    }
    uses->count = count + 1;
    SsaUse *list = uses->list;
    list[count].slot = slot;
    list[count].instr = instr;
}

// @ 0x1019b490 forced 0,5,1,2,4,3
void SsaAddUse(unsigned defNo, Tuple **slot, Tuple *instr)
{
    AddUse(defNo, slot, instr);
}

// @ 0x1007b6e0 forced 0,1,2,4,5,6,7,8,9,10,12,11,13,14,15,16,3; cse L4#4 off; cse L4#5 off; cse L4#18 off; cse L6#2 off; reg s25 edx
void SsaRemoveAllUses(Tuple *t)
{
    for (Tuple **slot = &t->src; *slot; slot = &(*slot)->next) {
        Tuple *leaf = *slot;
        if (!HasUseList(leaf) || !Read_ud_link(leaf) || !Read_defNo(Read_ud_link(leaf)))
            continue;
        SsaDefUses *uses = &tls_114cc[Read_defNo(Read_ud_link(leaf))];
        unsigned count = uses->count;
        unsigned i = 0;
        SsaUse *use = uses->list;
        while (use->slot != slot) {
            ++i;
            ++use;
        }
        memmove(use, use + 1, (count - i - 1) * sizeof(SsaUse));
        uses->count = count - 1;
    }
}

// @ 0x100797e0 forced 0,15,1,3,4,5,6,7,8,13,14,16,2,9,10,12,11; frame align pad; cse L4#4 off; cse L4#5 off; reg _uses$1 ebx; cse L6#2 off; swap 51
void SsaAddAllUses(Tuple *t)
{
    for (Tuple **slot = &t->src; *slot; slot = &(*slot)->next) {
        Tuple *leaf = *slot;
        if (!HasUseList(leaf) || !Read_ud_link(leaf))
            continue;
        AddUse(Read_defNo(Read_ud_link(leaf)), slot, t);
    }
}
