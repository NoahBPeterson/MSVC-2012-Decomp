// Whether the instruction that uses a value defined once and used once interferes with moving the definition there
// (globdf.obj).

#include "accessors.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct tagSYM {
    unsigned char field_0[0xc];
    void *base;                     // 0x0c: the variable the symbol is a part of
    unsigned char field_10[0x24 - 0x10];
    int size;                       // 0x24
    int offset;                     // 0x28
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d: 1 an instruction
    unsigned char field_e[2];
    unsigned type;                  // 0x10: bits 12 to 16 are the kind of type
    unsigned char field_14[0x1c - 0x14];
    unsigned char leafFlags;        // 0x1c
    unsigned char field_1d[7];
    tagSYM *sym;                    // 0x24
    unsigned char field_28[8];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    unsigned char field_38[0x48 - 0x38];
    unsigned short intrinsic;       // 0x48
};

int GdfSDSUInterfHelper(Tuple *def, Tuple *t, Tuple *use);

CHECKED_READ(sym)
CHECKED_READ(kind)
CHECKED_READ(intrinsic)

// The masks in locals keep the original's `and` where a test of the expression would be a `test`.
static __forceinline int IsLeaf(Tuple *t)
{
    int mask = (1 << Read_kind(t)) & 0xffe;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int IsSymOrReg(Tuple *t)
{
    int mask = (1 << Read_kind(t)) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int Overlap(tagSYM *a, tagSYM *b)
{
    return a == b || (a->offset < b->size + b->offset && b->offset < a->size + a->offset);
}

static __forceinline int IsSameStorage(Tuple *t, tagSYM *sym)
{
    return Read_sym(t) == sym || (Read_sym(t)->base == sym->base && Overlap(Read_sym(t), sym));
}

static __forceinline int IsStructType(Tuple *t)
{
    unsigned kind = (t->type >> 12) & 0x1f;
    return kind == 6 || kind == 7;
}

// @ 0x1016c230 forced 0,20,21,1,2,3,4,10,11,22,26,27,28,32,38,41,29,43,5,9,19,33,34,35,36,37~,42,30,31,39,40~,6,7,8,24/12,13,14,15,16,17,18,23,25
int GdfSDSUInterfInstr(Tuple *t)
{
    Tuple *found = 0;
    tagSYM *sym = t->dst->sym;
    Tuple *use;
    for (use = t->next;; use = use->next) {
        if (!use) {
            use = 0;            // the original clears it again here
            break;
        }
        if (use->flags & 1) {
            Tuple *leaf = use->src;
            if (leaf) {
                do {
                    if (IsSymOrReg(leaf) && IsSameStorage(leaf, sym))
                        break;
                    leaf = leaf->next;
                } while (leaf);
                _ReadWriteBarrier();    // keeps the test below, which the end of the loop above already decides
                if (leaf) {
                    found = leaf;
                    break;
                }
            }
        } else if (IsLeaf(use) && IsSymOrReg(use) && IsSameStorage(use, sym)) {
            found = use;
            use = 0;
            break;
        }
    }
    if (!(found->leafFlags & 0x80)) {
        unsigned char kind = use->kind;
        if (kind <= 0xd) {
            if (kind == 0xd)
                return 0;
        } else if (kind <= 0xf || (unsigned char)(kind - 0x11) <= 3)
            return 0;
        if (use->opcode == 0x510 && IsStructType(use))
            return 0;
        if (use->opcode == 0x510 && IsStructType(use))
            return 0;
    }
    if (t->kind == 0x12 && (Read_intrinsic(t) == 0xba5 || Read_intrinsic(t) == 0xba6))
        return 0;
    if (t->next == use)
        return 0;
    return GdfSDSUInterfHelper(t, t, use);
}
