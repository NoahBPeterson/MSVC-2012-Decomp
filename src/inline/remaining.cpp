// inline.obj: after inlining, an object whose address is only loaded from becomes an extract of it.
// build: ltcg
#include <new>
#include "accessors.h"

struct tagTUPLELIST;
class Tuple;

struct tagSYM {
    char field_0[8];
    unsigned char kind;                                 // 0x08  3: a temporary
    char field_9[0xf];
    Tuple *def;                                         // 0x18  the single definition
};

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    virtual ~Tuple() {}
    Tuple *next;                                        // 0x04
    int opcode;                                         // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                                     // 0x10
    int field_14;
    Tuple *prev;                                        // 0x18
    int field_1c;
    unsigned short line;                                // 0x20
    unsigned short field_22;
    tagSYM *sym;                                        // 0x24
    int field_28;
    int field_2c;
    Tuple *src;                                         // 0x30
    Tuple *dst;
    char field_38[0x10];
    unsigned short intrinsic;                           // 0x48

    static Tuple *FindDef(Tuple *t, Tuple *leaf, Tuple **out);
    static void Remove(Tuple *t, int);
    static void ChangeToExtract(Tuple *t);
    static Tuple *ChangeLeafType(Tuple *t, TupleType type);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *replacement);
    static void SetKind(Tuple *t, unsigned char kind);
    static void Free(Tuple *t);
};

int WrnUpdateMarklist(tagTUPLELIST **list, Tuple *t, Tuple *other);
Tuple *SduRemoveNoEffect(Tuple *t, int);

class SymTuple : public Tuple {
public:
    SymTuple() { kind = 2; }
};
class IndirTuple : public Tuple {
public:
    IndirTuple() { kind = 6; }
};

// tuple.obj's bodies, so that the whole-program link knows what they read and which registers they keep:
// ChangeToExtract leaves ecx alone. Of SetKind (0x10148220) these are the two kinds that it asks for.
__declspec(noinline) void Tuple::SetKind(Tuple *t, unsigned char kind)
{
    switch (kind) {
    case 2: new (t) SymTuple; break;
    case 6: new (t) IndirTuple; break;
    }
}
__declspec(noinline) void Tuple::ChangeToExtract(Tuple *t)
{
    SetKind(t, t->kind == 3 ? 2 : 6);
}
__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

CHECKED_READ(kind)
CHECKED_READ(sym)
CHECKED_READ(def)

// The assertion after the read keeps the field in a register of its own for the compare.
static __forceinline unsigned short IntrinsicNum(Tuple *t)
{
    unsigned short num = t->intrinsic;
    __assume(t != 0);
    return num;
}

// The mask passes through the parameter of a second helper: it is kept as a value (`and`, not `test`), and unlike a named
// local it gets no stack slot, which would push `found` one slot further down.
static __forceinline int Kept(int mask)
{
    __assume((unsigned)mask <= 6);
    return mask;
}

// A register operand (kinds 1 and 2).
static __forceinline int IsReg(const Tuple *t)
{
    return Kept((1 << Read_kind(t)) & 6);
}

enum { OP_LDOBJ = 0x524, KIND_INTRINSIC = 0x12, INTRINSIC_LDOBJ_ADDR = 0x21b };

// @ 0x101c9c90 exact
void InlFixLDOBJ(Tuple *t, tagTUPLELIST **marks)
{
    for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
        if (!IsReg(leaf) || !Read_def(Read_sym(leaf)))
            continue;
        Tuple *load = Read_def(Read_sym(leaf));
        if (load->opcode != OP_LDOBJ)
            continue;
        Tuple *address = load->src;
        Tuple *call;
        if (IsReg(address) && Read_def(Read_sym(address))) {
            call = Read_def(Read_sym(address));
        } else if (IsReg(address) && Read_sym(address)->kind == 3 && !Read_sym(address)->def) {
            Tuple *found;
            Tuple *def = Tuple::FindDef(load, address, &found);
            call = def->src->sym->def;
            WrnUpdateMarklist(marks, def, 0);
            Tuple::Remove(def, 0);
        } else {
            continue;
        }
        if (call && call->kind == KIND_INTRINSIC && IntrinsicNum(call) == INTRINSIC_LDOBJ_ADDR) {
            Tuple *object = call->src->sym->def->src;
            if (object->kind == 3) {
                Tuple::ChangeToExtract(object);
                Tuple::ChangeLeafType(object, load->type);
                Tuple::ReplaceSrc(load, load->src, object);
                SduRemoveNoEffect(call, 1);
            }
        }
    }
}
