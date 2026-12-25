// build: /O2
// RdrOpName (reader.obj): pushes the address of the symbol that a name in the front end's tree stands for.
extern "C" void *__cdecl memset(void *, int, unsigned);
#pragma intrinsic(memset)
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
__forceinline void *__cdecl operator new(unsigned, void *p) { return p; }

enum { SK_DATA = 1, SK_LABEL = 3, SK_FUNCTION = 4, SK_9 = 9 };      // tagSYMBOL::kind

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x14];
    signed char storage;                                // 0x14
    char field_15[0x20 - 0x15];
    unsigned flags;                                     // 0x20
    char field_24[0x34 - 0x24];
    unsigned char kind;                                 // 0x34
    char field_35[6];
    unsigned : 10;                                      // 0x3b
    unsigned imported : 1;                              // the address has to be read from an import table
    unsigned : 4;
    unsigned field_3b_15 : 1;
    unsigned : 16;
    char field_3f[0x54 - 0x3f];
    tagSYMBOL *field_54;                                // 0x54
    int field_58;
    unsigned flags2;                                    // 0x5c
};
#pragma pack(pop)
struct tagFUNC {
    tagSYMBOL *symbol;                                  // 0x00
};
struct tagNODE {
    int op;                                             // 0x00
    int field_4[9];
    tagSYMBOL *symbol;                                  // 0x28
};
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple;
struct tagSYM {
    TupleType type;                                     // 0x00
    tagSYMBOL *symbol;                                  // 0x04
    unsigned char storage;                              // 0x08
    unsigned char field_9[3];
    int field_c[3];
    Tuple *definition;                                  // 0x18
};
class Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    typedef void (*Insert)(Tuple *, Tuple *);
    Tuple *next;                                        // 0x04
    unsigned long opcode;                               // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char flags;
    unsigned char allocationFlags;                      // 0x0e, 1: from the heap
    unsigned char condition;
    TupleType type;                                     // 0x10
    int field_14;
    Tuple *prev;                                        // 0x18
    int operandFlags;
    unsigned short line;                                // 0x20
    unsigned short field_22;

    __forceinline Tuple(unsigned char k) : kind(k) {}
    static Tuple *MakeBlock();
    static Tuple *MakeDataAddr(unsigned long, tagSYM *);
    static Tuple *MakeCodeAddr(unsigned long, tagSYMBOL *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, Insert, Tuple *);
    static Tuple *MakeTmpReg(TupleType);
    static Tuple *MakeIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *, unsigned short,
                                Insert, Tuple *);
    static void InsertListAfter(Tuple *, Tuple *);
};
class DataAddrTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    tagSYM *sym;                                        // 0x24
    unsigned field_28;
    __forceinline DataAddrTuple() : Tuple(3) {}
};
class CodeAddrTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    tagSYMBOL *symbol;                                  // 0x24
    unsigned field_28;
    __forceinline CodeAddrTuple() : Tuple(4) {}
};
class OpTuple : public Tuple {
public:
    int field_24[3];
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34
};
struct tagTUPSTACK {
    tagTUPSTACK *next;                                  // 0x00
    Tuple *head;                                        // 0x04
    Tuple *tail;                                        // 0x08
    int field_c;
    Tuple *list;
    tagTUPSTACK *prelist;                               // 0x14
    tagTUPSTACK *postlist;                              // 0x18
};
struct tagMOD {
    char field_0[0x364];
    unsigned char vex;                                  // 0x364
    char field_365[0x398 - 0x365];
    unsigned char flags;                                // 0x398
};
struct ReaderState {                                    // names count from the start of the thread's block
    char field_8[0x7ac - 8];
    Tuple *freeAddressTuples;                           // 0x7ac
    char field_7b0[0x850 - 0x7b0];
    tagMOD *module;                                     // 0x850
    char field_854[0xdca0 - 0x854];
    unsigned pointerType;                               // 0xdca0
    char field_dca4[0x108e8 - 0xdca4];
    tagTUPSTACK *freeStacks;                            // 0x108e8
    char field_108ec[0x123f4 - 0x108ec];
    int managed;                                        // 0x123f4
    int field_123f8;
    int mapsSymbols;                                    // 0x123fc, to the ones of the metadata
    char field_12400[0x12418 - 0x12400];
    unsigned unsupported;                               // 0x12418, what the function has that managed code can't do
};
struct ThreadState {
    char field_0[8];
    ReaderState state;
};
extern __declspec(thread) ThreadState tls_0;

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> ClrCallIL;
extern const unsigned long SymAddressOpcode[];
extern const int Vex_Opcodes[];
extern TupleType g_103ea4b0;                            // the type of an address
extern TupleType g_103f387c;                            // the type of a thread-local variable's address

char *getmem(unsigned pool, unsigned size);
tagSYM *SymMakeUserVar(tagSYMBOL *);
tagSYMBOL *WvmMdMapSsrEntry(tagSYMBOL *, tagFUNC *);
Tuple *RdrExtract(tagTUPSTACK *, TupleType, unsigned long, unsigned short, unsigned char);
void RdrTLSAccess(tagTUPSTACK *);

template<class T> static __forceinline T *AllocateTuple(Tuple *&freeList)
{
    Tuple *p = freeList;
    if (p) {
        freeList = p->next;
        memset(p, 0, sizeof(T));
    } else {
        p = (Tuple *)getmem(0, sizeof(T));
    }
    p->allocationFlags |= 1;
    return ::new(p) T;
}
static __forceinline unsigned char UsesVex(tagMOD *module)
{
    return module->vex;
}
// The pointer checks (__assume) in this and the next accessors are a guess: they leave no code, and without them the
// forced lines below no longer gave the original's registers.
template<int Mask> static __forceinline bool HasFlag(tagMOD *module)
{
    __assume(module != 0);
    return (module->flags & Mask) != 0;
}
static __forceinline ReaderState *State()
{
    ReaderState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}
static __forceinline unsigned long MappedOpcode(unsigned long op)
{
    if (UsesVex(tls_0.state.module) && op - 1 <= 0x4f3)
        op = Vex_Opcodes[op];
    return op;
}
// Tuple::MakeDataAddr, inlined.
static __forceinline Tuple *MakeDataAddr(unsigned long op, tagSYM *sym)
{
    DataAddrTuple *t = AllocateTuple<DataAddrTuple>(tls_0.state.freeAddressTuples);
    t->opcode = MappedOpcode(op);
    tagSYMBOL *variable = sym->symbol;
    if (variable && variable->kind == SK_DATA && (variable->flags & 0x1000) && !tls_0.state.managed)
        t->type = g_103f387c;
    else
        t->type.bits = tls_0.state.pointerType;
    t->sym = sym;
    return t;
}
// Tuple::MakeCodeAddr, inlined.
static __forceinline Tuple *MakeCodeAddr(unsigned long op, tagSYMBOL *symbol)
{
    CodeAddrTuple *t = AllocateTuple<CodeAddrTuple>(tls_0.state.freeAddressTuples);
    t->opcode = op;
    t->type.bits = tls_0.state.pointerType;
    t->symbol = symbol;
    return t;
}
static __forceinline unsigned IsImported(tagSYMBOL *symbol)
{
    unsigned imported = symbol->imported;
    __assume(symbol != 0);
    return imported;
}
static __forceinline unsigned Bit15(tagSYMBOL *symbol)
{
    unsigned bit = symbol->field_3b_15;
    __assume(symbol != 0);
    return bit;
}
static __forceinline bool HasMappedStorage(tagSYMBOL *symbol)
{
    return symbol->field_54 && symbol->field_54->storage >= 0 && symbol->field_54->storage <= 5;
}

// @ 0x100a7dd0 forced 0,1,2,3,27,20,21,22,23,24,6,7,8,9,10,11,12,13,47,48,15,16,17,29,30,18,37,38,44,45,46,54,55,66,67,4,50,51,56,53,14,31,32,33,34,35,36,19,58,52,28,59,61,62,60,63,64,5,41,42,43,49,68,57/69,70,71,72,73,74,25,26,39,40,75,76,77,78,79,65; conv ?MakeIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@1111GP6IX11@Z1@Z dead=0; prio s1358 first; counts entry=10000000 fill vflags@1=2 v@1=2:900000,6:20000,8:800000 @1=9 @2=1 @5=1 @6=0 @29=1 @30=0 @37=0 @38=1 @41=1 @42=0 @61=99 @62=1 @93=9 @94=1 @97=3 @98=1 @113=1000 @114=1 @121=1 @122=0 @153=1 @154=1000 @165=1 @166=0 @173=1000 @174=1 bi@169.0=0:0:0 bi@173.0=0:0:0 @177=1 @178=99 @181=99 @182=1 @189=30 @190=1 @217=3 @218=1 @229=9 @230=1 @233=1000 @234=1; reg _symbol$1 esi; reg t1231 ecx; prio t1227 last; prio _sym$1 last; reg _variable$1 ecx
void RdrOpName(tagTUPSTACK **stack, tagNODE *node, tagFUNC *func)
{
    tagSYMBOL *symbol = node->symbol;
    if (symbol->kind == SK_FUNCTION) {
        if (tls_0.state.mapsSymbols && !HasMappedStorage(symbol)) {
            node->symbol = WvmMdMapSsrEntry(symbol, func);
        } else {
            if (HasMappedStorage(symbol))
                tls_0.state.unsupported |= 0x800;
            if (node->symbol->flags & 0x20000000)
                tls_0.state.unsupported |= 0x10000;
            if (Bit15(node->symbol) && (node->symbol->flags2 & 0x20000))
                tls_0.state.unsupported |= 0x1000;
        }
    }

    Tuple *address;
    symbol = node->symbol;
    switch (symbol->kind) {
    case SK_DATA: {
        tagSYM *sym = SymMakeUserVar(symbol);
        address = MakeDataAddr(SymAddressOpcode[sym->storage], sym);
        break;
    }
    case SK_FUNCTION:
        if (IsImported(symbol) && !HasFlag<2>(State()->module))
            address = Tuple::MakeDataAddr(0x4fd, SymMakeUserVar(symbol));
        else
            address = MakeCodeAddr(0x505, symbol);
        break;
    case SK_LABEL:
    case SK_9:
        address = Tuple::MakeCodeAddr(0x506, symbol);
        break;
    default:
        __assume(0);
    }
    if (node->op == 0x26 && ClrCallIL.value && HasFlag<2>(tls_0.state.module) && !HasFlag<1>(tls_0.state.module) && tls_0.state.managed &&
        node->symbol->kind == SK_FUNCTION && (func->symbol->flags2 & 0x10000)) {
        address = Tuple::MakeTmpUnary(0x50d, g_103ea4b0, address, 0, 0);
        Tuple *t = Tuple::MakeIntrinsic(0x517, g_103ea4b0, Tuple::MakeTmpReg(g_103ea4b0), ((OpTuple *)address)->dst,
                                        0, 0, 0, 0xbb1, Tuple::InsertListAfter, address);
        ((DataAddrTuple *)((OpTuple *)t)->dst)->sym->definition = t;
    }

    // RdrTupStackPush, inlined. Written out here because the counts of its loops have to be this function's own.
    Tuple *list = address;
    tagTUPSTACK *top;
    Tuple *head;
    if (tls_0.state.freeStacks) {
        _ReadWriteBarrier();                            // the free list is tested before it is loaded, as in RdrTupStackPush
        top = tls_0.state.freeStacks;
        tls_0.state.freeStacks = top->next;
        head = top->head;
        top->next = 0;
        top->head = 0;
        top->tail = 0;
        top->field_c = 0;
        top->list = 0;
        top->prelist = 0;
        top->postlist = 0;
    } else {
        top = (tagTUPSTACK *)getmem(8, sizeof(tagTUPSTACK));
        head = Tuple::MakeBlock();
    }
    top->tail = top->head = head;
    Tuple *tail = top->tail;
    Tuple *after = tail->next;
    tail->next = list;
    list->prev = tail;
    if (after) {
        Tuple *p = list;
        while (p->next)
            p = p->next;
        p->next = after;
        after->prev = p;
    }
    while (list->next)
        list = list->next;
    top->tail = list;
    top->next = *stack;
    tagSYMBOL *named = node->symbol;                    // read before the entry is stored
    *stack = top;

    int kind = named->kind;
    if ((kind == SK_DATA || kind == SK_FUNCTION) && IsImported(named) &&
        (kind == SK_DATA || !HasFlag<2>(tls_0.state.module)))
        RdrExtract(top, *(TupleType *)&tls_0.state.pointerType, 0, 0, 0xff);
    if (node->symbol->kind == SK_DATA && (node->symbol->flags & 8))
        RdrExtract(*stack, ((DataAddrTuple *)address)->sym->type, 0, 0, 0xff);
    if (node->symbol->kind == SK_DATA && (node->symbol->flags & 0x1000))
        RdrTLSAccess(*stack);
}
