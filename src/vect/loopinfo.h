// The vectoriser's record of a counted loop (Tuple::field_3c of the loop's tuple), the blocks it walks and small
// accessors, for the passes of vect.obj that run over all loops. Offsets are read off the code of 17.00.61030.
#pragma once

struct tagSYM;
struct tagBLOCK;
enum tagMEMPOOL { MEMPOOL_0 };

enum { TUPLE_IS_INSTR = 1 };            // Tuple::flags

class TupleType {
public:
    unsigned bits;                      // bits 12..16: the base type
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    static bool EquivType(const TupleType &a, const TupleType &b);
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                     // 0x10
    int field_14;
    Tuple *prev;
    unsigned operandFlags;              // 0x1c
    unsigned short line;
    unsigned short field_22;
    union { tagSYM *sym; unsigned char size; };
    union {
        __int64 value;                  // 0x28: of a constant
        struct { union { tagBLOCK *block; int field_28; }; int field_2c; };
    };
    Tuple *src;
    Tuple *dst;
    int field_38;
    struct LoopInfo *loop;              // 0x3c: of a loop's tuple
    int field_40;
    int field_44;
    unsigned short intrinNum;

    static Tuple *FindUse(Tuple *t, Tuple **leaf);
    static void RemoveEx(Tuple *t);
    static Tuple *UnlinkSrc(Tuple *t, Tuple *src);
    static Tuple *ReplaceAndUnlinkSrc(Tuple *t, Tuple *src, Tuple *by);
    static Tuple *MakeTmpVar(TupleType type);
    static Tuple *ChangeLeafType(Tuple *leaf, TupleType type);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
};

struct tagSYM {
    char field_0[0x18];
    Tuple *def;                     // 0x18: the only definition, when the symbol has one
    int field_1c;
    int number;                     // 0x20
};

struct tagBLOCK {
    tagBLOCK *next;
    char field_4[0x14];
    unsigned flags;
    Tuple *start;                   // 0x1c
    Tuple *end;                     // 0x20
};

struct LoopCounts {
    char field_0[0x20];
    unsigned __int64 count;         // 0x20
};

struct LoopInfo {
    Tuple *lower;                   // 0x00
    Tuple *upper;                   // 0x04
    char field_8[0x14];
    Tuple *stride;                  // 0x1c
    Tuple *iv;                      // 0x20
    Tuple *first;                   // 0x24: the label of the first block
    int field_28;
    Tuple *last;                    // 0x2c: the label of the block after the loop
    int field_30;
    int level;                      // 0x34
    unsigned char field_38;
    char field_39[0xc];
    unsigned char field_45;
    char field_46[2];
    int field_48;
    unsigned char field_4c;
    unsigned char field_4d;
    unsigned char field_4e;
    unsigned char field_4f;
    unsigned char field_50;
    char field_51[0x17];
    Tuple *inner;                   // 0x68
    Tuple *sibling;                 // 0x6c
    Tuple *outer;                   // 0x70
    char field_74[0x2c];
    TupleType type;                 // 0xa0: the element type all statements agree on
    TupleType field_a4;
    char field_a8[9];
    unsigned char vectorized;       // 0xb1
    unsigned char field_b2;
    unsigned char field_b3;
    unsigned char field_b4;
    char field_b5[7];
    LoopCounts *counts;             // 0xbc
    unsigned char field_c0;
    unsigned char field_c1;
    char field_c2[6];
    double cost;                    // 0xc8: of all iterations
    double bodyCost;                // 0xd0
    int unroll;                     // 0xd8
    char field_dc[8];
    unsigned char field_e4;
};

static __forceinline LoopInfo *InfoOf(Tuple *loop) { return loop->loop; }
static __forceinline tagBLOCK *BlockOf(Tuple *label) { return label->block; }

// The block after `block` in a loop; an inner loop's tuple at the end of the block leads to the block behind it.
static __forceinline tagBLOCK *NextBlock(tagBLOCK *block)
{
    if (block->end->prev->kind == 0x1f)
        return BlockOf(block->end->prev->next);
    return block->next;
}

// The same through accessors that assert after the read, as some of the passes have it (docs/codegen.md, Reading fields).
#define READ_THEN_CHECK(name, field) \
    template<class T> static __forceinline auto name(T *p) -> decltype(p->field) \
    { \
        auto value = p->field; \
        __assume(p != 0); \
        return value; \
    }
READ_THEN_CHECK(KindOf, kind)
READ_THEN_CHECK(PrevOf, prev)
READ_THEN_CHECK(ValueOf, value)
READ_THEN_CHECK(LowerOf, lower)
READ_THEN_CHECK(UpperOf, upper)
READ_THEN_CHECK(StrideOf, stride)

static __forceinline tagBLOCK *NextLoopBlock(tagBLOCK *block)
{
    if (KindOf(PrevOf(block->end)) == 0x1f)
        return BlockOf(PrevOf(block->end)->next);
    return block->next;
}

// Is the operand one of these kinds? 6: a symbol or register.
static __forceinline int IsKindIn(Tuple *leaf, int kinds)
{
    int mask = (1 << KindOf(leaf)) & kinds;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline int IsSymbolLeaf(Tuple *leaf) { return IsKindIn(leaf, 6); }

bool __fastcall VECT_IsMemoryOperation(Tuple *t);
bool __fastcall VECT_IsAddressInstruction(Tuple *t);

extern TupleType g_103f38b8;        // no type yet
