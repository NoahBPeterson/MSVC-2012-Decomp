// build: /O2
// Counts the uses of every value in the blocks that can be reached from one block.
#include "context.h"
struct tagSYM;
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
    unsigned ssaKind : 2;
    unsigned defNo : 30;
    Tuple *prev;
    union { tagBLOCK *block; unsigned leafFlags; };
    unsigned short line;
    unsigned short field_22;
    union { tagSYM *sym; struct { unsigned char size; unsigned char state; }; };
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
struct tagSYM { char field_0[8]; unsigned char kind; unsigned char bits9; unsigned char bitsA; char field_b; tagSYM *owner; tagSYM *field_10; char field_14[4]; Tuple *def; Tuple *use; unsigned number; char field_24[0x20]; unsigned char bits44; };
struct FLOWARC { FLOWARC *next; int field_4[2]; tagBLOCK *block; };
struct tagBLOCK { tagBLOCK *next; tagBLOCK *prev; int field_8; FLOWARC *succs; char field_10[8]; unsigned flags; Tuple *first; Tuple *last; char field_24[0x94]; int number; };
struct BlockList { tagBLOCK *head; tagBLOCK *tail; };
struct tagFUNC { char field_0[8]; BlockList *blocks; };
extern const unsigned long RegAttrib[];
// Whether the leaf is a fixed register that is never renamed.
static __forceinline bool IsFixedReg(Tuple *leaf)
{
    return leaf->kind == 1 && leaf->reg && leaf->reg->kind == 1 && RegAttrib[leaf->reg->number] & 4;
}

struct SsaDefUses { int uses; int vectorUses; int field_8; };

// @ 0x10169320 forced 0,1,2,3,5,6,7,8,9,10,17,18,19,20,21,25,26,27,28,29,30,31,32,33,34,22,23,24~,11,12,13,14,15,16,4~
void SsaComputeForwardVectSizes(tagBLOCK *block)
{
    for (Tuple *t = block->first->next; t != block->last; t = t->next) {
        if (!(t->flags & 1))
            continue;
        unsigned char kind = t->kind;
        if (kind == 0x15 && t->opcode == 0x555)
            continue;
        int opcode = t->opcode;
        if (opcode != 0x577) {
            if (opcode == 0x547 || opcode == 0x54e || opcode == 0x54d || opcode == 0x54c)
                continue;
            if (kind == 0x14 && opcode != 0x574 && opcode != 0x58f && opcode != 0x583 && opcode != 0x571 && opcode != 0x56f && opcode != 0x573)
                continue;
        }
        if (tlsContext.haveDead && t->state == 0x12)
            continue;
        for (Tuple *leaf = t->src; leaf; leaf = leaf->next)
            if (1 << leaf->kind & 0x66 && !IsFixedReg(leaf)) {
                Tuple *def = leaf->prev;
                if (def)
                    tlsContext.uses[def->defNo].vectorUses++;
            }
    }
    for (FLOWARC *arc = block->succs; arc; arc = arc->next) {
        tagBLOCK *succ = arc->block;
        if (!(succ->flags & 1)) {
            succ->flags |= 1;
            SsaComputeForwardVectSizes(succ);
        }
    }
}
