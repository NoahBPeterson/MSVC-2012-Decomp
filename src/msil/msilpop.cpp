// Pops a value off the MSIL stack, dropping the definition that produced it when it has no other effect.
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
    union { Tuple *prev; unsigned long token; };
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
    static void RemoveDst(Tuple *, Tuple *);
    static void Free(Tuple *);
    static Tuple *FindPrevInstr(Tuple *);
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
Tuple *SduRemoveNoEffectDef(Tuple *);
// @ 0x101ff9a0 forced frame align pad
Tuple *MSILPop(Tuple *t, Tuple *where)
{
    if (t->kind == 2 && (t->sym->field_38 & 2)) {
        Tuple *instr = Tuple::FindPrevInstr(where);
        Tuple::RemoveDst(instr, instr->dst);
    } else if ((1 << t->kind & 6) && t->sym->def)
        SduRemoveNoEffectDef(t);
    else if (t->kind == 6) {
        Tuple *src = t->src;
        if ((1 << src->kind & 6) && src->sym->def)
            SduRemoveNoEffectDef(src);
    }
    Tuple *result = t->prev;
    Tuple::Free(t);
    return result;
}
