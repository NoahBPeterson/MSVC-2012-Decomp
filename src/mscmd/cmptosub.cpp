// Says whether a compare can be replaced by the flags of a subtraction.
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
    Tuple *def;
    char field_1c[0x1c];
    unsigned flags;
    int field_3c;
    unsigned defs;
    unsigned refs;
};
class Tuple {
public:
    int field_0;
    Tuple *volatile next;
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
};
int MscCmpToSubLegalSrc(Tuple *t, unsigned char condition, Tuple *sub);
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
static __forceinline int IsKind(unsigned char kind, int wanted) { return kind == wanted; }
static __forceinline int GetSize(Tuple *t) { return *(unsigned short *)&t->type & 0xfff; }
// @ 0x101d56a0 exact
int MscCmpToSubIsLegal(Tuple *t, unsigned char condition, Tuple *sub)
{
    if (!sub || t->opcode != 0x53d)
        return 0;
    if (!In(t->type.bits >> 12 & 0x1f, 0x1e))
        return 0;
    if (GetSize(t) != 8 && GetSize(t) != 4)
        return 0;
    Tuple *src = t->src;
    if (src->kind == 7 && IsKind(src->next->kind, 7))
        return 0;
    if (src->kind == 7 && !src->value)
        return 0;
    if (IsKind(src->next->kind, 7)) {
        Tuple *second = src->next;
        if (!second->value)
            return 0;
    }
    if (condition == 1 || condition == 2)
        return 1;
    return MscCmpToSubLegalSrc(t, condition, sub) != 0;
}
