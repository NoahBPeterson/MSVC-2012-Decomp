// build: ltcg
// @ 0x1008c6d0 forced 0,2,4,5,19,20,21,32,33,6,8,9,10,12,13,18,1,14,15,16,17,3,7,11,22,23,25,26,27,29,30,31,24/28
// RdrRegenTupVal (reader.obj): the value on top of the tuple stack as an operand of its own. A value that a symbol
// is defined by is computed again; one with side effects goes into a temporary first.
struct tagSYM;
struct tagBLOCK;
class Tuple;
enum tagMEMPOOL { DefaultPool = 0 };
typedef void (*InsertFn)(Tuple *, Tuple *);

class TupleType {
public:
    unsigned bits;                                  // bits 0..11: the size, bits 12..16: the base type
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short Size() const { return bits & 0xfff; }
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    unsigned char field_e;                          // 0x0e
    unsigned char condition;                        // 0x0f
    TupleType type;                                 // 0x10
    int field_14;                                   // 0x14
    Tuple *prev;                                    // 0x18
    unsigned char operandFlags;                     // 0x1c
    char field_1d[7];
    tagSYM *sym;                                    // 0x24
    int field_28[2];
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34

    static unsigned char QuerySideEffectHelper(Tuple *, unsigned char);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static void InsertListAfter(Tuple *, Tuple *);
    static void InsertListAfter(Tuple *, Tuple *, Tuple *);
    static void Unlink(Tuple *);
    static void Free(Tuple *);
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeMbUnary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, InsertFn, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, InsertFn, Tuple *);
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;                             // 0x08: 3 is a temporary
    char field_9[2];
    unsigned char flags;                            // 0x0b
    char field_c[0xc];
    Tuple *definition;                              // 0x18
};

struct tagTUPSTACK {
    tagTUPSTACK *next;
    Tuple *head;                                    // 0x04
    Tuple *tail;                                    // 0x08
};

extern TupleType g_103ea4bc;
Tuple *SduReplicateDeftree(Tuple *, Tuple *, Tuple **, Tuple **);

// Its body stands in tuple/splice.cpp. It is here because the linked caller keeps the tuple in ecx over the call.
__declspec(noinline) void Tuple::Unlink(Tuple *t)
{
    if (t->prev)
        t->prev->next = t->next;
    if (t->next)
        t->next->prev = t->prev;
    t->prev = 0;
    t->next = 0;
}

// The form `if (int mask = ...)` keeps `and` (not `test`) without giving the mask a stack slot.
static __forceinline int IsOperand(Tuple *t)
{
    if (int mask = (1 << t->kind) & 0xffe)
        return mask;
    return 0;
}

static __forceinline int IsSymLeaf(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline tagSYM *BaseSym(Tuple *t)
{
    return t->kind == 6 ? t->src->sym : t->sym;
}

Tuple *RdrRegenTupVal(tagTUPSTACK *stack)
{
    Tuple *instr = 0;
    Tuple *value = stack->tail;
    if (!IsOperand(value)) {
        instr = value;
        value = value->dst;
    }
    Tuple *base = value;
    if (value->kind == 6)
        base = value->src;
    if (IsSymLeaf(base) && base->sym->definition) {
        Tuple *first, *last;
        value = SduReplicateDeftree(value, instr, &first, &last);
        Tuple::InsertListAfter(last, value, 0);
        if (BaseSym(value)->kind != 3 || BaseSym(value)->definition)
            return first;
        Tuple *old = stack->tail;
        if (IsOperand(old)) {
            stack->tail = old->prev;
            Tuple::Unlink(old);
            if (!(old->operandFlags & 0x40))
                Tuple::Free(old);
        }
        Tuple::InsertListAfter(stack->tail, first, 0);
        stack->tail = value;
    } else if ((base->kind == 2 && base->sym->flags & 2) || Tuple::QuerySideEffectHelper(value, 1)) {
        Tuple *old;
        if (IsOperand(stack->tail)) {
            old = stack->tail;
            stack->tail = old->prev;
            Tuple::Unlink(old);
        } else {
            old = 0;
        }
        Tuple *temp = Tuple::MakeTmpVar(value->type);
        if (value->type.BaseType() == 6 || value->type.BaseType() == 7)
            stack->tail = Tuple::MakeMbUnary(0x525, value->type, temp, value,
                Tuple::MakeIntConst(g_103ea4bc, value->type.Size()), Tuple::InsertListAfter, stack->tail);
        else
            stack->tail = Tuple::MakeUnary(0x510, value->type, temp, value, Tuple::InsertListAfter, stack->tail);
        value = temp;
        if (old && !(old->operandFlags & 0x40))
            Tuple::Free(old);
    }
    return Tuple::Copy(value, DefaultPool);
}
