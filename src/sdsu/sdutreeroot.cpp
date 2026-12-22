// Climbs from a tuple to the root of its single-definition, single-use tree.
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) { bits = other.bits; }
};
class Tuple;
struct tagSYM {
    char field_0[8];
    unsigned char storage;
    unsigned char field_9;
    char field_a[2];
    Tuple *uses;
    char field_10[8];
    Tuple *def;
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
    char field_20[4];
    tagSYM *sym;
    char field_28[8];
    Tuple *src;
    Tuple *dst;
    static Tuple *FindUseSym(Tuple *t, tagSYM *sym, Tuple **operand);
};
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
// Says whether the leaf only carries extra information, such as an alias or a killed register.
static __forceinline int IsAux(Tuple *const &leaf)
{
    return In(leaf->kind, 0xffe) && leaf->flags & 0x80 || leaf->kind == 0xb || leaf->kind == 0xa;
}
// Says whether the leaf is a symbol or a register that has a single definition.
static __forceinline int HasDef(Tuple *leaf)
{
    int found = 1 << (signed char)leaf->kind & 6;
    if (found) {
        if (leaf->sym->def)
            found = 1;
        else
            found = 0;
    }
    return found;
}
// @ 0x10061010 forced 0,9,1,2,3,8,10,4,5,6,7; shrinkwrap off
Tuple *SduTreeRoot(Tuple *t)
{
    while (t->dst && HasDef(t->dst) && (!t->dst->next || IsAux(t->dst->next)))
        t = Tuple::FindUseSym(t, t->dst->sym, 0);
    return t;
}

