// Lowers the string intrinsics, the memory comparison and va_start.
struct tagFUNC;
struct tagSYM;
class Tuple;
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};

// Tuple::kind
enum { KIND_REG = 2, KIND_VAR = 3, KIND_ADDRESS = 6, KIND_CONST = 7, KIND_ENTRY = 0x17 };
typedef void (*Insertion)(Tuple *, Tuple *);

class Tuple {
public:
    void *vtable;
    Tuple *next;                                   // 0x04
    int opcode;
    unsigned char kind;                            // 0x0c
    char field_d[3];
    TupleType type;                                // 0x10
    char field_14[8];
    Tuple *first;                                  // 0x1c
    char field_20[4];
    tagSYM *sym;                                   // 0x24
    char field_28[4];
    Tuple *parameters;                             // 0x2c
    Tuple *src;                                    // 0x30
    Tuple *dst;                                    // 0x34
    char field_38[0x10];
    unsigned short intrinNum;                      // 0x48

    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *ChangeToSym(Tuple *);
    static Tuple *MakeDataAddr(unsigned long, tagSYM *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, Insertion, Tuple *where);
    static void Remove(Tuple *, int);
    static Tuple *ReplaceSrc(Tuple *, Tuple *old, Tuple *replacement);
};

struct SymbolInfo {
    char field_0[0x10];
    int field_10;
};
struct tagSYM {
    char field_0[0xc];
    SymbolInfo *info;                              // 0x0c
    char field_10[8];
    Tuple *definition;                             // 0x18
};
struct FunctionTuples {
    struct { char field_0[0x1c]; Tuple *first; } *body;
};
struct tagFUNC {
    char field_0[8];
    FunctionTuples *tuples;                        // 0x08
};

// The thread's state from its byte 8 on.
struct ThreadState {
    char field_0[0x123ec];
    int expandStrings;                             // 0x123f4 of the thread's block
};
extern __declspec(thread) ThreadState tls_8;
extern TupleType g_103fa5bc, g_103fa5cc;

Tuple *MscCompare(tagFUNC *, Tuple *);
Tuple *MscStringCat(tagFUNC *, Tuple *);
Tuple *MscStringCopy(tagFUNC *, Tuple *, int isWide);
Tuple *MscStringLen(tagFUNC *, Tuple *);
Tuple *MscStringSet(tagFUNC *, Tuple *, int isWide);
void SymSetSyDef(tagSYM *, Tuple *);
Tuple *SzoRetypeLeaf(Tuple *, TupleType, int);
void __cdecl error(int, ...);
__declspec(noreturn) void __cdecl fatal(int, ...);

static __forceinline int ExpandStrings()
{
    ThreadState *state = &tls_8;
    __assume(state != 0);
    return state->expandStrings;
}

// Whether the operand names a symbol: a register or a variable. The mask stays a value, not a test.
static __forceinline int HasSymbol(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// The result is no longer defined by this one instruction.
static __forceinline void ForgetDefinition(Tuple *dst)
{
    if (HasSymbol(dst) && dst->sym->definition) {
        if (dst->sym->info->field_10 == 0)
            dst->sym->definition = 0;
        else
            SymSetSyDef(dst->sym, 0);
        Tuple::ChangeToSym(dst);
    }
}

// @ 0x1016c6f0 open 86%
Tuple *CgiIntrin(tagFUNC *func, Tuple *instr)
{
    switch (instr->intrinNum) {
    case 0xa3:
        ForgetDefinition(instr->dst);
        return MscStringSet(func, instr, 0);
    case 0x34b:
        ForgetDefinition(instr->dst);
        return MscStringSet(func, instr, 1);
    case 0xa4:
        ForgetDefinition(instr->dst);
        return MscStringCopy(func, instr, 0);
    case 0x34c:
        ForgetDefinition(instr->dst);
        return MscStringCopy(func, instr, 1);
    case 0xa7:
    case 0x34f:
        if (!ExpandStrings())
            break;
        ForgetDefinition(instr->dst);
        return MscStringLen(func, instr);
    case 0xa6:
    case 0x34e:
        if (!ExpandStrings())
            break;
        ForgetDefinition(instr->dst);
        return MscStringCat(func, instr);
    case 0xa5:
    case 0xaa:
    case 0x34d:
        if (!ExpandStrings())
            break;
        ForgetDefinition(instr->dst);
        return MscCompare(func, instr);
    case 0xa8:
        SzoRetypeLeaf(instr->dst, g_103fa5cc, 0);
        instr->type = g_103fa5cc;
        break;
    case 0xdd: {
        if (instr->src->next == 0) {
            error(0x294, L"_va_start", 1);
            fatal(1, L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\cgintrin.c", 0x17f5);
        }
        Tuple *definition = instr->src->next->sym->definition;
        Tuple *last = definition->src;
        if (last->kind == KIND_CONST) {
            // No parameter was named: the last one of the function.
            Tuple *entry = func->tuples->body->first;
            while (entry->kind != KIND_ENTRY)
                entry = entry->next;
            Tuple *parameter = entry->parameters;
            while (parameter->next)
                parameter = parameter->next;
            Tuple *address = Tuple::MakeTmpUnary(0x50d, g_103fa5bc, Tuple::MakeDataAddr(0x4fc, parameter->sym),
                                                 Tuple::InsertBefore, definition);
            Tuple::AppendSrc(instr, address->dst);
            break;
        }
        while (HasSymbol(last) && last->sym->definition) {
            Tuple *copy = last->sym->definition;
            last = Tuple::ReplaceSrc(definition, last, copy->src);
            Tuple::Remove(copy, 0);
        }
        if (last->kind == KIND_ADDRESS)
            break;
        Tuple *address;
        if (last->kind == KIND_VAR)
            address = Tuple::MakeTmpUnary(0x50d, g_103fa5bc, last, Tuple::InsertBefore, definition);
        else if (last->kind == KIND_REG)
            address = Tuple::MakeTmpUnary(0x50d, g_103fa5bc, Tuple::MakeDataAddr(0x4fc, last->sym),
                                          Tuple::InsertBefore, definition);
        else
            break;
        Tuple::Remove(definition, 0);
        Tuple::ReplaceSrc(instr, instr->src->next, address->dst);
        break;
    }
    }
    return instr;
}
