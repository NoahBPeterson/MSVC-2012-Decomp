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

extern __declspec(thread) FuncOpts *tls_850;
extern __declspec(thread) int tls_dcf4, tls_1073c, tls_123f4;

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

// Accessors with an assertion: the compiler reads the field again at each use.
static __forceinline Tuple *SrcOf(Tuple *t) { __assume(t != 0); return t->src; }
static __forceinline tagSYM *RegOf(Tuple *t) { __assume(t != 0); return t->reg; }
static __forceinline unsigned char KindOf(Tuple *t) { unsigned char kind = t->kind; __assume(t != 0); return kind; }

class ValidateNoWorkerWrite;
template <class T, class Validate> class AccessControlled {
public:
    T value;
};
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern const unsigned long RegAttrib[];

tagSYM *MscGetCorrespondingXMMRegister(tagSYM *, int);
tagPAS *ItfGetPas(unsigned);
int MscParamIsDead(Tuple *, int);
Tuple *ItfUseInRange(Tuple *, Tuple *, Tuple *);
template <int Pool, class T> T *AllocateArray(unsigned count);

// Whether a memory reference may touch a local, a parameter or a symbol of another kind that lives on the stack.
static __forceinline int TouchesStack(Tuple *leaf)
{
    tagPAS *pas = ItfGetPas(leaf->pas);
    tagPAS *outer = 0;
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

static __forceinline unsigned Flags394(FuncOpts *opts) { __assume(opts != 0); return opts->flags394; }
static __forceinline unsigned Flags398(FuncOpts *opts) { __assume(opts != 0); return opts->flags398; }

static __forceinline int IsBarrier(Tuple *t)
{
    return t->opcode == 0x595 || t->opcode == 0x590 || t->kind == 0x11 || t->kind == 0xe;
}

// Whether the call can take the place of the function's return: nothing of the frame is used after it, and the code
// behind it only moves the result and leaves. Then `last` is the instruction after those moves, and `stores` holds
// for each argument on the stack the instruction that stores it.
// @ 0x1016cfe0 forced 0,111,112,1,2,3,4,5,6,7,8,9,10,11,41,42,43,58,59,60,61,76,77,78,79,80,81,82,83,91,92,97,98,99,100,101,102,107,108,109,110,44,56,57,45,49,50,51,52,53,54,55,46,48,62,74,75,63,67,68,69,70,71,72,73,64,66,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,31,32,33,34,36,37,38,39,84,85,86,87,88,89,90,93,94,95,96,103,104,105,106,65,29,30,35,40,47; counts entry=0 bi@97.0=0:0:0 bi@109.0=0:0:0 bi@169.0=0:0:0 bi@185.0=0:0:0 bi@313.0=0:0:0 fill; speed off; spill k1; reg t1023 esi; reg _dst$1 edx; reg s1177 edx; reg t1010 edx
int LoCheckCallRetToJmp(Tuple *instr, tagFUNC *func, Tuple *call, Tuple **last, Tuple ***stores)
{
    if (!tls_dcf4)
        return 0;
    if (FWvmSafe.value)
        return 0;
    if (Flags394(tls_850) & 0x4000000)
        return 0;
    if (func->flagsE4 & 0x1800)
        return 0;
    if (func->flagsE8 & 0x100)
        return 0;
    if (func->flags5c & 1)
        return 0;
    if (Flags394(tls_850) & 0x100000)
        return 0;
    if (tls_1073c == 1)
        return 0;
    if (tls_123f4)
        return 0;
    if (Flags398(tls_850) & 0x400)
        return 0;
    if (Flags398(tls_850) & 0x1000)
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
        int size = 8;
        for (offset = 0x20; offset < (int)call->argumentBytes; offset += size) {
            int slot = offset / size;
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
        if (KindOf(leaf) == 0xb && TouchesStack(leaf))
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
        if (number == 0xc && t->opcode == 0x114 && t->src->kind == 5 && SrcOf(t->src) && KindOf(SrcOf(t->src)) == 1
                && SrcOf(t->src)->reg->number == 5) {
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
        if (RegAttrib[MscGetCorrespondingXMMRegister(reg, 0)->number] & 1)
            continue;
        if (number != 5)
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
