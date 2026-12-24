// Lowering: deciding whether a call's return can become a jump.
struct tagBLOCK;
struct tagPAS;
struct Register { char field_0[0x20]; int number; };
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    Register *whole;                // 0x0c: the full register that this one is a part of
    char field_10[0x20 - 0x10];
    int number;                     // 0x20: of a register
    char field_24[0x38 - 0x24];
    tagPAS *members;                // 0x38: of a set of symbols
};
// A list of the symbols that a memory reference may touch. A symbol of kind 0xc is itself such a list.
struct tagPAS {
    tagPAS *next;
    tagSYM *sym;
};

class TupleType {
public:
    unsigned bits;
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
    union { tagSYM *sym; unsigned pas; };
    tagSYM *reg;
    int field_2c;
    Tuple *src;
    Tuple *dst;
    int field_38;
    Tuple *field_3c;
    int field_40;
    int field_44;
    unsigned argumentBytes;         // 0x48: of a call
    int field_4c;
    int field_50;
    int field_54;

    static Tuple *FindNext(Tuple *, unsigned char);
    static tagSYM *GetParameter(Tuple *, int);
    static Tuple *MakeSymSimple(tagSYM *);
    static void Free(Tuple *);
};

struct FuncOpts {
    char pad_0[0x394];
    unsigned flags394;
    unsigned flags398;
};

struct TlsState {
    char pad_0[0x850];
    FuncOpts *opts;
    char pad_854[0xdcf4 - 0x854];
    int field_dcf4;
    char pad_dcf8[0x1073c - 0xdcf8];
    int field_1073c;
    char pad_10740[0x123f4 - 0x10740];
    int field_123f4;
};
extern __declspec(thread) TlsState tls_0;

struct FunctionSymbol { char field_0[0x20]; unsigned char flags20; };
struct FunctionBody { struct Entry { char field_0[0x1c]; Tuple *first; } *entry; };

struct tagFUNC {
    FunctionSymbol *symbol;
    char field_4[4];
    FunctionBody *body;             // 0x08
    char field_c[0x5c - 0xc];
    unsigned char flags5c;
    char field_5d[0x8c - 0x5d];
    int parameterSlots;             // 0x8c: of eight bytes
    char field_90[0xe4 - 0x90];
    int flagsE4;
    int flagsE8;
};

extern int FWvmSafe;
extern const unsigned long RegAttrib[];

tagSYM *MscGetCorrespondingXMMRegister(tagSYM *, int);
tagPAS *ItfGetPas(unsigned);
int MscParamIsDead(Tuple *, int);
Tuple *ItfUseInRange(Tuple *, Tuple *, Tuple *);
template <int Pool, class T> T *AllocateArray(unsigned count);

// Whether a memory reference may touch a local, a parameter or a symbol of another kind that lives on the stack.
static __forceinline int TouchesStack(Tuple *leaf)
{
    tagPAS *outer = 0;
    tagPAS *pas = ItfGetPas(leaf->pas);
    while (pas) {
        tagSYM *sym = pas->sym;
        if (sym->kind == 0xc) {
            outer = pas;
            pas = sym->members;
            if (!pas) {
                pas = outer->next;
                continue;
            }
            sym = pas->sym;
        }
        if (sym->kind == 4 || sym->kind == 5 || sym->kind == 3 || sym->kind == 6)
            return 1;
        pas = pas->next;
        if (!pas && outer) {
            pas = outer->next;
            outer = 0;
        }
    }
    return 0;
}

static __forceinline int IsBarrier(Tuple *t)
{
    return t->opcode == 0x595 || t->opcode == 0x590 || t->kind == 0x11 || t->kind == 0xe;
}

// Whether the call can take the place of the function's return: nothing of the frame is used after it, and the code
// behind it only moves the result and leaves. Then `last` is the instruction after those moves, and `stores` holds
// for each argument on the stack the instruction that stores it.
// @ 0x1016cfe0 open 91%
int LoCheckCallRetToJmp(Tuple *instr, tagFUNC *func, Tuple *call, Tuple **last, Tuple ***stores)
{
    TlsState *tls = &tls_0;
    if (!tls->field_dcf4)
        return 0;
    if (FWvmSafe)
        return 0;
    FuncOpts *opts = tls->opts;
    if (opts->flags394 & 0x4000000)
        return 0;
    if (func->flagsE4 & 0x1800)
        return 0;
    if (func->flagsE8 & 0x100)
        return 0;
    if (func->flags5c & 1)
        return 0;
    if (opts->flags394 & 0x100000)
        return 0;
    if (tls->field_1073c == 1)
        return 0;
    if (tls->field_123f4)
        return 0;
    if (opts->flags398 & 0x400)
        return 0;
    if (opts->flags398 & 0x1000)
        return 0;

    int offset = 0x20;
    if (call->argumentBytes > (unsigned)offset) {
        if (func->symbol->flags20 & 0x40)
            return 0;
        if ((int)call->argumentBytes > func->parameterSlots * 8)
            return 0;
        if (stores)
            *stores = AllocateArray<8, Tuple *>(call->argumentBytes >> 3);
        Tuple *start;
        for (start = call->prev; start; start = start->prev)
            if (IsBarrier(start))
                break;
        Tuple *entry = Tuple::FindNext(func->body->entry->first, 0x17);
        for (offset = 0x20; offset < (int)call->argumentBytes; offset += 8) {
            int slot = offset / 8;
            if (MscParamIsDead(call, slot + 1))
                continue;
            for (Tuple *t = call; ; t = t->prev) {
                if (t == start->prev)
                    return 0;
                if (t->opcode != 0x13b && t->opcode != 0x154 && t->opcode != 0x159)
                    continue;
                Tuple *dst = t->dst;
                if (dst->kind == 6 && dst->opcode == 0x4fe && dst->src->reg->whole->number == 5
                        && dst->field_38 == offset) {
                    Tuple *parameter = Tuple::MakeSymSimple(Tuple::GetParameter(entry, slot + 1));
                    bool used = ItfUseInRange(t, call, parameter) != 0;
                    Tuple::Free(parameter);
                    if (used)
                        return 0;
                    if (stores)
                        (*stores)[slot] = t;
                    break;
                }
            }
        }
    }

    Tuple *leaf;
    for (leaf = call->dst; leaf; leaf = leaf->next)
        if (leaf->kind == 0xb && TouchesStack(leaf))
            return 0;
    Tuple *arguments = call->src;
    for (leaf = arguments; leaf; leaf = leaf->next)
        if (leaf->kind == 0xb && TouchesStack(leaf))
            return 0;

    int saves = 0;
    int restores = 0;
    Tuple *t;
    for (t = instr->next; t; t = t->next) {
        if (t->kind == 0xf)
            break;
        if (t->kind == 0x1a)
            return 0;
        if (!(t->flags & 1))
            continue;
        Tuple *dst = t->dst;
        if (!dst)
            continue;
        if (dst->kind != 1)
            return 0;
        tagSYM *reg = dst->reg;
        int number = reg->whole->number;
        if (number == 0xc && t->opcode == 0x114 && t->src->kind == 5 && t->src->src && t->src->src->kind == 1
                && t->src->src->reg->number == 5) {
            if (restores)
                return 0;
            restores++;
            continue;
        }
        if (number == 5 && t->opcode == 0x13b && t->src->kind == 1 && t->src->reg->number == 0xc) {
            if (saves)
                return 0;
            saves++;
            continue;
        }
        if (!(RegAttrib[MscGetCorrespondingXMMRegister(reg, 0)->number] & 1) && number != 5)
            return 0;
    }
    if (saves != restores)
        return 0;
    if (restores) {
        for (leaf = arguments; leaf; leaf = leaf->next)
            if (leaf->kind == 1 && leaf->reg->number == 0xc)
                return 0;
    }
    if (!t)
        return 0;
    if (last)
        *last = t;
    return 1;
}
