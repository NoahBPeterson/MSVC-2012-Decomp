// build: ltcg
// RdrReturn (reader.obj): makes the return instruction for the value on top of the reader's stack.
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    int attributes;                                     // 0x20
    char field_24[0x3b - 0x24];
    unsigned baseType : 5;                              // 0x3b
    unsigned field_3b : 27;
    char field_3f[5];
    unsigned long size;                                 // 0x44
};
#pragma pack(pop)
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct tagFUNC {
    tagSYMBOL *symbol;                                  // 0x00
    tagSYMBOL *returnParameter;                         // 0x04, the address the caller wants the value at
};
struct tagSYM;
enum tagMEMPOOL { MP_HEAP = 0 };
enum TyBaseType { TY_POINTER = 3, TY_STRUCT = 6 };
enum TyFEAlign { FEALIGN_0 = 0 };

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType(TyBaseType base, unsigned long size) { Init(base, size, FEALIGN_0); }
private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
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
    tagSYM *sym;                                        // 0x24
    tagSYM *reg;                                        // 0x28

    __forceinline Tuple(unsigned char k) : kind(k) {}
    static Tuple *UseLeaf(Tuple *);
    static void AppendSrcInstrMemRefRegs(Tuple *);
    static void InsertListAfter(Tuple *, Tuple *);
    static void InsertListAfter(Tuple *, Tuple *, Tuple *);
    static Tuple *MakeUserVar(tagSYMBOL *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeIndir(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *, unsigned, unsigned char);
    static Tuple *MakeMbUnary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeReturn(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
};
class OpTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    int field_2c;
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34
    int field_38[2];
    __forceinline OpTuple(unsigned char k) : Tuple(k) {}
};
class ReturnTuple : public OpTuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    __forceinline ReturnTuple() : OpTuple(15) {}
};
struct tagSYM {
    TupleType type;                                     // 0x00
    tagSYMBOL *symbol;                                  // 0x04
    unsigned char kind;                                 // 0x08, 3: a temporary
    unsigned char field_9[3];
    int field_c[3];
    Tuple *definition;                                  // 0x18
};
struct tagTUPSTACK {
    tagTUPSTACK *next;                                  // 0x00
    Tuple *list;                                        // 0x04
    Tuple *tail;                                        // 0x08
};
struct tagNODE {
    int op;                                             // 0x00
    TupleType type;                                     // 0x04
    int field_8[2];
    unsigned size;                                      // 0x10
    int field_14[7];
    unsigned char align;                                // 0x30
};
struct ReaderState {                                    // names count from the start of the thread's block
    char field_8[0x7fc - 8];
    Tuple *freeReturnTuples;                            // 0x7fc
    char field_800[0xdcbc - 0x800];
    unsigned short line;                                // 0xdcbc
    char field_dcbe[0xdd0c - 0xdcbe];
    int returnType;                                     // 0xdd0c
    char field_dd10[0xdd30 - 0xdd10];
    int inlining;                                       // 0xdd30
    char field_dd34[0x108c4 - 0xdd34];
    unsigned size;                                      // 0x108c4, of the value on top of the stack
    char field_108c8[0x123f4 - 0x108c8];
    int managed;                                        // 0x123f4
};
struct ThreadState {
    char field_0[8];
    ReaderState state;
};
__declspec(thread) ThreadState tls_0;
extern TupleType g_103ea4cc;                            // no type
extern TupleType g_103ea4bc;                            // the type of an int constant
extern TupleType g_103ea4b0;                            // the type of an address

unsigned long MapOpcode(unsigned long);
char *getmem(unsigned pool, unsigned size);
extern "C" void *__cdecl memset(void *, int, unsigned);
__declspec(noreturn) void assert(const unsigned short *file, int line);
int MscHasStructParam(int attributes, TupleType type, unsigned long size);
Tuple *RdrAddCvts(Tuple **, TupleType, Tuple **);
Tuple *RdrTopStackDst(tagTUPSTACK *, int, TupleType);
int RdrTopStackIsCall(tagTUPSTACK *);
void RdrTupStackPush(tagTUPSTACK **, Tuple *);
void RdrMemcpy(tagTUPSTACK **, tagNODE *);
extern const unsigned short g_1002a820[];                         // the name of this source file

// Bodies the link needs to see: Init does not read the alignment, p2type (in short) not its last two arguments, and
// InsertListAfter leaves edx alone.
__declspec(noinline) TupleType p2type(unsigned base, unsigned long size, unsigned short, unsigned short)
{
    TupleType type;
    type.bits = (size & 0xfff) | base << 12;
    return type;
}
__declspec(noinline) void TupleType::Init(TyBaseType base, unsigned short size, TyFEAlign)
{
    bits = (size & 0xfff) | ((base & 0x1f) << 12);
}
__declspec(noinline) void Tuple::InsertListAfter(Tuple *where, Tuple *list, Tuple *tail)
{
    Tuple *after = where->next;
    where->next = list;
    list->prev = where;
    if (!after)
        return;
    if (!tail) {
        tail = list;
        while (Tuple *next = tail->next)
            tail = next;
    }
    tail->next = after;
    after->prev = tail;
}

template<int Use> static __forceinline Tuple *MakeReturn(unsigned long op, TupleType type, Tuple *src, Tuple::Insert insert, Tuple *where)
{
    Tuple *p = tls_0.state.freeReturnTuples;
    if (p) {
        tls_0.state.freeReturnTuples = p->next;
        memset(p, 0, sizeof(ReturnTuple));
    } else {
        p = (Tuple *)getmem(MP_HEAP, sizeof(ReturnTuple));
    }
    __assume(p != 0);
    p->allocationFlags |= 1;
    ReturnTuple *t = (ReturnTuple *)p;
    t->ReturnTuple::ReturnTuple();
    _ReadWriteBarrier();
    t->flags |= 1;
    t->opcode = MapOpcode(op);
    t->type = type;
    if (src)
        t->src = Tuple::UseLeaf(src);
    Tuple::AppendSrcInstrMemRefRegs(t);
    if (insert)
        insert(where, t);
    t->line = tls_0.state.line;
    return t;
}
// The real one is in tuple/control_makers.cpp: the link sees that it does not read its third argument.
__declspec(noinline) Tuple *Tuple::MakeReturn(unsigned long op, TupleType type, Tuple *, Tuple *src, Insert insert, Tuple *where)
{
    return ::MakeReturn<1>(op, type, src, insert, where);
}
// Invented: a second caller, so that the link does not fold the constant arguments into the bodies above.
unsigned SetTypeAndInsert(Tuple *where, Tuple *list, Tuple *tail, TyBaseType base, unsigned short size, Tuple::Insert insert)
{
    Tuple::InsertListAfter(where, list, tail);
    Tuple::MakeReturn(size, *(TupleType *)&where->type, 0, list, insert, tail);
    return TupleType(base, size).bits;
}

static __forceinline ReaderState *State()
{
    ReaderState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

static __forceinline Tuple *DefinitionOf(tagSYM *sym)
{
    __assume(sym != 0);
    return sym->definition;
}
static __forceinline int HasStructParam(tagSYMBOL *symbol)
{
    unsigned long size = symbol->size;
    unsigned base = symbol->baseType;
    int attributes = symbol->attributes;
    return MscHasStructParam(attributes, p2type(base, size, 0, 0), size);
}

// @ 0x100bce90 forced 0,6,7,8,10,11,12,13,14,15,27,28,29,1,2,3,4,9,16,18,22,23,26/5,19,20,21,24,25,17; frame align pad; corder tv821 < _value$2882; corder _stack$1$3453 < _leaf$1$3458; slot $T3480 -24; reg _state$1 eax; reg __tls_index$1 eax; reg __tls_array$1 ecx; reg t821#4 ecx; order 0 15 < 16 < 8 < 10; order 22 22 < 19
void RdrReturn(tagFUNC *func, tagTUPSTACK **pstack, tagNODE *node)
{
    tagTUPSTACK *stack = *pstack;
    tagSYMBOL *symbol = func->symbol;
    tagTUPSTACK *top = stack;
    Tuple *value = RdrTopStackDst(stack, 0, g_103ea4cc);
    TupleType type = node->type;
    // A temporary's conversions go after its definition.
    if (value->kind == 1 && value->reg && value->sym->kind == 3 && DefinitionOf(value->sym) &&
        DefinitionOf(value->sym) != stack->tail) {
        Tuple *definition = DefinitionOf(value->sym);
        RdrAddCvts(&value, type, &definition);
    } else {
        RdrAddCvts(&value, type, &stack->tail);
    }
    if (!HasStructParam(symbol)) {
        stack->tail = MakeReturn<0>(0x528, type, value, Tuple::InsertListAfter, stack->tail);
    } else {
        // The value goes where the caller wants it, and that address is what the function returns.
        TupleType address = g_103ea4b0;
        if (!func->returnParameter)
            assert(g_1002a820, 0x1124);
        func->returnParameter->baseType = TY_POINTER;
        Tuple *leaf = Tuple::MakeUserVar(func->returnParameter);
        if (node->size < 0x1000 || (State()->managed && RdrTopStackIsCall(stack))) {
            TupleType block(TY_STRUCT, node->size);
            Tuple *target = Tuple::MakeIndir(0x4fe, block, 0, 0, leaf, 0, 0, node->align);
            stack->tail = Tuple::MakeMbUnary(0x525, block, target, value, Tuple::MakeIntConst(g_103ea4bc, node->size),
                                             Tuple::InsertListAfter, stack->tail);
        } else {
            Tuple *list = value;
            Tuple::InsertListAfter(stack->tail, list, 0);
            stack->tail = list;
            RdrTupStackPush(&top, leaf);
            tagTUPSTACK *pushed = top;
            tagTUPSTACK *below = pushed->next;
            top = below;
            pushed->next = below->next;
            below->next = pushed;
            RdrMemcpy(&top, node);
            RdrTopStackDst(stack = top, 0, g_103ea4cc);
        }
        tls_0.state.size = node->size;
        if (tls_0.state.size >= 0x1000 && tls_0.state.managed)
            tls_0.state.size = 0;
        value = Tuple::Copy(leaf, MP_HEAP);
        stack->tail = Tuple::MakeReturn(0x528, address, 0, value, Tuple::InsertListAfter, stack->tail);
    }
    if (!tls_0.state.inlining)
        tls_0.state.returnType = 0;
    *pstack = stack;
}
