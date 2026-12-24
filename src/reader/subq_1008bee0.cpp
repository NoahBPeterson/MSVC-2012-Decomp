// RdrOpThunkX (reader.obj): the reader's code for a thunk: a jump with an adjusted `this`, or one through the vtable.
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
    int field_0;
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
    static Tuple *MakeReturn(unsigned long, TupleType, Tuple *, Insert, Tuple *);
    static Tuple *MakeIntrinsic(unsigned short, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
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
    char field_854[0x123f4 - 0x854];
    int managed;                                        // 0x123f4
    char field_123f8[0x12418 - 0x123f8];
    unsigned flags;                                     // 0x12418
};
extern __declspec(thread) ThreadState tls_0;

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
void assert(const wchar_t *, int);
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
TupleType p2type(unsigned, unsigned short, unsigned short);

static __forceinline void MakePointerSized(Tuple *t)
{
    t->type = g_103ea4b0;
    t->value = Tuple::FixIval(t->value, g_103ea4b0);
}

// @ 0x1008bee0 open 89% regalloc: every block is there; `this`, the operands and the stack are in other registers and slots, and the whole-program link passes p2type and MakeIntrinsic their arguments in another way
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

    tagTUPSTACK *top;
    switch (kind) {
    case 1: {
        Tuple *target = RdrPopArgSrc(&args);
        Tuple *delta = RdrPopArgSrc(&args);
        if (!GeneralizedOPthunkx)
            MakePointerSized(delta);
        Tuple *adjust = Tuple::MakeBinary(0x52d, thisArg->type, thisArg, thisArg, delta, 0, 0);
        Tuple::MakeBranch(0x547, 0, target, 0, 0, Tuple::InsertListAfter, adjust);
        RdrTupStackPush(&stack, adjust);
        top = stack;
        break;
    }
    case 3:
    case 5: {
        Tuple *method = 0;
        Tuple *slot = RdrPopArgSrc(&args);
        if (slot->kind == 2) {
            method = slot;
            slot = RdrPopArgSrc(&args);
        }
        long offset = (long)slot->value;                // of the function in the vtable
        Tuple::Free(slot);
        if (!tls_0.managed) {
            Tuple *scratch = md_create_scratch_thunk_reg();
            const TupleType &scratchType = scratch->type;
            TupleType type = scratchType;
            if (thisArg->kind != 1) {
                Tuple *load = Tuple::MakeUnary(0x510, type, scratch, thisArg, 0, 0);
                Tuple::MakeUnary(0x510, scratchType, scratch, Tuple::MakeIndir(0x4fe, type, 0, 0, scratch, 0, 0, 0xff),
                                 Tuple::InsertListAfter, load);
                RdrTupStackPush(&stack, load);
                top = stack;
            } else {
                unsigned long opcode = TupleType::EquivType(scratchType, type) ? 0x510 : 0x514;
                Tuple *load = Tuple::MakeUnary(opcode, scratchType, scratch,
                                               Tuple::MakeIndir(0x4fe, type, 0, 0, thisArg, 0, 0, 0xff), 0, 0);
                RdrTupStackPush(&stack, load);
                top = stack;
            }
            Tuple *target = Tuple::MakeIndir(0x4fe, g_103ea4b0, 0, offset, scratch, 0, 0, 0xff);
            top->tail = Tuple::MakeBranch(0x547, 0, target, 0, 0, Tuple::InsertListAfter, top->tail);
        } else if (method) {
            const unsigned char *signature;
            unsigned long length;
            Module *module = tls_0.module;
            IMetaGetSigFromToken(module->MetaScope(), method->sym->symbol->token, &signature, &length);
            unsigned returnKind, returnSize, convention;
            int parameters;
            IMetaGetSigInfo(module->MetaScope(), signature, length, &returnKind, &returnSize, 0, &convention, &parameters,
                            0, 0, 0);
            TupleType type;
            if (returnKind != 7)
                type = p2type(returnKind, returnSize, 0);
            else
                type = g_103ea4b8;
            Tuple *table = Tuple::MakeTmpUnary(0x510, g_103ea4b0,
                                               Tuple::MakeIndir(0x4fe, g_103ea4b0, 0, 0, thisArg, 0, 0, 0xff), 0, 0);
            Tuple *base = table->dst;
            RdrTupStackPush(&stack, table);
            top = stack;
            int i = 1;
            Tuple *entry = Tuple::MakeIndir(0x4fe, g_103ea4b0, 0, offset, base, 0, 0, 1);
            Tuple *load = Tuple::MakeTmpUnary(0x50d, g_103ea4b0, entry, Tuple::InsertListAfter, top->tail);
            top->tail = load;
            Tuple *function = load->dst;
            load = Tuple::MakeTmpUnary(0x50d, g_103ea4b0, thisArg, Tuple::InsertListAfter, load);
            top->tail = load;
            Tuple *object = load->dst;
            if (type.bits != g_103ea4b8.bits)
                result = Tuple::MakeTmpReg(type);
            Tuple *call = Tuple::MakeCall(0x545, type, result, function, 0x14, Tuple::InsertListAfter, top->tail);
            top->tail = call;
            call->callee = method->sym->symbol;
            if (result)
                result->sym->definition = call;
            Tuple::AppendSrc(call, object);
            int last = parameters - 1;
            for (; i <= last; i++) {
                char *name = getmem(5, 17);
                sprintf_s(name, 17, "%s%d", "_thunkParam", i);
                Tuple *parameter = WvmMdCreateParam(func, name, i);
                Tuple *copy = Tuple::MakeTmpUnary(0x50d, g_103ea4b0, parameter, Tuple::InsertBefore, top->tail);
                Tuple::AppendSrc(call, copy->dst);
            }
            if (result)
                top->tail = Tuple::MakeReturn(0x528, type, result, Tuple::InsertListAfter, top->tail);
        } else {
            Tuple *table = Tuple::MakeTmpUnary(0x510, g_103ea4b0,
                                               Tuple::MakeIndir(0x4fe, g_103ea4b0, 0, 0, thisArg, 0, 0, 0xff), 0, 0);
            Tuple *base = table->dst;
            RdrTupStackPush(&stack, table);
            top = stack;
            Tuple *target = Tuple::MakeIndir(0x4fe, g_103ea4b0, 0, offset, base, 0, 0, 1);
            top->tail = Tuple::MakeBranch(0x547, 0, target, 0, 0, Tuple::InsertListAfter, top->tail);
            tls_0.flags |= 0x400;
        }
        break;
    }
    case 4:
    default: {                                          // 4 and 6: `this` moves by a displacement kept in the object
        Tuple *displacement = RdrPopArgSrc(&args);
        long offset = (long)displacement->value;
        Tuple::Free(displacement);
        Tuple *delta = RdrPopArgSrc(&args);
        if (!GeneralizedOPthunkx)
            MakePointerSized(delta);
        Tuple *target = RdrPopArgSrc(&args);
        Tuple *extra = RdrPopArgSrc(&args);
        Tuple *baseOffset, *tableOffset;                // of a base that is found through its table
        if (kind == 6) {
            tableOffset = extra;
            baseOffset = RdrPopArgSrc(&args);
            baseOffset->value = -baseOffset->value;
        } else {
            if ((int)extra->value != 0)
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\reader.c", 9452);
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
        if (thisArg->kind != 1 && tls_0.managed) {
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
            if (kind == 6 && tls_0.managed)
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
            __int64 place = baseOffset->value;
            Tuple *indirect = Tuple::MakeIndir(0x4fe, g_103ea4b0, 0, (long)place, adjusted, 0, 0, scale);
            Tuple *table = Tuple::MakeUnary(0x510, g_103ea4b0, scratch, indirect, Tuple::InsertListAfter, adjust);
            Tuple *base = table->dst;
            if (tls_0.managed)
                base->sym->definition = table;
            if (tls_0.managed) {
                Tuple *after = table;
                place = tableOffset->value;
                Tuple *field = Tuple::MakeIndir(0x4fe, intType, 0, (long)place, base, 0, 0, 0xff);
                if (intType.bits != object->type.bits) {
                    after = Tuple::MakeTmpUnary(0x514, object->type, field, Tuple::InsertListAfter, after);
                    field = after->dst;
                }
                after = Tuple::MakeBinary(0x52c, g_103ea4b0, object, object, field, Tuple::InsertListAfter, after);
                Tuple::MakeBinary(0x52c, g_103ea4b0, object, object,
                                  Tuple::MakeIntConst(g_103ea4d4, baseOffset->value + delta->value),
                                  Tuple::InsertListAfter, after);
            } else {
                Tuple::MakeIntrinsic(0xbb7, g_103ea4b0, object, baseOffset, tableOffset, delta, Tuple::InsertListAfter,
                                     table);
            }
        }
        RdrTupStackPush(&stack, first);
        top = stack;
        if ((int)delta->value == 0)
            Tuple::Free(delta);
        else
            top->tail = Tuple::MakeBinary(0x52d, object->type, object, object, delta, Tuple::InsertListAfter, top->tail);
        if (thisArg != object)
            top->tail = Tuple::MakeUnary(0x510, thisArg->type, thisArg, object, Tuple::InsertListAfter, top->tail);
        else if (!(thisArg->operandFlags & 0x40))
            Tuple::Free(thisArg);
        top->tail = Tuple::MakeBranch(0x547, 0, target, 0, 0, Tuple::InsertListAfter, top->tail);
        break;
    }
    }
    *stackPointer = top;
}
