// Tuple::CmpInstrs: an order over instructions and their operand trees (tuple.obj).
class TupleType {
public:
    unsigned bits;                                  // bits 0..11: the size, bits 12..16: the base type
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short Size() const { return (unsigned short)(bits & 0xfff); }
    int IsCompatibleWith(TupleType other) const;
};
class Tuple;
struct tagSYM {
    char field_0[0x18];
    Tuple *definition;              // +0x18
};
extern __declspec(thread) int tls_dd38;

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition : 5, condition_5 : 3;
    TupleType type;
    char field_14[0x10];
    tagSYM *sym;
    char field_28[8];
    Tuple *src;
    Tuple *dst;
    char field_38[4];
    union { unsigned char mode; struct { int field_0, field_4, field_8, field_c; } *info; };
    unsigned char field_40;
    char field_41[7];
    unsigned short intrinNum;

    static unsigned char IsOpcodeSignSensitive(unsigned long opcode);
    static unsigned char SkipPas(Tuple **list);
    static int CmpMemRefFields(Tuple *a, Tuple *b);
    static int CmpLeafs(Tuple *a, Tuple *b);
    static int CmpInstrs(Tuple *a, Tuple *b);
};
enum { OP_CONVERT = 0x514 };

// The masks in a local, returned by value, keep the full-width `and` of the original (docs/codegen.md).
static __forceinline int IsLeaf(Tuple *t)
{
    int mask = (1 << t->kind) & 0xffe;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline int IsSymbol(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}
// Whether the leaf is a symbol whose one definition is known.
static __forceinline bool HasDefinition(Tuple *t)
{
    return ((1 << t->kind) & 6) && t->sym->definition;
}
static __forceinline bool IsDefinedSymbol(Tuple *t) { return IsSymbol(t) && t->sym->definition; }

// Whether an address is made of nothing but symbols with known definitions.
static __forceinline bool AddressHasDefinitions(Tuple *t)
{
    return t->kind == 6 && (!t->src || HasDefinition(t->src)) && (!t->dst || HasDefinition(t->dst));
}

static __forceinline int CmpDefinitions(Tuple *a, Tuple *b)
{
    if (a && b)
        return Tuple::CmpInstrs(a->sym->definition, b->sym->definition);
    if ((a && !b) || (!a && b))
        return a ? 1 : -1;
    return 0;
}

// Whether the pseudo instruction must stay apart from every other one.
static __forceinline bool IsUnique(Tuple *t)
{
    return t->kind == 0x14 && (t->opcode == 0x56d || t->opcode == 0x56f || t->opcode == 0x571 ||
                               (t->opcode > 0x57c && t->opcode <= 0x57e) || t->opcode == 0x586);
}

// @ 0x100af070 open 89% layout: whole; block order, registers and the counts of the profile are left
int Tuple::CmpInstrs(Tuple *a, Tuple *b)
{
    for (;;) {
        if (a == b)
            return 0;
        if (!a)
            return -1;
        if (!b)
            return 1;
        if (a->opcode != b->opcode) {
            if (a->opcode == OP_CONVERT) {
                Tuple *&operand = a->src;
                if (a->type.IsCompatibleWith(operand->type)) {
                    a = operand;
                    continue;
                }
            }
            if (b->opcode == OP_CONVERT) {
                Tuple *&operand = b->src;
                if (b->type.IsCompatibleWith(operand->type)) {
                    b = operand;
                    continue;
                }
            }
            return a->opcode < b->opcode ? -1 : 1;
        }
        if (IsLeaf(a)) {
            if (!IsLeaf(b))
                return -1;
            if (HasDefinition(a) && HasDefinition(b)) {
                a = a->sym->definition;
                b = b->sym->definition;
                continue;
            }
            if (AddressHasDefinitions(a) && AddressHasDefinitions(b)) {
                int order = CmpMemRefFields(a, b);
                if (order)
                    return order;
                order = CmpDefinitions(a->src, b->src);
                if (order)
                    return order;
                return CmpDefinitions(a->dst, b->dst);
            }
            return CmpLeafs(a, b);
        }
        if (IsLeaf(b))
            return 1;
        if (!tls_dd38 && IsUnique(a))
            return 1;
        if (a->type.bits != b->type.bits &&
            (IsOpcodeSignSensitive(a->opcode) || !a->type.IsCompatibleWith(b->type)))
            return a->type.bits < b->type.bits ? -1 : 1;
        if (a->opcode == OP_CONVERT && a->type.Size() > a->src->type.Size() &&
            a->src->type.bits != b->src->type.bits)
            return a->src->type.bits < b->src->type.bits ? -1 : 1;

        Tuple *x = a->dst;
        Tuple *y = b->dst;
        while (x && y) {
            if (!tls_dd38 && (SkipPas(&y) | SkipPas(&x)))
                continue;
            if (IsDefinedSymbol(x) && IsDefinedSymbol(y)) {
                if (x->kind != y->kind)
                    return x->kind < y->kind ? -1 : 1;
                if (!x->type.IsCompatibleWith(y->type))
                    return x->type.bits < y->type.bits ? -1 : 1;
            } else {
                int order = CmpLeafs(x, y);
                if (order)
                    return order;
            }
            x = x->next;
            y = y->next;
        }
        if (!x && y)
            return -1;
        if (x && !y)
            return 1;

        x = a->src;
        y = b->src;
        while (x && y) {
            if (!tls_dd38 && (SkipPas(&y) | SkipPas(&x)))
                continue;
            int order = CmpInstrs(x, y);
            if (order)
                return order;
            x = x->next;
            y = y->next;
        }
        if (!x && y)
            return -1;
        if (x && !y)
            return 1;

        switch (a->kind) {
        case 0xc: case 0xd: case 0xf: case 0x14:
            if (a->opcode == 0x581) {
                if (a->info->field_8 != b->info->field_8)
                    return a->info->field_8 - b->info->field_8;
                if (a->info->field_c != b->info->field_c)
                    return a->info->field_c - b->info->field_c;
            }
            return 0;
        case 0xe:
            if (a->opcode > 0 && a->opcode < 0x4f5 && b->opcode > 0 && b->opcode < 0x4f5)
                return 0;
            if (a->field_40 == b->field_40)
                return 0;
            return a->field_40 < b->field_40 ? -1 : 1;
        case 0x10:
            if (a->mode == b->mode)
                return 0;
            return a->mode < b->mode ? -1 : 1;
        case 0x11:
            if (a->condition == b->condition)
                return 0;
            return a->condition < b->condition ? -1 : 1;
        case 0x12:
            if (a->intrinNum == b->intrinNum)
                return 0;
            return a->intrinNum < b->intrinNum ? -1 : 1;
        case 0x15:
            return 1;
        default:
            __assume(0);
        }
    }
}
