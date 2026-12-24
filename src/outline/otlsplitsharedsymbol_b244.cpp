// build: ltcg /EHs-c-
// Passes a variable that both functions use to the outlined one, by value or by address.
struct tagFUNC;
struct tagSYMBOL;
struct tagSYMTAB;
struct tagBESYMTAB;
struct tagSYMLIST;
struct tagMOD;
struct tagRICHTYPE;
struct hashtab;
enum tagMEMPOOL { POOL_0 };
struct tagCORSIG { int size; unsigned char data[1]; };

class TupleType {
public:
    union { unsigned bits; unsigned short size : 12; };
    unsigned BaseType() const { return bits >> 12 & 0x1f; }
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    static bool EquivType(const TupleType &a, const TupleType &b);
};

struct tagSYM {
    TupleType type;                     // +0
    tagSYMBOL *symbol;                  // +4
    unsigned char kind;                 // +8
    unsigned char field_9;
    unsigned char field_a;              // +0xa: bit 6 for a pointer into the managed heap
    unsigned char field_b;
    tagSYM *owner;                      // +0xc
    tagSYM *next;                       // +0x10
    char field_14[0x10];
    unsigned size;                      // +0x24
    char field_28[0x11];
    unsigned char field_39, field_3a, field_3b, field_3c;
    char field_3d[3];
    tagSYM *copy;                       // +0x40
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind, flags, field_e, condition;
    TupleType type;                     // +0x10
    int field_14;
    Tuple *prev;
    unsigned operandFlags;              // +0x1c
    unsigned short line, field_22;
    tagSYM *sym;                        // +0x24
    int field_28;
    Tuple *parameters;                  // +0x2c
    Tuple *src;
    Tuple *dst;                         // +0x34

    static Tuple *FindNext(Tuple *, unsigned char);
    static Tuple *MakeSymSimple(tagSYM *);
    static Tuple *MakeDataAddr(unsigned long, tagSYM *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *UseLeaf(Tuple *);
    static Tuple *InsertSrc1(Tuple *, Tuple *);
    static Tuple *InsertAfterLeaf(Tuple *, Tuple *, Tuple *);
};

#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0;
    char *name;                         // +4
    tagMOD *module;                     // +8
    char field_c[0x10];
    int size;                           // +0x1c
    unsigned flags;                     // +0x20
    char field_24[8];
    unsigned long typeIndex;            // +0x2c
    tagRICHTYPE *type;                  // +0x30
    char field_34;
    char field_35;                      // +0x35
    char field_36[5];
    unsigned storage : 5;               // +0x3b
    unsigned field_3b_5 : 27;
    unsigned char field_3f;             // +0x3f
    unsigned char field_40 : 4;         // +0x40
    unsigned char alignmentLog2 : 4;
    char field_41;
    unsigned char field_42_0 : 5;       // +0x42
    unsigned char addressTaken : 1;
    unsigned char field_42_6 : 2;
    char field_43[0x12];
    tagCORSIG *corsig;                  // +0x55
    char field_59[9];
    unsigned short parameterCount;      // +0x62
};
#pragma pack(pop)

struct DebugScope { int level; tagSYMLIST *symbols; DebugScope *prev; DebugScope *next; };
struct FlowBlock { char field_0[0x1c]; Tuple *first; };
struct FlowGraph { FlowBlock *head; };
struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    FlowGraph *graph;                   // +8
    char field_c[0xc];
    tagSYMTAB *symbols;                 // +0x18
    char field_1c[0xc];
    DebugScope *scopes;                 // +0x28
    char field_2c[0xbc];
    unsigned moreFlags;                 // +0xe8
};

struct tagMOD { char field_0[0x39c]; hashtab *addressTypes; };
struct ThreadState {
    char field_0[0x850];
    tagMOD *module;                     // +0x850
    char field_854[0xdca0 - 0x854];
    TupleType pointerType;              // +0xdca0
    char field_dca4[0xc];
    int field_dcb0;                     // +0xdcb0
    char field_dcb4[8];
    int line;                           // +0xdcbc
    char field_dcc0[0x11534 - 0xdcc0];
    tagBESYMTAB *symbolTable;           // +0x11534
    char field_11538[0x1157c - 0x11538];
    Tuple *argumentCasts;               // +0x1157c
    char field_11580[0x123f4 - 0x11580];
    int managed;                        // +0x123f4
};
// Defined here so that this file's own link puts it at 0 of the thread's block, as in the original.
__declspec(thread) ThreadState tls_0;

namespace TypeSystem { tagRICHTYPE *GetType(tagMOD *, unsigned); }
char *getmem(unsigned pool, unsigned size);
char *pstrdup(const char *, tagMEMPOOL);
unsigned long get_hashtab(hashtab *, unsigned long, int *);
tagSYMBOL *newnametab(tagSYMTAB *, unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long, unsigned char);
tagBESYMTAB *SymSwapSymtab(tagBESYMTAB *);
tagSYM *SymMakeUserVar(tagSYMBOL *);
void SymPromoteTmpvar(tagSYM *, int);
void db_to_be_emitted(tagSYMLIST **, tagSYMBOL *);
void WvmCastArgumentFromVoidPtr(Tuple **, tagSYMBOL *, tagSYM *, tagSYM *);
tagCORSIG *WvmGetCorsigFromSymbol(tagSYM *, unsigned char);
tagCORSIG *WvmGetAddrOfSig(tagCORSIG *, int);
int WvmWriteCEEType(unsigned char *, int, TupleType);

extern const TupleType g_103e8208;
extern const TupleType g_103e820c;
extern const TupleType g_103e8210;

// The assumptions in these accessors are needed for the registers; the one in TypesOf also keeps the field's
// offset in a register.
static __forceinline unsigned AddressTaken(tagSYMBOL *symbol)
{
    unsigned taken = symbol->addressTaken;
    __assume(symbol != 0);
    return taken;
}

static __forceinline unsigned AlignmentOf(tagSYMBOL *symbol)
{
    unsigned alignment = symbol->alignmentLog2;
    __assume(symbol != 0);
    return alignment;
}

// The three vector types that have a type of their own.
static __forceinline bool IsNamedVector(const TupleType &type)
{
    return TupleType::EquivType(type, g_103e8210) || TupleType::EquivType(type, g_103e820c)
        || TupleType::EquivType(type, g_103e8208);
}

// A vector of up to 16 bytes: it is kept in an SSE register.
static __forceinline bool IsShortVector(const TupleType &type, unsigned base)
{
    return (base == 0xc && type.size <= 0x10) || (base == 0xd && type.size <= 0x10) || (base == 0xe && type.size <= 0x10);
}

static __forceinline int PointerSize()
{
    ThreadState *state = &tls_0;
    __assume(state != 0);
    return state->pointerType.size;
}

static __forceinline ThreadState *State()
{
    ThreadState *state = &tls_0;
    __assume(state != 0);
    return state;
}

static __forceinline hashtab **TypesOf(tagMOD *module)
{
    hashtab **types = &module->addressTypes;
    __assume(types != 0);
    return types;
}

// @ 0x101dfba0 forced frame align pad; conv ?WvmWriteCEEType@@YIHPAEHVTupleType@@@Z dead=1; reg t1015 ecx; reg t987 ecx; prio t987 first
void OtlSplitSharedSymbol(tagSYM *sym, tagFUNC *from, tagFUNC *to, tagBESYMTAB *table, Tuple *call, Tuple *after, int)
{
    tagSYMBOL *symbol = sym->symbol;
    sym->field_39 = 1;
    int managedPtr = tls_0.managed ? (sym->field_a >> 6) & 1 : 0;
    int byAddress;
    unsigned base;
    if (sym->field_3b || !symbol || sym->owner->next || (base = sym->type.BaseType()) == 6 || base == 7
        || IsNamedVector(sym->type) || IsShortVector(sym->type, base) || managedPtr || sym->size != tls_0.pointerType.size || base == 5)
        byAddress = 1;
    else
        byAddress = 0;
    sym->field_3b = byAddress;
    for (tagSYM *member = sym->next; member; member = member->next) {
        member->field_39 = sym->field_39;
        member->field_3a = sym->field_3a;
        member->field_3b = sym->field_3b;
    }

    unsigned storage;
    int size;
    unsigned char alignment;
    if (byAddress) {
        storage = 3;
        size = PointerSize();
        alignment = 0;
    } else {
        size = symbol->size;
        storage = symbol->storage;
        alignment = AddressTaken(symbol) ? AlignmentOf(symbol) + 1 : 0;
    }
    tagSYMBOL *local;
    tagSYMBOL *parameter;
    if (managedPtr) {
        local = newnametab(to->symbols, storage, size, 1, POOL_0, 4, 0x100, alignment);
        parameter = newnametab(to->symbols, storage, size, 3, POOL_0, 4, 0x100, alignment);
        local->field_35 = 0;
        parameter->field_35 = 0;
    } else {
        local = newnametab(to->symbols, storage, size, 3, POOL_0, 4, 0x100, alignment);
        parameter = local;
        local->field_35 = 0;
    }
    local->name = symbol && symbol->name ? pstrdup(symbol->name, POOL_0) : 0;
    if (byAddress && !sym->field_3c && !managedPtr)
        local->field_3f |= 1;
    if (symbol && symbol->typeIndex) {
        if (byAddress) {
            if (*TypesOf(State()->module)) {
                int known;
                unsigned long index = get_hashtab(*TypesOf(State()->module), symbol->typeIndex, &known);
                if (known) {
                    local->typeIndex = index;
                    local->type = TypeSystem::GetType(local->module, local->typeIndex);
                }
            }
        } else {
            local->typeIndex = symbol->typeIndex;
            local->type = TypeSystem::GetType(local->module, local->typeIndex);
        }
    }

    tagBESYMTAB *current = SymSwapSymtab(table);
    tagSYM *localSym = SymMakeUserVar(local);
    tagSYM *parameterSym = SymMakeUserVar(parameter);
    tls_0.symbolTable = current;
    if (to->scopes)
        db_to_be_emitted(&to->scopes->next->symbols, local);
    tagSYM *member = sym;
    do {
        member->copy = localSym;
        member = member->next;
    } while (member);
    to->symbol->parameterCount++;
    tagSYM *argument = localSym;
    Tuple *entry = Tuple::FindNext(to->graph->head->first, 0x17);
    if (tls_0.managed && managedPtr) {
        tls_0.field_dcb0 = 0;
        tls_0.line = 0;
        WvmCastArgumentFromVoidPtr(&tls_0.argumentCasts, parameter, parameterSym, localSym);
        argument = parameterSym;
    }
    Tuple *leaf = Tuple::MakeSymSimple(argument);
    leaf->next = entry->parameters;
    entry->parameters = leaf;
    leaf->operandFlags |= 0x40;
    tls_0.line = call->line;

    if (tls_0.managed) {
        tagCORSIG *sig = WvmGetCorsigFromSymbol(sym, byAddress);
        if (!sig) {
            sig = (tagCORSIG *)getmem(0, 5);
            sig->size = WvmWriteCEEType(sig->data, 0, sym->type);
            if (byAddress)
                sig = WvmGetAddrOfSig(sig, 0);
        }
        local->flags |= 0x2000000;
        local->corsig = sig;
    }

    Tuple *value;
    if (byAddress) {
        if (sym->kind == 3) {
            SymPromoteTmpvar(sym, 1);
            if (IsNamedVector(sym->type) || IsShortVector(sym->type, sym->type.BaseType())) {
                tagSYM *m = sym;
                do {
                    m->field_b |= 0x10;
                    m = m->next;
                } while (m);
                sym->owner->symbol->addressTaken = 1;
                from->moreFlags |= 8;
            }
        }
        value = Tuple::MakeDataAddr(0x4fc, sym);
    } else
        value = Tuple::MakeSymSimple(sym);
    Tuple *copy = Tuple::MakeTmpUnary(0x50d, value->type, value, Tuple::InsertBefore, call);
    if (byAddress)
        copy->dst->sym->field_b |= 0x20;
    if (!after)
        Tuple::InsertSrc1(call, Tuple::UseLeaf(copy->dst));
    else
        Tuple::InsertAfterLeaf(call, after, copy->dst);
    copy->dst->sym->field_39 = 1;
}
