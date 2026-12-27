// Uses the safe copies of a function's parameters in an instruction in place of the parameters.
#include "accessors.h"
#include "context.h"
CHECKED_READ(src)
struct tagMOD;
struct tagSYMBOL;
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
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short Size() const { return bits & 0xfff; }
    int IsCompatibleWith(TupleType other) const;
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
    int bits;
    int line;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static Tuple *ReplaceDst(Tuple *, Tuple *, Tuple *);
    static Tuple *MakeSym(unsigned long, TupleType, tagSYM *);
    static Tuple *FindMemRef(Tuple *, Tuple *, Tuple **);
    static void ChangeToAddress(Tuple *);
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
};
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
struct tagSYM {
    TupleType type;
    tagSYMBOL *symbol;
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
    tagSYM *replacement;            // 0x38
    Tuple *last;
};
struct tagFUNC;
struct SYMBOLNODE { SYMBOLNODE *next; tagSYMBOL *symbol; };
extern const unsigned long SymExtractOpcode[];
tagSYM *SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);
// The symbol that a leaf names or goes through.
static __forceinline tagSYM *SymbolOf(Tuple *leaf)
{
    switch (leaf->kind) {
    case 1: case 2: case 3:
        return leaf->sym;
    case 5: case 6:
        return leaf->indirect;
    }
    return 0;
}
static __forceinline bool IsAddressed(tagSYMBOL *symbol)
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    SYMBOLNODE *node = state->addressed;
    while (node && node->symbol != symbol)
        node = node->next;
    return node != 0;
}
// @ 0x101c4a60 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,24,23,25,26,27,28,29,30,31
void BGIReplaceVulnerableAppearances(tagFUNC *func, Tuple *, Tuple *t)
{
    int pass = 0;
    Tuple *next;
    for (Tuple *leaf = t->src;; leaf = next) {
        if (!leaf) {
            if (pass++)
                return;
            leaf = t->dst;
            if (!leaf)
                return;
        }
        next = leaf->next;
        tagSYM *sym = SymbolOf(leaf);
        if (!sym)
            continue;
        tagSYM *owner = sym->first;
        if (owner->kind != 5 || !owner->replacement)
            continue;
        tagSYM *made = SymMakeEquiv(owner->replacement, sym->type, sym->field_24, sym->field_28);
        if (leaf->kind > 3)
            leaf->indirect = made;
        else
            leaf->sym = made;
        if (!(owner->symbol->flags & 8) || !IsAddressed(owner->symbol))
            continue;
        if (leaf->bits & 0x80) {
            Tuple *list = 0;
            Tuple *access = Tuple::FindMemRef(t, leaf, &list);
            tagSYM *target = made->type.IsCompatibleWith(access->type) ? made : SymMakeEquiv(made, access->type, access->type.Size(), 0);
            Tuple *direct = Tuple::MakeSym(SymExtractOpcode[target->kind], access->type, target);
            Tuple *first = t->src;
            __assume(first != 0);
            if (list == first)
                Tuple::ReplaceSrc(t, access, direct);
            else
                Tuple::ReplaceDst(t, access, direct);
        } else
            Tuple::ChangeToAddress(leaf);
    }
}
