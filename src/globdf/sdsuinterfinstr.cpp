// Whether the instruction that uses a value defined once and used once interferes with moving the definition there
// (globdf.obj).

#include "accessors.h"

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

static __forceinline Tuple *FindSrcSym(Tuple *t, tagSYM *sym)
{
    Tuple *leaf;
    for (leaf = t->src; leaf; leaf = leaf->next)
        if (IsSymOrReg(leaf) && IsSameStorage(leaf, sym))
            break;
    return leaf;
}

static __forceinline int IsStructType(Tuple *t)
{
    unsigned kind = (t->type >> 12) & 0x1f;
    return kind == 6 || kind == 7;
}

// @ 0x1016c230 open 94% layout: with `reg:found=eax` and `layout:0,22,1,2,10,3,4,12,24,27,28,29,32,39,42,38,44,5,9,11,13,21,33,34,35,36,37,43,30,31,40,41,6,7,8,23,26/14,15,16,17,18,19,20,25` three spots differ: the original has a second leaf test at the end of the inner loop (a profile duplicates it), tests kind > 0xd before kind == 0xd, and keeps the intrinsic in ecx with 0xba5 in esi
int GdfSDSUInterfInstr(Tuple *t)
{
    Tuple *found = 0;
    tagSYM *sym = t->dst->sym;
    Tuple *use;
    for (use = t->next; use; use = use->next) {
        if (use->flags & 1) {
            Tuple *leaf = FindSrcSym(use, sym);
            if (leaf) {
                found = leaf;
                break;
            }
        } else if (IsLeaf(use) && IsSymOrReg(use) && IsSameStorage(use, sym)) {
            found = use;
            use = 0;
            break;
        }
    }
    if (!(found->leafFlags & 0x80)) {
        switch (use->kind) {
        case 0xd:
            return 0;
        case 0xe:
        case 0xf:
        case 0x11:
        case 0x12:
        case 0x13:
        case 0x14:
            return 0;
        }
        if (use->opcode == 0x510 && IsStructType(use))
            return 0;
        if (use->opcode == 0x510 && IsStructType(use))
            return 0;
    }
    if (t->kind == 0x12 && (t->intrinsic == 0xba5 || t->intrinsic == 0xba6))
        return 0;
    if (t->next == use)
        return 0;
    return GdfSDSUInterfHelper(t, t, use);
}
