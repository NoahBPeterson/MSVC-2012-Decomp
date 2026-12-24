// Hoisting the arguments of an SDSU tree out in front of the tree, from sdsu.obj.
// build: ltcg
struct tagBLOCK;

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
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
    tagBLOCK *block;
    unsigned short line;
    unsigned short field_22;
    union {                             // 0x24
        struct SpecInfo *spec;
        int order;                      // the low half is an instruction's place in the list
    };
    int field_28;
    int field_2c;
    Tuple *src;
    Tuple *dst;

    static int IsBeforeTup(Tuple *a, Tuple *b);
    static Tuple *MakeExcept(unsigned long opcode, TupleType type);
    static Tuple *MakeTmpVar(TupleType type);
    static Tuple *UnlinkSrc(Tuple *t, Tuple *src);
    static Tuple *AppendSrc(Tuple *t, Tuple *src);
    static Tuple *AppendDst(Tuple *t, Tuple *dst);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void ChangeSDSUtoSDMU(Tuple *t);
};

// The node a leaf's field_24 points at: the tuple that defines the leaf at 0x18.
struct SpecInfo {
    char field_0[0xb];
    unsigned char flags;                // 0xb: 4 SDMU, 8 not to be hoisted
    char field_c[0xc];
    Tuple *volatile def;                // 0x18: volatile keeps the test as a compare against memory
};

Tuple *SduMoveExpr(Tuple *instr);

#define IS_SPEC_LEAF(s) ((1 << (s)->kind) & 6)

// The body of src/tuple/ops.cpp: SduHoistArgs relies on it leaving edx alone.
__declspec(noinline) int Tuple::IsBeforeTup(Tuple *a, Tuple *b)
{
    return (unsigned short)a->order < (unsigned short)b->order;
}
// For the instruction t ahead of limit: hoist the conversions feeding its tree leaves (opcodes 0x50d and 0x524) into
// temporaries computed in front of them, the trees below first. Returns whether anything was hoisted.
// @ 0x101e4680 forced frame align on
int SduHoistArgs(Tuple *t, Tuple *limit, int move)
{
    int result = 0;
    int hoisted = 0;
    if (t == limit || Tuple::IsBeforeTup(t, limit))
        return 0;
    for (Tuple *s = t->src; s; s = s->next) {
        if (IS_SPEC_LEAF(s)) {
            SpecInfo *info = s->spec;
            if (info->def)
                result |= SduHoistArgs(info->def, limit, move);
        }
    }
    if (t->kind == 0xe || t->kind == 0x12) {
        for (Tuple *s = t->src; s; s = s->next) {
            if (IS_SPEC_LEAF(s)) {
                Tuple *def = s->spec->def;
                if (def && (def->opcode == 0x50d || def->opcode == 0x524) && Tuple::IsBeforeTup(def, limit)) {
                    if (def->src->kind != 2 || !(def->src->spec->flags & 8)) {
                        Tuple *except = Tuple::MakeExcept(0x583, def->type);
                        Tuple *arg = def->src;
                        Tuple::UnlinkSrc(def, arg);
                        Tuple::AppendSrc(except, arg);
                        Tuple *tmp = Tuple::MakeTmpVar(def->type);
                        tmp->spec->flags |= 0xc;
                        Tuple::AppendDst(except, tmp);
                        Tuple::AppendSrc(def, tmp);
                        Tuple::InsertBefore(def, except);
                        hoisted = 1;
                    }
                }
            }
        }
        if (hoisted && t->kind == 0xe) {
            Tuple *dst = t->dst;
            if (dst && IS_SPEC_LEAF(dst) && dst->spec->def) {
                Tuple::ChangeSDSUtoSDMU(t);
                t->dst->spec->flags |= 4;
                if (move)
                    SduMoveExpr(t);
            }
        }
    }
    return hoisted | result;
}
