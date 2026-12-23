// Breaks the single-definition links of a tuple's sources, copying through a temporary where the definition is a call result.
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
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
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
    static Tuple *Copy(Tuple *, enum tagMEMPOOL);
    static Tuple *MakeTmpVar(TupleType);
    static void InsertAfter(Tuple *, Tuple *);
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static void ChangeSDSUtoSDMU(Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
};
struct tagSYMLINK {
    int field_0;
    int field_4;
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
enum tagMEMPOOL { POOL_0 };
struct tagFUNC { char field_0[0xe8]; unsigned flags; };
struct BgiState { char field_0[0xdcc4]; tagFUNC *func; };
extern __declspec(thread) BgiState tls_8;
void ChangeSymDef(tagSYM *, Tuple *);
#include "accessors.h"
CHECKED_READ(def)
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
// @ 0x101c5720 exact
void BreakSrcSDSU(Tuple *t)
{
    Tuple *next;
    for (Tuple *s = t->src; s; s = next) {
        next = s->next;
        if (In(s->kind, 6) && Read_def(s->sym)) {
            Tuple *def = s->sym->def;
            if (def->kind == 0x12) {
                Tuple *tmp = Tuple::MakeTmpVar(s->type);
                if (((unsigned short)tmp->type.bits & 0xfff) >= 0x10) {
                    BgiState *state = &tls_8;
                    __assume(state != 0);
                    state->func->flags |= 8;
                }
                Tuple *move = Tuple::MakeUnary(0x510, s->type, tmp, Tuple::Copy(s, POOL_0), Tuple::InsertAfter, def);
                ChangeSymDef(move->src->sym, def);
                Tuple::ReplaceSrc(t, s, Tuple::Copy(move->dst, POOL_0));
            } else
                Tuple::ChangeSDSUtoSDMU(def);
        }
    }
}
