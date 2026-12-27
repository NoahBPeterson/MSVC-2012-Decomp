// Whether a call names its target directly.
#include "accessors.h"
#include "context.h"
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    int line;
    union { tagSYM *sym; tagSYMBOL *symbol; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
};
struct tagSYMLINK {
    int field_0;
    tagSYMBOL *symbol;
    int field_8;
    void *field_c;
    int field_10;
};
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    union { tagSYMLINK *owner; tagSYM *first; };
    tagSYM *next;
    int field_14;
    Tuple *def;
    int field_1c;
    int number;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    int field_38;
    Tuple *last;
};
struct tagMOD;
struct initil;
#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *link;                // 0x00
    int field_4;
    tagMOD *mod;                    // 0x08
    tagSYMBOL *segment;             // 0x0c
    int field_10;
    int field_14;
    int offset;                     // 0x18
    int size;                       // 0x1c
    unsigned flags;                 // 0x20
    int field_24[4];
    unsigned char storage;          // 0x34
    unsigned char field_35;
    unsigned char field_36;
    initil *init;                   // 0x37
    unsigned bits;                  // 0x3b
    unsigned char field_3f;
    unsigned char field_40;
    unsigned char field_41;
    unsigned char field_42;
    int alignment;                  // 0x43
    char field_47[13];
    tagSYMBOL **field_54;           // 0x54
    struct tagFUNCINFO *info;       // 0x58
    unsigned field_5c;
};
#pragma pack(pop)
// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
CHECKED_READ(managed)
void WarnForFailedInline(tagSYMBOL *, Tuple *);
static __forceinline bool IsIntrinsic(tagSYM *sym)
{
    Tuple *volatile &def = sym->def;
    if (!def)
        return false;
    Tuple *made = def;
    return made->kind == 0x12 && made->intrinNum == 0xbb5;
}
// Whether the call goes through a value that intrinsic 0xbb5 made.
static __forceinline bool IsThroughIntrinsic(Tuple *leaf)
{
    if (!leaf)
        return false;
    Tuple *last;
    do {
        last = leaf;
        leaf = leaf->next;
    } while (leaf);
    return In(last->kind, 6) && IsIntrinsic(last->sym);
}
// @ 0x100bc2a0 forced 0,7,8,9,10,23,11,16,22,12,13,14,15,1/2,3,4,5,6,17,18,19,20,21; frame align pad; reg _t$1 ebx; reg _made$1 ecx
int InlIsNormalCall(Tuple *t)
{
    Tuple *target = t->src;
    if (tlsContext.managed && IsThroughIntrinsic(target))
        return 0;
    if (target->kind == 4 && target->symbol->storage == 4 && target->symbol->bits & 0x8000)
        return 1;
    if (target->kind == 2) {
        tagSYMBOL *symbol = target->sym->owner->symbol;
        if (symbol && symbol->storage == 4 && symbol->bits & 0x8000 && symbol->bits & 0x400)
            return 1;
    }
    if (Read_managed(&tlsContext) && target->kind == 4) {
        tagSYMBOL *symbol = target->symbol;
        if (symbol->storage == 4 && !(symbol->bits & 0x8000) && symbol->bits & 0x80000)
            WarnForFailedInline(symbol, t);
    }
    return 0;
}
