// build: ltcg
// SmdResizeWorthIt: is it worth shrinking this instruction to `size` bytes?

extern "C" void _ReadBarrier();
#pragma intrinsic(_ReadBarrier)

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
    unsigned long opcode;                 // 0x08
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
struct CompilerState {
    char field_0[0x848];
    Options *options;           // 0x850 of the thread's block
};
struct ThreadState {
    char field_0[8];
    CompilerState state;        // 0x8
    char field_854[0xd4b4];
    int favorSpeed;             // 0xdd08
};
__declspec(thread) ThreadState tls_0;

// The body of isshift.cpp: SmdResizeWorthIt relies on the registers that it leaves alone.
__declspec(noinline) int SmdOpcodeIsShift(Tuple *t)
{
    switch (t->opcode) {
    case 0x21a:
    case 0x288:
    case 0x28a:
        return 1;
    }
    return 0;
}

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
static __forceinline unsigned char Kind(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}
static __forceinline int Value(Tuple *t)
{
    int value = t->value;
    __assume(t != 0);
    return value;
}
static __forceinline int IsMemory(Tuple *leaf) { return (1 << leaf->kind) & 0x60; }
static __forceinline __int64 Alignment(unsigned char align) { return 1i64 << (unsigned char)(align - 1); }
static __forceinline int IsInteger(Tuple *t) { int mask = (1 << t->type.BaseType()) & 0x1e; if (!mask) return 0; return mask; }
static __forceinline int CheapImmediates()
{
    CompilerState *state = &tls_0.state;
    __assume(state != 0);
    return state->options->flags & 0x40;
}

// Does this instruction make a 16-bit value: a widening of one, or a 16-bit move?
static __forceinline int IsNarrow(Tuple *def)
{
    if (def->opcode == 0x514 && IsInteger(def->src) && def->src->type.size == 2)
        return 1;
    if (def->type.size == 2 && def->opcode == 0x510)
        return 1;
    return 0;
}

// @ 0x10142330 forced 0,1,3,4,5,6,7,8,9,10,11,13,14,16,2,17,18,19,20,44,45,46,65,70,75,76,77,78,79,80,107,108,47,48,49,81,37,68,15,106,50,55,56,57,58,59,60,61,62,63,64,21,22,24,30,31,38,39,40,41,42,43,82,83,84,85,89,90~,92,94,71,72,73,74,12,25,26,27,28,29,32,33,34,35,36~,23,51,86,87,88,103,104,105,93/52,53,54,66,67,69,91~,95,96,97,98,99,100,101,102; reg _t$1 edi; reg _size$1 esi; reg s1366 eax; reg s1369 eax
int SmdResizeWorthIt(Tuple *t, int size)
{
    switch (t->type.size) {
    case 2:
    case 4:
    case 8:
        if (size < 4 && t->dst && t->dst->type.size >= 1 && IsTemp(t->dst) && Def(t->dst->sym)) {
            Tuple *leaf;
            Tuple *use = Tuple::FindUse(t, &leaf);
            if (use) {
                Tuple *read = leaf;
                // The count of a shift does not have to be as wide.
                int isCount = (use->opcode == 0x537 || use->opcode == 0x530 || SmdOpcodeIsShift(use)) && read == use->src->next;
                if (!isCount && size < read->type.size)
                    return 0;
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
            // A copy.
            Tuple *src = t->src;
            if (Kind(t->src) == KIND_CONST && src->value != 0) {
                if (tls_0.state.options->flags & 0x40)
                    return 1;
                return size != 2;
            }
            unsigned char kind = Kind(t->src);     // read again, not kept: the original copies it
            if (((1 << kind) & 0x60) && Alignment(src->align) < 4)
                return 1;
            if (kind == KIND_REG && src->sym->align && Alignment(src->sym->align) < 4)
                return 1;
            return 0;
        }
        case 0x531:
            if (size == 2) {
                if (tls_0.favorSpeed)
                    return 0;
                if (Kind(Next(t->src)) != KIND_CONST)
                    return 0;
                if ((char)Value(Next(t->src)) == Value(Next(t->src)))       // read twice: the second is a copy
                    return 0;
                return (tls_0.state.options->flags >> 6) & 1;
            }
            if (size == 1) {
                Tuple *dst = t->dst;
                if (!IsTemp(dst) || !Def(dst->sym))
                    return 0;
                Tuple *leaf;
                Tuple *use = Tuple::FindUse(t, &leaf);
                if (use->opcode != 0x53d)
                    return 0;
                if (Kind(Next(use->src)) != KIND_CONST)
                    return 0;
                if (Value(Next(use->src)) == 0)
                    return 1;
                if (Value(Next(use->src)) <= 0 || ((Value(Next(use->src)) - 1) & Next(use->src)->value))
                    return 0;
                if (Tuple::CmpLeafs(t->src->next, Next(use->src)))
                    return 1;
                _ReadBarrier();            // no code: keeps the way out apart, so that the branch goes to `return 1`
            }
            return 0;
        case 0x32:
        case 0x53d:
            if (size == 1)
                return 1;
            if (size == 2) {
                Tuple *src = t->src;
                Tuple *def;
                if ((IsTemp(src) && Def(src->sym) && IsNarrow(def = Def(src->sym)))
                    || (IsTemp(src->next) && Def(src->next->sym) && IsNarrow(def = Def(src->next->sym)))) {
                    if (CheapImmediates())
                        return 1;
                    if (def->src->kind != KIND_CONST)
                        return 1;
                    int value = def->src->value;
                    if ((char)value == value)
                        return 1;
                }
            }
            return 0;
        }
        return 0;
    case 8:
        if (size == 4 || size == 2) {
            Tuple *opr;
            if (t->opcode == 0x510) {
                opr = t->src;
            } else {
                switch (t->opcode) {
                case 0x13b:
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
            }
            if (IsMemory(opr)) {
                if (Alignment(opr->align) < 8)
                    return 1;
                if (size == 4)
                    return 1;
            } else if (opr->kind == KIND_REG && opr->sym->align && Alignment(opr->sym->align) < 8) {
                return 1;
            }
            return 0;
        }
        return 1;
    }
    return 0;
}
