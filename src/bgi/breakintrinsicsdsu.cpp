// Breaks the single-definition links of an intrinsic's sources, moving va_list setup before it, and gives the new insertion point.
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
    int field_14;
    Tuple *prev;
    union { tagBLOCK *block; unsigned leafFlags; };
    unsigned short line;
    unsigned short field_22;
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
    static void Unlink(Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static void ChangeSDSUtoSDMU(Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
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
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
#include "accessors.h"
CHECKED_READ(def)
enum tagMEMPOOL { POOL_0 };
struct tagFUNC { char field_0[0xe8]; unsigned flags; };
int IsVaAList(Tuple *, Tuple *);
unsigned long MapOpcode(unsigned long);
// @ 0x101c5550 exact
Tuple *BreakIntrinsicSDSU(Tuple *t)
{
    Tuple *where = t;
    Tuple *next;
    for (Tuple *s = t->src; s; s = next) {
        next = s->next;
        if (In(s->kind, 6) && Read_def(s->sym)) {
            Tuple *def = s->sym->def;
            if (def->opcode == 0x50d) {
                if (IsVaAList(t, def)) {
                    Tuple::Unlink(def);
                    Tuple::InsertBefore(where, def);
                    where = def;
                } else {
                    def->opcode = MapOpcode(0x510);
                    Tuple::ChangeSDSUtoSDMU(def);
                    if (((unsigned short)s->type.bits & 0xfff) >= 0x10) {
                        CContext *state = &tlsContext;
                        __assume(state != 0);
                        state->func->flags |= 8;
                    }
                    Tuple *value = def->src;
                    if (value->kind != 7)
                        value = def->dst;
                    where = Tuple::MakeTmpUnary(0x50d, s->type, Tuple::Copy(value, POOL_0), Tuple::InsertBefore, where);
                    Tuple::ReplaceSrc(t, s, Tuple::Copy(where->dst, POOL_0));
                }
            }
        }
    }
    return where;
}
