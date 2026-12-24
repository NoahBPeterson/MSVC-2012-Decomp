// SmdResizeWorthIt: is it worth shrinking this instruction to `size` bytes?

struct tagSYM;

// The low 12 bits of a type are its size; the 5 above them the base type.
struct TupleType {
    union {
        unsigned bits;
        struct { unsigned short size : 12; unsigned short rest : 4; };
    };
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

// Tuple::kind
enum { KIND_REG = 1, KIND_CONST = 7 };

class Tuple {
public:
    void *vtable;               // 0x00
    Tuple *next;                // 0x04
    int opcode;                 // 0x08
    unsigned char kind;         // 0x0c
    unsigned char flags;        // 0x0d
    unsigned char field_e;      // 0x0e
    unsigned char condition;    // 0x0f
    TupleType type;             // 0x10
    int field_14;               // 0x14
    Tuple *prev;                // 0x18
    unsigned operandFlags;      // 0x1c
    unsigned short line;        // 0x20
    unsigned short field_22;    // 0x22
    tagSYM *sym;                // 0x24
    int value;                  // 0x28: the low half of a constant
    int field_2c;               // 0x2c
    Tuple *src;                 // 0x30
    Tuple *dst;                 // 0x34
    int field_38;               // 0x38
    unsigned char align;        // 0x3c: of a memory reference, log2 + 1

    static Tuple *FindUse(Tuple *t, Tuple **leaf);
    static int CmpLeafs(Tuple *a, Tuple *b);
};

struct tagSYM {
    char field_0[0x18];
    Tuple *def;                 // 0x18: the only definition of a temporary
    char field_1c[0x14];
    unsigned char align;        // 0x30: log2 + 1, 0 when it is not known
};

struct Options {
    char field_0[0x398];
    unsigned char flags;        // 0x398: 0x40 when 16-bit immediates cost nothing
};
struct ThreadState {
    char field_0[0x848];
    Options *options;           // 0x850
    char field_84c[0xd4b4];
    int favorSpeed;             // 0xdd08
};
extern __declspec(thread) ThreadState tls_8;

int SmdOpcodeIsShift(Tuple *t);

static __forceinline int IsTemp(Tuple *leaf)
{
    int mask = (1 << leaf->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline Tuple *Def(tagSYM *sym)
{
    __assume(sym != 0);
    return sym->def;
}
static __forceinline Tuple *Next(Tuple *t)
{
    __assume(t != 0);
    return t->next;
}
static __forceinline int IsMemory(Tuple *leaf) { return (1 << leaf->kind) & 0x60; }
static __forceinline __int64 Alignment(unsigned char align) { return 1i64 << (unsigned char)(align - 1); }
static __forceinline int IsInteger(Tuple *t) { int mask = (1 << t->type.BaseType()) & 0x1e; if (!mask) return 0; return mask; }
static __forceinline int CheapImmediates() { return tls_8.options->flags & 0x40; }

// The instruction that makes a 16-bit value for this operand: a widening of one, or a 16-bit move.
static __forceinline Tuple *NarrowDef(Tuple *leaf)
{
    if (IsTemp(leaf) && Def(leaf->sym)) {
        Tuple *def = Def(leaf->sym);
        if (def->opcode == 0x514 && IsInteger(def->src) && def->src->type.size == 2)
            return def;
        if (def->type.size == 2 && def->opcode == 0x510)
            return def;
    }
    return 0;
}

// @ 0x10142330 open 90% other: x
int SmdResizeWorthIt(Tuple *t, int size)
{
    Tuple *leaf;
    switch (t->type.size) {
    case 2:
    case 4:
    case 8:
        if (size < 4 && t->dst && t->dst->type.size >= 1 && IsTemp(t->dst) && Def(t->dst->sym)) {
            Tuple *use = Tuple::FindUse(t, &leaf);
            if (use) {
                // The count of a shift does not have to be as wide.
                if ((use->opcode != 0x537 && use->opcode != 0x530 && !SmdOpcodeIsShift(use))
                    || leaf != use->src->next) {
                    if (size < leaf->type.size)
                        return 0;
                }
            }
        }
    }
    switch (t->type.size) {
    case 1:
        return 0;
    case 2:
        return size <= 2;
    case 4:
        switch (t->opcode) {
        case 0x13b:
        case 0x510: {
            Tuple *src = t->src;
            unsigned char kind = src->kind;
            if (kind == KIND_CONST && src->value != 0) {
                if (CheapImmediates())
                    return 1;
                return size != 2;
            }
            if (((1 << kind) & 0x60) && Alignment(src->align) < 4)
                return 1;
            if (kind == KIND_REG && src->sym->align && Alignment(src->sym->align) < 4)
                return 1;
            return 0;
        }
        case 0x531:
            if (size == 2) {
                if (tls_8.favorSpeed)
                    return 0;
                if (Next(t->src)->kind != KIND_CONST)
                    return 0;
                int value = Next(t->src)->value;
                if ((char)value == value)
                    return 0;
                return (tls_8.options->flags >> 6) & 1;
            }
            if (size == 1) {
                Tuple *dst = t->dst;
                if (!IsTemp(dst) || !Def(dst->sym))
                    return 0;
                Tuple *use = Tuple::FindUse(t, &leaf);
                if (use->opcode != 0x53d)
                    return 0;
                Tuple *src = use->src;
                if (Next(src)->kind != KIND_CONST)
                    return 0;
                if (Next(src)->value == 0)
                    return 1;
                if (Next(src)->value < 0 || (Next(src)->value & (Next(src)->value - 1)))
                    return 0;
                if (Tuple::CmpLeafs(t->src->next, Next(src)))
                    return 1;
            }
            return 0;
        case 0x32:
        case 0x53d:
            if (size == 1)
                return 1;
            if (size == 2) {
                Tuple *src = t->src;
                Tuple *def = NarrowDef(src);
                if (!def)
                    def = NarrowDef(src->next);
                if (def) {
                    if (CheapImmediates())
                        return 1;
                    if (def->src->kind != KIND_CONST)
                        return 1;
                    int value = def->src->value;
                    return (char)value == value;
                }
            }
            return 0;
        }
        return 0;
    case 8:
        if (size == 4 || size == 2) {
            Tuple *opr;
            switch (t->opcode) {
            case 0x13b:
            case 0x510:
                opr = t->src;
                break;
            case 0x52c:
            case 0x52d:
            case 0x52e:
            case 0x531:
            case 0x532:
            case 0x533:
                opr = t->src->next;
                break;
            default:
                return 0;
            }
            if (IsMemory(opr))
                return Alignment(opr->align) < 8 || size == 4;
            if (opr->kind == KIND_REG && opr->sym->align && Alignment(opr->sym->align) < 8)
                return 1;
            return 0;
        }
        return 1;
    }
    return 0;
}
