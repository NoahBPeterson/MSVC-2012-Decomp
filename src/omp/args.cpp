// OpenMP lowering helpers that build an argument tuple.
// Passing a TupleType by value builds the stack temporary the original shows
// (push ecx / mov [esp], eax), so TupleType here has the copy constructor of
// tuple.h; fleet/tuple_s060.h's TupleType does not, which is why this file
// declares its own Tuple rather than including the fleet header.
#include "context.h"
class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

struct tagSYMBOL;
struct SymOwner {
    int field_0;
    tagSYMBOL *field_4;
};

class Tuple;

struct tagSYM {
    TupleType type;
    char pad_4[4];
    unsigned char field_8;
    unsigned char pad_9[2];
    unsigned char field_b;
    SymOwner *owner;
    char pad_10[8];
    Tuple *field_18;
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
    TupleType type;
    int field_14;
    Tuple *prev;
    void *block;
    unsigned short line;
    unsigned short field_22;
    union { int field_24; tagSYM *sym; };
    int field_28;
    int field_2c;
    Tuple *src;
    Tuple *dst;

    static void InsertAfter(Tuple *where, Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *InsertSrc2(Tuple *instr, Tuple *leaf);
    static Tuple *MakeDataAddr(unsigned long op, tagSYM *sym);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeSymSimple(tagSYM *sym);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *leaf,
                               void(__fastcall *insert)(Tuple *, Tuple *), Tuple *t);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
    static Tuple *MakeUserVar(tagSYMBOL *sym);
    static Tuple *MakeTmpVar(TupleType type);
    static Tuple *UseLeaf(Tuple *t);
};

extern unsigned long SymExtractOpcode[];

// @ 0x101d7be0 exact
void __fastcall OmpAddSymArg(Tuple *t, tagSYM *sym)
{
    Tuple *tmp = Tuple::MakeTmpUnary(0x50d, sym->type, Tuple::MakeSymSimple(sym), Tuple::InsertBefore, t);
    Tuple::InsertSrc2(t, Tuple::UseLeaf(tmp->dst));
}

// @ 0x101d9a00 exact
void __fastcall OmpReductionDeadAssign(Tuple *t1, Tuple *t2)
{
    tagSYM *sym = t2->src->next->sym->field_18->src->sym;
    Tuple::MakeUnary(0x510, sym->type, Tuple::MakeTmpVar(sym->type),
                     Tuple::MakeUserVar((tagSYMBOL *)sym->owner->field_4), Tuple::InsertAfter, t1);
}

