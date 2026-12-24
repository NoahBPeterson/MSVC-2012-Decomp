// build: ltcg
// Tuple::CmpInstrs: an order over instructions and their operand trees (tuple.obj).
class TupleType {
public:
    unsigned bits;                                  // bits 0..11: the size, bits 12..16: the base type
    TupleType() : bits(0) {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned short Size() const { return (unsigned short)(bits & 0xfff); }
    int IsCompatibleWith(TupleType other) const;
    __forceinline bool operator!=(TupleType other) const { return bits != other.bits; }
    __forceinline bool operator<(TupleType other) const { return bits < other.bits; }
};
class Tuple;
struct InstrInfo { int field_0, field_4, field_8, field_c; };
struct tagSYM {
    char field_0[0x18];
    Tuple *definition;              // +0x18
};
// The thread's compiler state. Defined here so that this file's own link puts it at 0 of the thread's block, as in the original.
struct ThreadState {
    char field_0[0xdd38];
    int field_dd38;                                 // +0xdd38
};
__declspec(thread) ThreadState tls_0;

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
    union { unsigned char mode; InstrInfo *info; };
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

// This function and SkipPas are defined here too (the project's own ones: src/tuple/kind_queries.cpp and src/tuple/ops.cpp),
// because CmpInstrs relies on the registers that they leave alone.
__declspec(noinline) unsigned char Tuple::IsOpcodeSignSensitive(unsigned long op)
{
    switch (op) {
    case 0x514:
    case 0x534: case 0x535: case 0x536: case 0x537:
    case 0x53d:
    case 0x541: case 0x542: case 0x543: case 0x544:
        return 1;
    default:
        return 0;
    }
}

enum { KIND_PAS = 0x16 };
__declspec(noinline) unsigned char Tuple::SkipPas(Tuple **p)
{
    unsigned char skipped = 0;
    while (*p && (*p)->kind == KIND_PAS) {
        *p = (*p)->next;
        skipped = true;
    }
    return skipped;
}

// The small helpers are templates only for the profile: `At` numbers the places where a helper is inlined, so that each
// copy can have the branch counts of its own place. It has no other meaning.

// The masks in a local, returned by value, keep the full-width `and` of the original (docs/codegen.md).
template <int At>
static __forceinline int IsLeaf(unsigned char kind)
{
    int mask = (1 << kind) & 0xffe;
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
static __forceinline int LeafBits(unsigned char kind)
{
    return (1 << kind) & 0xffe;
}

static __forceinline int SymbolBits(unsigned char kind)
{
    return (1 << kind) & 6;
}

// Whether the leaf is a symbol whose one definition is known.
template <int At>
static __forceinline bool HasDefinition(Tuple *t)
{
    return SymbolBits(t->kind) && t->sym->definition;
}
template <int At>
static __forceinline bool IsDefinedSymbol(Tuple *t)
{
    return IsSymbol(t) && t->sym->definition;
}

// Whether an address is made of nothing but symbols with known definitions.
template <int At>
static __forceinline bool AddressHasDefinitions(Tuple *t)
{
    return t->kind == 6 && (!t->src || HasDefinition<At * 2 + 2>(t->src)) && (!t->dst || HasDefinition<At * 2 + 3>(t->dst));
}

// The original reads the operand from the tuple again for each of its tests. The assumption (the place of a member is
// never null) makes c2 keep the reads apart.
static __forceinline Tuple *Read(Tuple *&place)
{
    Tuple **p = &place;
    __assume(p != 0);
    return *p;
}

// Compares the instructions that define two operands, of which either can be missing; `same` is the answer when both are.
template <int At>
static __forceinline int CmpDefinitions(Tuple *&a, Tuple *&b, int same)
{
    if (a && b)
        return Tuple::CmpInstrs(a->sym->definition, b->sym->definition);
    if ((Read(a) && !Read(b)) || (!Read(a) && Read(b)))
        return a ? 1 : -1;
    return same;
}

// The same for the pointer to the instruction's own data, which the original also loads again.
static __forceinline InstrInfo *InfoOf(Tuple *t)
{
    __assume(t != 0);
    return t->info;
}

// Whether the pseudo instruction must stay apart from every other one.
static __forceinline bool IsUnique(Tuple *t)
{
    return t->kind == 0x14 && (t->opcode == 0x56d || t->opcode == 0x56f || t->opcode == 0x571 ||
                               (t->opcode > 0x57c && (t->opcode <= 0x57e || t->opcode == 0x586)));
}

// @ 0x100af070 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,70,20,25,26,27,28,40,41,42,43,30,21,22,23,76,77,78,79,80,81,82,31,32,67,29~,83,84,117,123,133,59,33,34,35,36,37,45,46,47,48,49,50,51,60,61,62,63,64,65,66,38,39,68,69~,71,72,73,55,56,57,74,24,86,87,85,134,130,132~,52,53,54,131,75~,58/88,89,90,91,92,93,94,102,95,96,97,98,99,100,101,103,104,105,106,107,108,109,110,111,112,44,113,114,115,116,118,119,120,121,122,128,124,125,126,127,129; speed off; frame align on; prio _b$1 first; cse L30#1 off; cse L30#2 off; counts entry=6990200 bi@1.0=0:0:0 bi@221.0=0:0:0 bi@305.0=0:0:0 fill L3#1=7021224/14071 L5#1=7007182/14042 L7#1=6993168/14014 L9#1=2096678/4896490 L10#1=4710816/185674 L12#1=173746/11928 L17#1=4766081/118481 L27#1=352859/1743819 L28#1=1740331/3488 L30#2=1001405/5158 L30#4=10/5138 L35#1=1662811/72382 L35#2=40304/32078 L37#1=11881/20197 L39#1=6138/32078 L45#1=352153/706 L47#1=352153/0 L50#1=329734/22419 L50#2=45/22374 L50#3=18711/3663 L53#1=337931/10514 L58#2=654/326772 L59#1=326772/0 L61#1=288009/38763 L62#1=38608/0 L64#1=38608/0 L68#1=287588/576 L74#1=683/341235 L76#1=340581/654 L81#1=110178/385873 L81#2=772/385101 L82#1=385101/0 L90#1=220/110730; prio t1325 76; reg t1372 ecx; lines docs/forced/100af070.txt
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
        unsigned char kind = a->kind;
        if (IsLeaf<0>(kind)) {
            if (!LeafBits(b->kind))
                return -1;
            if (SymbolBits(kind) && a->sym->definition && SymbolBits(b->kind) && b->sym->definition) {
                a = a->sym->definition;
                b = b->sym->definition;
                continue;
            }
            if (AddressHasDefinitions<0>(a) && AddressHasDefinitions<1>(b)) {
                int order = CmpMemRefFields(a, b);
                if (!order)
                    order = CmpDefinitions<0>(a->src, b->src, 0);
                if (!order)
                    order = CmpDefinitions<1>(a->dst, b->dst, order);
                return order;
            }
            return CmpLeafs(a, b);
        }
        if (IsLeaf<1>(b->kind))
            return 1;
        if (!tls_0.field_dd38 && IsUnique(a))
            return 1;
        if (a->type.bits != b->type.bits &&
            (IsOpcodeSignSensitive(a->opcode) || !a->type.IsCompatibleWith(b->type)))
            return a->type.bits < b->type.bits ? -1 : 1;
        if (a->opcode == OP_CONVERT && a->type.Size() > a->src->type.Size() &&
            a->src->type != b->src->type)
            return a->src->type < b->src->type ? -1 : 1;

        Tuple *x = a->dst;
        Tuple *y = b->dst;
        while (x && y) {
            if (!tls_0.field_dd38 && (SkipPas(&y) | SkipPas(&x)))
                continue;
            if (IsDefinedSymbol<0>(x) && IsDefinedSymbol<1>(y)) {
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
        if (y)
            return -1;
        if (Read(x))
            return 1;

        x = a->src;
        y = b->src;
        while (x && y) {
            if (!tls_0.field_dd38 && (SkipPas(&y) | SkipPas(&x)))
                continue;
            int order = CmpInstrs(x, y);
            if (order)
                return order;
            x = x->next;
            y = y->next;
        }
        if (y)
            return -1;
        if (Read(x))
            return 1;

        switch (a->kind) {
        case 0xc: case 0xd: case 0xf: case 0x14:
            if (a->opcode == 0x581) {
                if (InfoOf(a)->field_8 != InfoOf(b)->field_8)
                    return InfoOf(a)->field_8 - InfoOf(b)->field_8;
                if (InfoOf(a)->field_c != InfoOf(b)->field_c)
                    return InfoOf(a)->field_c - InfoOf(b)->field_c;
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
