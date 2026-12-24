// build: ltcg
// Turns a bit-field access on top of the reader's stack back into the address it reads.
struct tagSYMBOL {
    char field_0[0x42];
    unsigned char : 1;
    unsigned char alignCode : 4;
};
struct tagSYMTAB;
enum tagMEMPOOL { MEMPOOL_0 };
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    unsigned BaseType() const { return bits >> 12 & 0x1f; }
};
class Tuple;
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;
    unsigned char kind;
    char field_9[0x18 - 9];
    Tuple *definition;
    char field_1c[0x30 - 0x1c];
    unsigned char align;
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned long opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    int operandFlags;
    int field_20;
    tagSYM *sym;
    tagSYM *reg;
    int field_2c;
    Tuple *src;
    Tuple *dst;
    int offset;
    unsigned char align;
    static void Free(Tuple *);
    static void Unlink(Tuple *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static void ChangeToAddress(Tuple *);
    static void InsertListAfter(Tuple *, Tuple *);
    static void InsertListAfter(Tuple *, Tuple *, Tuple *);
    static Tuple *MakeUserVar(tagSYMBOL *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeMbUnary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
};
struct tagTUPSTACK {
    tagTUPSTACK *next;
    Tuple *list;
    Tuple *tail;
};
struct tagFUNC {
    char field_0[0x18];
    tagSYMTAB *symtab;
};
struct ReaderState {                                // names count from the start of the thread's block
    char field_0[0xdca0 - 8];
    TupleType pointerType;
    char field_dca4[0xdcd0 - 0xdca4];
    tagFUNC *function;
    char field_dcd4[0x108c4 - 0xdcd4];
    long size;
};
struct ThreadState {
    char field_0[8];
    ReaderState state;
};
__declspec(thread) ThreadState tls_0;
extern TupleType g_103ea4cc, g_103ea4bc;
__declspec(noreturn) void assert(const unsigned short *, int);
Tuple *RdrTopStackDst(tagTUPSTACK *, int, TupleType);
tagSYMBOL *newnametab(tagSYMTAB *, unsigned int, long, unsigned short, tagMEMPOOL, int, unsigned long, unsigned char);
void SymPromoteTmpvarInSymtab(tagSYM *, tagSYMTAB *);
#define READER_C (const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\reader.c"

static __forceinline ReaderState *State()
{
    ReaderState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}
static __forceinline int IsMemory(Tuple *t)
{
    int mask = 1 << t->kind & 6;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline Tuple *DefinitionOf(tagSYM *sym) { __assume(sym != 0); return sym->definition; }

// The real body (0x100b8a80): it leaves ecx alone, and RdrUnextract passes the same tuple on to Free.
__declspec(noinline) void Tuple::Unlink(Tuple *t)
{
    Tuple *next = t->next;
    Tuple *prev = t->prev;
    if (next) {
        next->prev = prev;
        t->next = 0;
    }
    if (prev) {
        prev->next = next;
        t->prev = 0;
    }
}

// @ 0x10177c20 forced 0,1,2,28,29,30,31,32,34,35,37,3,4,5,6,7,8,9,12,13,18,19,22,23,25,26,27,16,24/10,11,14,36,15,17,20,21,33; spill k0; reg t543 cl
Tuple *RdrUnextract(tagTUPSTACK *stack, unsigned char *align, unsigned char *symbolAlign)
{
    Tuple *t = RdrTopStackDst(stack, 0, g_103ea4cc);
    switch (t->kind) {
    case 1: case 2: {
        if (t->kind == 1 && t->reg && t->sym->kind == 3 && DefinitionOf(t->sym)) {
            if (t->type.BaseType() == 6 || t->type.BaseType() == 7) {
                Tuple *var = Tuple::MakeUserVar(newnametab(tls_0.state.function->symtab, 6, tls_0.state.size, 1, MEMPOOL_0, 4, 0, 0));
                stack->tail = Tuple::MakeMbUnary(0x525, t->type, var, t, Tuple::MakeIntConst(g_103ea4bc, t->type.Size()),
                                                 Tuple::InsertListAfter, stack->tail);
                t = var;
            } else {
                Tuple *def = DefinitionOf(t->sym);
                if (def->opcode != 0x510 && def->opcode != 0x514 && def->opcode != 0x511)
                    assert(READER_C, 0x17d9);
                if (t->type.bits != def->dst->type.bits)
                    assert(READER_C, 0x17da);
                Tuple::Free(t);
                t = Tuple::Copy(def->src, MEMPOOL_0);
                stack->tail = def->prev;
                Tuple::Unlink(def);
                Tuple::Free(def);
                Tuple::InsertListAfter(stack->tail, t, 0);
                stack->tail = t;
                return RdrUnextract(stack, align, symbolAlign);
            }
        } else if (IsMemory(t) && t->sym->kind == 3 && !t->sym->definition)
            SymPromoteTmpvarInSymtab(t->sym, State()->function->symtab);
        if (t->operandFlags & 0x40)
            t = Tuple::Copy(t, MEMPOOL_0);
        Tuple::ChangeToAddress(t);
        unsigned char code = t->sym->align;
        *align = code;
        if (t->sym->symbol)
            code = t->sym->symbol->alignCode + 1;
        *symbolAlign = code;
        t->type = tls_0.state.pointerType;
        break;
    }
    case 6: {
        Tuple *address;
        if (t->src) {
            address = Tuple::Copy(t->src, MEMPOOL_0);
            *align = t->align;
            if (!(t->operandFlags & 0x40))
                Tuple::Free(t);
            address->operandFlags &= ~0x80;
        } else {
            int offset = t->offset;
            address = Tuple::MakeIntConst(State()->pointerType, offset);
            *align = t->align;
            Tuple::Free(t);
        }
        *symbolAlign = *align;
        t = address;
        break;
    }
    default:
        assert(READER_C, 0x180b);
    }
    Tuple::InsertListAfter(stack->tail, t, 0);
    stack->tail = t;
    return t;
}
