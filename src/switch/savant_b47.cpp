// LurProcessIndirInterf, from lur.obj.
#include "accessors.h"

class Tuple;
struct tagLOOP;
struct tagSYM {
    char field_0[8];
    unsigned char kind;             // 0x8
    char field_9[0xf];
    Tuple *definition;              // 0x18: the one instruction that sets it
};
class TupleType {
public:
    unsigned short bits;            // bits 0..11: the size
    unsigned short high;
    __forceinline unsigned short Size() const { return bits & 0xfff; }
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;                     // 0x8
    unsigned char kind;             // 0xc
    unsigned char flags;            // 0xd
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                 // 0x10
    int field_14;
    Tuple *prev;                    // 0x18
    int field_1c;
    int field_20;
    tagSYM *sym;                    // 0x24
    union {
        __int64 value;              // 0x28: of a constant
        struct {
            unsigned pas;           // 0x28: of a memory operand
            tagLOOP *loop;          // 0x2c: of an instruction
        };
    };
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    static int CmpLeafs(Tuple *a, Tuple *b);
};

int LurHasUnknownLeaf(Tuple *t, tagLOOP *loop);
Tuple *DisamCalcBinary(Tuple *a, Tuple *b, unsigned long op, tagLOOP *loop);
Tuple *DisamLinearizedLevelZero(Tuple *t, unsigned mask);
unsigned ItfGetRealIndex(unsigned pas);
unsigned ItfNewPAS(unsigned pas, long delta, unsigned size);
unsigned ItfNewValuePas(unsigned pas);
void ItfUpdatePasIndex(Tuple *t, unsigned pas);

// The bit of the tuple's kind, if it is one of Kinds (a mask), otherwise 0.
template<int Kinds> static __forceinline int KindIn(Tuple *t)
{
    __assume(t != 0);
    unsigned char kind = t->kind;
    int mask = (1 << kind) & Kinds;
    __assume(mask <= Kinds);
    return mask;
}
static __forceinline int IsVariable(Tuple *t) { return KindIn<6>(t); }
static __forceinline int IsConstant(Tuple *t) { return KindIn<0x180>(t); }
static __forceinline int IsLeaf(Tuple *t) { return KindIn<0xffe>(t); }

// The original reads these fields again for each use.
CHECKED_READ(definition)
CHECKED_READ(src)
CHECKED_READ(value)

// Makes the set of locations that a memory operand of a loop may touch more exact: `other` is a second memory operand,
// and when the distance between the two addresses is a constant, the set is narrowed by it. An address that is a plain
// variable is followed through the copy in front of the instruction (`user`, `otherUser`) that sets it.
// @ 0x1008a6f0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,49,50,51,21,22,23,20,24,25,52,53,54,13,14,15,16,17,18,19~,26,27,28,29,30,31,32/33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48; speed off; conv ?DisamLinearizedLevelZero@@YIPAVTuple@@PAV1@I@Z dead=0,1; conv ?DisamCalcBinary@@YIPAVTuple@@PAV1@0KPAUtagLOOP@@@Z dead=2; prio _memory$1 first; counts entry=81 fill L4#1=1/81 L4#2=81/1 L19#1=1/81 L19#2=81/1 L20#2=1/0 L33#1=81/1 L38#1=0/81 L38#2=0/81 L44#1=1/81 L44#2=81/1 L46#1=1/81 L46#2=81/0 L48#1=81/0 L50#1=6/0 L52#1=1/81 L52#2=1/81; frame align pad
void LurProcessIndirInterf(unsigned, Tuple *memory, Tuple *other, Tuple *user, Tuple *otherUser, tagLOOP *loop)
{
    Tuple *b = other->src;
    Tuple *a = memory->src;
    if (!(IsVariable(a) && Read_definition(a->sym))) {
        if (IsVariable(a) && a->sym->kind == 3 && !Read_definition(a->sym)) {
            if (IsVariable(b) && b->sym->kind == 3 && !Read_definition(b->sym) &&
                a->sym == b->sym)
                return;
            Tuple *copy = user->prev;
            if (!(copy->flags & 1) || copy->opcode != 0x510 ||
                !(IsVariable(Read_src(copy)) && Read_definition(Read_src(copy)->sym)) ||
                Tuple::CmpLeafs(a, copy->dst) != 0) {
                memory->pas = ItfGetRealIndex(memory->pas);
                return;
            }
            a = Read_src(copy);
        }
    }
    if (!(IsVariable(b) && Read_definition(b->sym))) {
        if (IsVariable(b) && b->sym->kind == 3 && !Read_definition(b->sym)) {
            Tuple *copy = otherUser->prev;
            if (!(copy->flags & 1) || copy->opcode != 0x510 ||
                !(IsVariable(Read_src(copy)) && Read_definition(Read_src(copy)->sym)) ||
                Tuple::CmpLeafs(b, copy->dst) != 0) {
                memory->pas = ItfGetRealIndex(memory->pas);
                return;
            }
            b = Read_src(copy);
        }
        if (b->kind == 2 && a->kind == 2 && b->sym == a->sym)
            return;
    }
    if (LurHasUnknownLeaf(b, loop)) {
        memory->pas = ItfGetRealIndex(memory->pas);
        return;
    }
    tagLOOP *saved;
    if (IsVariable(a) && Read_definition(a->sym)) {
        saved = Read_definition(a->sym)->loop;
        Read_definition(a->sym)->loop = 0;
    } else
        saved = loop;
    Tuple *distance = DisamCalcBinary(a, b, 0x52d, loop);
    if (distance->opcode != 0x510 || !IsConstant(distance->src))
        distance = DisamLinearizedLevelZero(distance, 0);
    if (distance && IsLeaf(distance) && IsConstant(distance))
        memory->pas = ItfNewPAS(memory->pas, (long)Read_value(distance), memory->type.Size());
    else if (distance && IsConstant(distance->src) && distance->src->value != 0)
        memory->pas = ItfNewPAS(memory->pas, (long)Read_value(distance->src), memory->type.Size());
    else if (!(distance && IsConstant(distance->src) && distance->src->value == 0))
        ItfUpdatePasIndex(memory, ItfNewValuePas(memory->pas));
    if (IsVariable(a) && Read_definition(a->sym))
        Read_definition(a->sym)->loop = saved;
}
