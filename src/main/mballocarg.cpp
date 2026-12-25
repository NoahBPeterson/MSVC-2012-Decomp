// Says whether a call gets the result of _mballoc as an argument.
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) { bits = other.bits; }
};
class Tuple;
struct tagSYMBOL;
struct tagSYM {
    char field_0[8];
    unsigned char storage;
    unsigned char field_9;
    char field_a[2];
    Tuple *uses;
    char field_10[8];
    Tuple *volatile def;
    char field_1c[0x1c];
    unsigned flags;
    int field_3c;
    unsigned defs;
    unsigned refs;
};
class Tuple {
public:
    int field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char marks;
    char field_e[2];
    TupleType type;
    char field_14[4];
    Tuple *prev;
    unsigned flags;
    int field_20;
    tagSYM *sym;
    union {
        __int64 value;
        struct {
            tagSYM *reg;
            int field_2c;
        };
    };
    Tuple *src;
    Tuple *dst;
    int field_38;
    Tuple *loop;
    char field_40[8];
    unsigned short id;
    static Tuple *FindDefSym(Tuple *t, tagSYM *sym, Tuple **operand);
};
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
// The source operand, through a reference with an assertion (docs/codegen.md, "Reading fields"). Invented: with it, the
// symbol gets the original's register.
static __forceinline Tuple *SrcOf(Tuple *t)
{
    Tuple *&src = t->src;
    __assume(&src != 0);
    return src;
}
// @ 0x101c6df0 exact
int HasMballocArg(Tuple *t)
{
    for (Tuple *arg = t->src; arg; arg = arg->next) {
        if (!In(arg->kind, 6))
            continue;
        tagSYM *sym = arg->sym;
        if (!sym->def)
            continue;
        Tuple *def = sym->def;
        if (def->opcode != 0x524)
            continue;
        Tuple *src = SrcOf(def);
        if (!In(src->kind, 6))
            continue;
        def = Tuple::FindDefSym(def, src->sym, 0);
        if (def && def->opcode == 0x583) {
            src = SrcOf(def);
            if (In(src->kind, 6))
                def = Tuple::FindDefSym(def, src->sym, 0);
        }
        if (def && def->kind == 0x12 && def->id == 0xdf)
            return 1;
    }
    return 0;
}
