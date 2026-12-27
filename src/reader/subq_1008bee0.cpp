// build: ltcg
// RdrOpThunkX (reader.obj): the reader's code for a thunk: a jump with an adjusted `this`, or one through the vtable.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct tagILMAP;
struct tagSYM;
struct tagCORSIG;
class Tuple;
class TupleType {
public:
    unsigned bits;                                      // bits 0..11: the size in bytes, bits 12..16: the base type
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned short Size() const { return bits & 0xfff; }
    static bool EquivType(const TupleType &, const TupleType &);
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x4d];
    unsigned long token;                                // 0x4d
};
#pragma pack(pop)
class Tuple {
public:
    typedef void (*Insert)(Tuple *, Tuple *);
    Tuple *prev;
    Tuple *next;                                        // 0x04
    unsigned long opcode;
    unsigned char kind;                                 // 0x0c
    unsigned char field_d[3];
    TupleType type;                                     // 0x10
    int field_14[2];
    unsigned operandFlags;                              // 0x1c, 0x40: already hangs in an instruction
    int field_20;
    tagSYM *sym;                                        // 0x24
    __int64 value;                                      // 0x28, of a constant
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34
    int field_38;
    tagSYMBOL *callee;                                  // 0x3c, of a call

    static void Free(Tuple *);
    static void FreeList(Tuple *);
    static Tuple *MakeBlock();
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static __int64 FixIval(__int64, TupleType);
    static Tuple *MakeTmpReg(TupleType);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeIndir(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *, unsigned, unsigned char);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, Insert, Tuple *);
    static Tuple *MakeBinary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeCall(unsigned long, TupleType, Tuple *, Tuple *, unsigned char, Insert, Tuple *);
    static Tuple *MakeReturn(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *, unsigned short, Insert, Tuple *);
    static void InsertListAfter(Tuple *, Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
};
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;                                  // 0x04
    int field_8[4];
    Tuple *definition;                                  // 0x18
};
struct tagTUPSTACK {
    tagTUPSTACK *next;                                  // 0x00
    Tuple *head;
    Tuple *tail;                                        // 0x08
    int flags;
    Tuple *list;
    tagTUPSTACK *prelist, *postlist;
};
struct tagFUNC {
    char field_0[0xe4];
    unsigned flags;                                     // 0xe4
};
struct tagCILMETASCOPE;
struct Module {
    char field_0[0x2f4];
    char metaScope[4];                                  // 0x2f4, a tagCILMETASCOPE
    __forceinline tagCILMETASCOPE *MetaScope() { return (tagCILMETASCOPE *)metaScope; }
};
struct ThreadState {
    char field_0[0x850];
    Module *module;                                     // 0x850
    char field_854[0x108e8 - 0x854];
    tagTUPSTACK *freeStacks;                            // 0x108e8
    char field_108ec[0x123f4 - 0x108ec];
    int managed;                                        // 0x123f4
    char field_123f8[0x12418 - 0x123f8];
    unsigned flags;                                     // 0x12418
};
__declspec(thread) ThreadState tls_0;

class ValidateNoWorkerWrite;
template <class T, class Validate> class AccessControlled {
public:
    T value;
    __forceinline operator const T &() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> GeneralizedOPthunkx;
extern TupleType g_103ea4b0;                            // a pointer
extern TupleType g_103ea4b8;                            // void
extern TupleType g_103ea4bc;                            // int
extern TupleType g_103ea4d4;                            // a 64-bit integer

char *getmem(unsigned, unsigned);
__declspec(noreturn) void assert(const unsigned short *, int);
extern "C" __declspec(dllimport) int __cdecl sprintf_s(char *, unsigned, const char *, ...);
Tuple *RdrTupStackPop(tagTUPSTACK **);
void RdrTupStackPush(tagTUPSTACK **, Tuple *);
Tuple *RdrPopArgSrc(tagTUPSTACK **);
Tuple *RdrGetTuples(tagILMAP *, tagFUNC *, tagTUPSTACK **, Tuple *, int, int);
Tuple *md_create_this_reg();
Tuple *md_create_scratch_thunk_reg();
Tuple *WvmMdCreateParam(tagFUNC *, const char *, unsigned);
void IMetaGetSigFromToken(tagCILMETASCOPE *, unsigned long, const unsigned char **, unsigned long *);
unsigned long IMetaGetSigInfo(tagCILMETASCOPE *, const unsigned char *, unsigned long, unsigned *, unsigned *,
                              tagCORSIG **, unsigned *, int *, int *, int, int *);
unsigned long SignatureWord(tagCILMETASCOPE *, const unsigned char *, unsigned long, int);
TupleType p2type(unsigned, unsigned long, unsigned short, unsigned short);

// Checked reads: the original loads the whole 64-bit value and the symbol again at each of these places.
static __forceinline __int64 ValueOf(const Tuple *t)
{
    __assume(t != 0);
    return t->value;
}
static __forceinline unsigned long TokenOf(Tuple *t)
{
    tagSYMBOL *s = t->sym->symbol;
    __assume(s != 0);
    return s->token;
}

static __forceinline void MakePointerSized(Tuple *t)
{
    t->type = g_103ea4b0;
    t->value = Tuple::FixIval(t->value, g_103ea4b0);
}

// Its real body (0x100cce90): it only compares, so the link knows that it keeps no copy of the addresses.
__declspec(noinline) bool TupleType::EquivType(const TupleType &a, const TupleType &b)
{
    return a.bits == b.bits;
}

// A stand-in for the body: what counts is that it keeps none of the addresses.
__declspec(noinline) unsigned long IMetaGetSigInfo(tagCILMETASCOPE *scope, const unsigned char *signature, unsigned long length,
                                                   unsigned *kind, unsigned *size, tagCORSIG **type, unsigned *convention,
                                                   int *parameters, int *hasThis, int pool, int *flags)
{
    unsigned long used = SignatureWord(scope, signature, length, pool);
    if (convention)
        *convention = signature[used] & 0xf;
    if (hasThis)
        *hasThis = signature[used] >> 5 & 1;
    if (parameters)
        *parameters = signature[used + 1];
    if (kind && size) {
        *kind = signature[used + 2];
        *size = signature[used + 3];
    }
    if (flags)
        *flags = 0;
    if (type)
        *type = 0;
    return used;
}
// And one for its other callers: the link must not take the constants of RdrOpThunkX for the only ones.
unsigned long OtherSignature(tagCILMETASCOPE *scope, const unsigned char *signature, unsigned long length, tagCORSIG **type,
                             int *hasThis, int pool, int *flags)
{
    return IMetaGetSigInfo(scope, signature, length, 0, 0, type, 0, 0, hasThis, pool, flags);
}

// The three below are here for the link: it sees that they keep no copy of the pointer to the stack.
__declspec(noinline) Tuple *RdrTupStackPop(tagTUPSTACK **stack)
{
    tagTUPSTACK *s = *stack;
    Tuple *list = s->head->next;
    if (list)
        list->prev = 0;
    *stack = s->next;
    if (s->list)
        Tuple::FreeList(s->list);
    s->head->next = 0;
    s->tail = s->head;
    s->next = tls_0.freeStacks;
    tls_0.freeStacks = s;
    return list;
}
__declspec(noinline) void RdrTupStackPush(tagTUPSTACK **stack, Tuple *list)
{
    tagTUPSTACK *s;
    if (tls_0.freeStacks) {
        s = tls_0.freeStacks;
        tls_0.freeStacks = s->next;
        Tuple *head = s->head;
        s->next = 0;
        s->head = 0;
        s->tail = 0;
        s->flags = 0;
        s->list = 0;
        s->prelist = 0;
        s->postlist = 0;
        s->head = s->tail = head;
    } else {
        s = (tagTUPSTACK *)getmem(8, sizeof(tagTUPSTACK));
        s->head = s->tail = Tuple::MakeBlock();
    }
    Tuple *tail = s->tail;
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
    s->tail = list;
    s->next = *stack;
    *stack = s;
}
__declspec(noinline) Tuple *RdrPopArgSrc(tagTUPSTACK **stack)
{
    Tuple *t = RdrTupStackPop(stack);
    if (t->opcode != 0x50d && t->opcode != 0x524)
        Tuple::Free(t->next);
    Tuple *src = t->src;
    t->src = 0;
    src->operandFlags &= ~0x40u;
    Tuple::Free(t);
    return src;
}

// MakeReturn's third argument is one that the link dropped, so what the original passed there is not known.
// The counts: what the original's branches did while it compiled classes with several bases, times 100; the path for equal
// sizes and the free of a loose `this` never ran there, but stand in the original's main piece and got a small share.
// @ 0x1008bee0 forced 0,1,37,34,35,9,38,39,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,7,8,31,2,3,4,5,6,32,33/36,40,41,42,43,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,44,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82; speed off; frame align pad; reg _tableOffset$1#3 edx; order 19 2 < 1; conv ?p2type@@YI?AVTupleType@@IKGG@Z dead=3,4; conv ?MakeReturn@Tuple@@SIPAV1@KVTupleType@@PAV1@1P6IX11@Z1@Z dead=2; conv ?MakeIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@1111GP6IX11@Z1@Z dead=0; counts entry=121200 fill L12#1=121200/0 L21#1=104400/0 L25#1=104400/0 L31#1=104400/0 L36#1=104400/0 L47#1=104400/0 L58#1=0/104400 L60#1=104400/0 L73#1=104191/209 L76#1=104400/0 L106#1=104400/0 L108#1=104191/209 L117#1=2400/0 L123#1=2400/0 L183#1=0/2400 L202#1=14400/0
void RdrOpThunkX(tagILMAP *map, tagTUPSTACK **stackPointer, int count, tagFUNC *func)
{
    tagTUPSTACK *stack = *stackPointer;
    func->flags |= 0x10000;
    Tuple *t = RdrTupStackPop(&stack);
    int kind = (int)t->value;                           // which thunk
    Tuple::Free(t);
    Tuple *block = Tuple::MakeBlock();
    tagTUPSTACK *args = 0;
    Tuple *result = 0;
    RdrGetTuples(map, func, &args, block, count, 0);
    Tuple::Free(block);
    Tuple *thisArg = tls_0.managed ? WvmMdCreateParam(func, "_this", 0) : md_create_this_reg();

    switch (kind) {
    case 4:
    case 6: {                                           // `this` moves by a displacement kept in the object
        Tuple *displacement = RdrPopArgSrc(&args);
        long offset = (long)displacement->value;
        Tuple::Free(displacement);
        Tuple *delta = RdrPopArgSrc(&args);
        if (!GeneralizedOPthunkx)
            MakePointerSized(delta);
        Tuple *target = RdrPopArgSrc(&args);
        Tuple *baseOffset, *tableOffset;                // of a base that is found through its table
        if (kind == 6) {                                // the first pop of both branches is merged into one before the test
            tableOffset = RdrPopArgSrc(&args);
            baseOffset = RdrPopArgSrc(&args);
            baseOffset->value = -baseOffset->value;
        } else {
            Tuple *extra = RdrPopArgSrc(&args);
            if ((int)extra->value != 0)
                assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\reader.c", 9452);
            Tuple::Free(extra);
        }
        unsigned char scale = 0xff;
        if (args) {
            Tuple *size = RdrPopArgSrc(&args);
            unsigned bits = (unsigned)size->value;
            int shift = 0;
            while (bits >>= 1)
                shift++;
            scale = shift + 1;
            Tuple::Free(size);
        }

        Tuple *object, *first, *last;
        if (thisArg->kind != 1 && !tls_0.managed) {
            object = md_create_this_reg();
            first = Tuple::MakeUnary(0x510, object->type, object, thisArg, 0, 0);
            last = first;
        } else {
            object = thisArg;
            first = 0;
            last = 0;
        }
        Tuple *distance;
        TupleType intType = g_103ea4bc;
        if (((g_103ea4b0.bits ^ intType.bits) & 0xfff) != 0) {
            Tuple *field = Tuple::MakeIndir(0x4fe, intType, 0, offset, object, 0, 0, scale);
            if (kind == 6 && !tls_0.managed)
                last = Tuple::MakeUnary(0x514, g_103ea4b0, md_create_scratch_thunk_reg(), field,
                                        first ? Tuple::InsertListAfter : 0, first);
            else
                last = Tuple::MakeTmpUnary(0x514, g_103ea4b0, field, first ? Tuple::InsertListAfter : 0, first);
            if (!first)
                first = last;
            distance = last->dst;
        } else {
            distance = Tuple::MakeIndir(0x4fe, g_103ea4b0, 0, offset, object, 0, 0, scale);
        }
        Tuple *adjust = Tuple::MakeBinary(0x52d, g_103ea4b0, object, object, distance, last ? Tuple::InsertListAfter : 0,
                                          last);
        if (!first)
            first = adjust;
        Tuple *adjusted = adjust->dst;
        if (kind == 6) {
            Tuple *scratch = tls_0.managed ? Tuple::MakeTmpReg(g_103ea4d4) : md_create_scratch_thunk_reg();
            Tuple *indirect = Tuple::MakeIndir(0x4fe, g_103ea4b0, 0, (long)ValueOf(baseOffset), adjusted, 0, 0, scale);
            Tuple *table = Tuple::MakeUnary(0x510, g_103ea4b0, scratch, indirect, Tuple::InsertListAfter, adjust);
            Tuple *base = table->dst;
            if (tls_0.managed)
                base->sym->definition = table;
            if (tls_0.managed) {
                Tuple *after = table;
                Tuple *field = Tuple::MakeIndir(0x4fe, intType, 0, (long)ValueOf(tableOffset), base, 0, 0, 0xff);
                if (intType.bits != object->type.bits) {
                    after = Tuple::MakeTmpUnary(0x514, object->type, field, Tuple::InsertListAfter, after);
                    field = after->dst;
                }
                after = Tuple::MakeBinary(0x52c, g_103ea4b0, object, object, field, Tuple::InsertListAfter, after);
                Tuple *whole = Tuple::MakeIntConst(g_103ea4d4, ValueOf(delta) + ValueOf(baseOffset));
                Tuple::MakeBinary(0x52c, g_103ea4b0, object, object, whole, Tuple::InsertListAfter, after);
            } else {
                Tuple::MakeIntrinsic(0x543, g_103ea4b0, object, base, baseOffset, tableOffset, delta, 0xbb7,
                                     Tuple::InsertListAfter, table);
            }
            RdrTupStackPush(&stack, first);
        } else {
            RdrTupStackPush(&stack, first);
            if ((int)delta->value == 0)
                Tuple::Free(delta);
            else
                stack->tail = Tuple::MakeBinary(0x52d, object->type, object, object, delta, Tuple::InsertListAfter,
                                                stack->tail);
        }
        if (thisArg != object)
            stack->tail = Tuple::MakeUnary(0x510, thisArg->type, thisArg, object, Tuple::InsertListAfter, stack->tail);
        else if (!(thisArg->operandFlags & 0x40))
            Tuple::Free(thisArg);
        stack->tail = Tuple::MakeBranch(0x547, 0, target, 0, 0, Tuple::InsertListAfter, stack->tail);
        break;
    }
    case 3:
    case 5: {
        Tuple *slot = RdrPopArgSrc(&args);
        Tuple *method = 0;
        if (slot->kind == 2) {
            method = slot;
            slot = RdrPopArgSrc(&args);
        }
        long offset = (long)slot->value;                // of the function in the vtable
        Tuple::Free(slot);
        if (tls_0.managed) {
            if (method) {
                Module *module = tls_0.module;
                const unsigned char *signature;
                unsigned long length;
                IMetaGetSigFromToken(module->MetaScope(), TokenOf(method), &signature, &length);
                unsigned returnKind, returnSize, convention;
                int parameters;
                IMetaGetSigInfo(module->MetaScope(), signature, length, &returnKind, &returnSize, 0, &convention, &parameters,
                                0, 0, 0);
                TupleType type;
                if (returnKind != 7)
                    type = p2type(returnKind, returnSize, 0, 0);
                else
                    type = g_103ea4b8;
                Tuple *table = Tuple::MakeTmpUnary(0x510, g_103ea4b0,
                                                   Tuple::MakeIndir(0x4fe, g_103ea4b0, 0, 0, thisArg, 0, 0, 0xff), 0, 0);
                Tuple *base = table->dst;
                RdrTupStackPush(&stack, table);
                int i = 1;
                Tuple *entry = Tuple::MakeIndir(0x4fe, g_103ea4b0, 0, offset, base, 0, 0, 1);
                Tuple *load = Tuple::MakeTmpUnary(0x50d, g_103ea4b0, entry, Tuple::InsertListAfter, stack->tail);
                stack->tail = load;
                Tuple *function = load->dst;
                load = Tuple::MakeTmpUnary(0x50d, g_103ea4b0, thisArg, Tuple::InsertListAfter, load);
                stack->tail = load;
                Tuple *object = load->dst;
                if (type.bits != g_103ea4b8.bits)
                    result = Tuple::MakeTmpReg(type);
                Tuple *call = Tuple::MakeCall(0x545, type, result, function, 0x14, Tuple::InsertListAfter, stack->tail);
                stack->tail = call;
                call->callee = method->sym->symbol;
                if (result)
                    result->sym->definition = call;
                Tuple::AppendSrc(call, object);
                int last = parameters - 1;
                for (; i <= last; i++) {
                    char *name = getmem(5, 17);
                    sprintf_s(name, 17, "%s%d", "_thunkParam", i);
                    Tuple *parameter = WvmMdCreateParam(func, name, i);
                    Tuple *copy = Tuple::MakeTmpUnary(0x50d, g_103ea4b0, parameter, Tuple::InsertBefore, stack->tail);
                    Tuple::AppendSrc(call, copy->dst);
                }
                if (result)
                    stack->tail = Tuple::MakeReturn(0x528, type, result, result, Tuple::InsertListAfter, stack->tail);
            } else {
                Tuple *table = Tuple::MakeTmpUnary(0x510, g_103ea4b0,
                                                   Tuple::MakeIndir(0x4fe, g_103ea4b0, 0, 0, thisArg, 0, 0, 0xff), 0, 0);
                Tuple *base = table->dst;
                RdrTupStackPush(&stack, table);
                Tuple *target = Tuple::MakeIndir(0x4fe, g_103ea4b0, 0, offset, base, 0, 0, 1);
                stack->tail = Tuple::MakeBranch(0x547, 0, target, 0, 0, Tuple::InsertListAfter, stack->tail);
                tls_0.flags |= 0x400;
            }
        } else {
            Tuple *scratch = md_create_scratch_thunk_reg();
            unsigned char thisKind = thisArg->kind;
            _ReadWriteBarrier();
            const TupleType &scratchType = scratch->type;
            TupleType type = scratchType;
            if (thisKind == 1) {
                unsigned long opcode = TupleType::EquivType(scratchType, type) ? 0x510 : 0x514;
                Tuple *load = Tuple::MakeUnary(opcode, scratchType, scratch,
                                               Tuple::MakeIndir(0x4fe, type, 0, 0, thisArg, 0, 0, 0xff), 0, 0);
                RdrTupStackPush(&stack, load);
            } else {
                Tuple *load = Tuple::MakeUnary(0x510, type, scratch, thisArg, 0, 0);
                Tuple::MakeUnary(0x510, scratchType, scratch, Tuple::MakeIndir(0x4fe, type, 0, 0, scratch, 0, 0, 0xff),
                                 Tuple::InsertListAfter, load);
                RdrTupStackPush(&stack, load);
            }
            Tuple *target = Tuple::MakeIndir(0x4fe, g_103ea4b0, 0, offset, scratch, 0, 0, 0xff);
            stack->tail = Tuple::MakeBranch(0x547, 0, target, 0, 0, Tuple::InsertListAfter, stack->tail);
        }
        break;
    }
    case 1: {
        Tuple *target = RdrPopArgSrc(&args);
        Tuple *delta = RdrPopArgSrc(&args);
        if (!GeneralizedOPthunkx)
            MakePointerSized(delta);
        Tuple *adjust = Tuple::MakeBinary(0x52d, thisArg->type, thisArg, thisArg, delta, 0, 0);
        Tuple::MakeBranch(0x547, 0, target, 0, 0, Tuple::InsertListAfter, adjust);
        RdrTupStackPush(&stack, adjust);
        break;
    }
    default:
        __assume(0);
    }
    *stackPointer = stack;
}
