// build: ltcg
// RdrProcessMbArg (reader.obj): the argument of a call that takes a value of many bytes (tagTUPSTACK::tail->src). The
// value is moved or copied from where the intrinsic that makes it leaves it.
#include <intrin.h>
#include <string.h>

struct tagSYMTAB;
struct tagSYM;
struct tagFUNC;
enum tagMEMPOOL { POOL_0 };

class TupleType {
public:
    unsigned bits;
    // __forceinline: with a profile that leaves a call cold, `inline` alone is not enough.
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned Size() const { return bits & 0xfff; }
};

struct TupleInfo {
    char field_0[0x10];
    unsigned char field_10;         // 0x10
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                    // 0x04
    int opcode;
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d  1: an instruction
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                 // 0x10
    int field_14;
    Tuple *prev;                    // 0x18
    int field_1c;
    int line;
    tagSYM *sym;                    // 0x24
    __int64 value;                  // 0x28
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    int field_38;
    TupleInfo *info;                // 0x3c
    int field_40, field_44;
    unsigned short intrinNum;       // 0x48

    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static void InsertListAfter(Tuple *, Tuple *, Tuple *);
    static void InsertListAfter(Tuple *, Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *ReplaceDst(Tuple *, Tuple *, Tuple *);
    static void RemoveDst(Tuple *, Tuple *);
    static void RemoveSrc(Tuple *, Tuple *);
    static Tuple *MakeDataAddr(unsigned long, tagSYM *);
    static Tuple *MakeUserAddr(struct tagSYMBOL *);
    static Tuple *MakeTmpReg(TupleType);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIndir(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *, unsigned, unsigned char);
    static void ChangeToSym(Tuple *);
};

// A signature: the length and the bytes.
#pragma pack(push, 1)
struct Signature {
    int length;                     // 0x00
    char bytes[1];                  // 0x04
};
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;                 // 0x20  0x2000000: has a signature
    char field_24[0x55 - 0x24];
    Signature *signature;           // 0x55
};
#pragma pack(pop)

struct tagSYM {
    TupleType type;                 // 0x00
    tagSYMBOL *symbol;              // 0x04
    unsigned char kind;             // 0x08
    char field_9[3];
    tagSYM *base;                   // 0x0c
    tagSYM *nextEquiv;              // 0x10
    int field_14;
    Tuple *definition;              // 0x18
    char field_1c[0x30 - 0x1c];
    unsigned char align;            // 0x30
};

struct tagTUPSTACK {
    tagTUPSTACK *next;
    Tuple *head;
    Tuple *tail;
    unsigned short flags;
    Tuple *list;                    // 0x10
    tagTUPSTACK *prelist;           // 0x14
    tagTUPSTACK *postlist;          // 0x18
};

struct tagFUNC {
    char field_0[0x18];
    tagSYMTAB *symtab;              // 0x18
};

struct ThreadState {
    char field_0[0xdcd0];
    tagFUNC *function;              // 0xdcd0
    char field_dcd4[0x123f4 - 0xdcd4];
    int wvm;                        // 0x123f4
};
__declspec(thread) ThreadState tls_0;

extern const unsigned long SymAddressOpcode[];

int MdmHoistIntrinsicCalls(unsigned short);
tagSYMBOL *newnametab(tagSYMTAB *, unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long, unsigned char);
char *getmem(unsigned, unsigned);
Tuple *RdrAddCvts(Tuple **, TupleType, Tuple **);
Tuple *SduRemoveNoEffect(Tuple *, int);
Tuple *RdrFindDefSymFromTheInstr(Tuple *, tagSYM *);
void RdrMergePrelists(tagTUPSTACK *);
void SymSetSyDef(tagSYM *, Tuple *);

// The real body (0x100bd910): it keeps its second argument in edx, and the caller below goes on using it.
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
// Invented: a second caller, so that the link does not fold the constant 0 into InsertListAfter.
void SpliceWithTail(Tuple *where, Tuple *list, Tuple *tail) { Tuple::InsertListAfter(where, list, tail); }

// The body of src/mdmisc/hoistintrinsics.cpp: it leaves edx alone, and the caller below relies on that.
__declspec(noinline) int MdmHoistIntrinsicCalls(unsigned short intrinsic)
{
    switch (intrinsic) {
    case 0xa3: case 0xa4:
    case 0x34b: case 0x34c:
    case 0x737: case 0x738:
    case 0x73e: case 0x73f:
    case 0x741:
        return 1;
    case 0xa5: case 0xa6: case 0xa7: case 0xaa:
    case 0x34d: case 0x34e: case 0x34f:
        return tls_0.wvm;
    case 0xde:
        return tls_0.wvm == 0;
    }
    return 0;
}

// Reads a field again each time, as the original does where a plain read would be shared.
#define FRESH_READ(field) \
    template<class T> static __forceinline auto Read_##field(T *p) -> decltype(p->field) \
    { \
        _ReadWriteBarrier(); \
        return p->field; \
    }
FRESH_READ(next)
FRESH_READ(kind)
FRESH_READ(definition)
FRESH_READ(sym)
FRESH_READ(src)

// Kind mask of the register operands, kept as a value.
static __forceinline int IsReg(const Tuple *t)
{
    int mask = 1 << Read_kind(t) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline tagSYMTAB *CurrentSymtab()
{
    char *state = (char *)&tls_0 + 8;
    __assume(state != 0);
    return (*(tagFUNC **)(state + 0xdcd0 - 8))->symtab;
}

static __forceinline unsigned short Number(Tuple *t)
{
    unsigned short number = t->intrinNum;
    __assume(t != 0);
    return number;
}

enum { INTRIN_DE = 0xde, INTRIN_BA0 = 0xba0 };

// The definition of the symbol an operand names.
static __forceinline Tuple *DefOf(Tuple *t)
{
    return t->sym->definition;
}

static __forceinline int IsIntrinsic(Tuple *t, unsigned short number)
{
    if (t->opcode != 0x553)
        return 0;
    unsigned short intrin = Number(t);
    return intrin == number || intrin == INTRIN_BA0;
}

// @ 0x1018f0a0 open 94% regalloc: c2 shares the address of arg->next here (`lea esi, [ecx+4]`), the original reads through arg each time; with `cse L28#1 off` it does too, but no spelling of `arg = arg->next` gave that without other losses (accessors, a variable for the second operand, source again). With that line and the padding the leaf is still in edx and a constant 1 in ebx, where the original has the leaf in ebx and 0 in edx. A barrier before the last test of `def` stops c2 from splitting that join; the body of MdmHoistIntrinsicCalls is here because edx stays live across it
void RdrProcessMbArg(tagTUPSTACK *s, tagFUNC *)
{
    Tuple *top = s->tail;
    Tuple *arg = top->src;
    Tuple *third = Read_next(arg)->next;
    unsigned intrin;
    *(volatile unsigned *)&intrin = INTRIN_DE;  // stored for good, so that the tests below compare with memory
    Tuple *source = third->next ? Read_next(arg) : arg;
    tagTUPSTACK *stack;
    Tuple *call;
    if (MdmHoistIntrinsicCalls(INTRIN_DE)) {
        for (stack = s->prelist; stack; stack = stack->next) {
            call = stack->tail;
            if (IsIntrinsic(call, (unsigned short)intrin))
                break;
        }
        if (!stack)
            call = top;
    } else {
        call = DefOf(DefOf(source->next)->src);
    }

    int inPlace;
    if (third->next) {
        if (DefOf(arg)->src->value == 1)
            inPlace = 1;
        else
            inPlace = 0;
        arg = Read_next(arg);
    } else {
        inPlace = 0;
    }

    Tuple *from;
    if (Number(call) == INTRIN_DE) {
        if (MdmHoistIntrinsicCalls(INTRIN_DE))
            from = Tuple::Copy(call->dst, POOL_0);
        else
            from = Tuple::MakeUserAddr(newnametab(CurrentSymtab(), 6, call->dst->type.Size(), 1, POOL_0, 4, 0, 0));
    } else {
        from = DefOf(call->src)->src;
    }

    if (tls_0.wvm) {
        tagSYMBOL *symbol = DefOf(call->src->next)->src->sym->symbol;
        if (symbol->flags & 0x2000000) {
            Signature *old = symbol->signature;
            Signature *copy = (Signature *)getmem(0, old->length + 3);
            memcpy(copy->bytes, old->bytes + 1, old->length - 1);
            copy->length = old->length - 1;
            symbol = from->sym->symbol;
            symbol->flags |= 0x2000000;
            symbol->signature = copy;
        }
    }

    Tuple *target;
    if (Number(call) == INTRIN_DE)
        target = DefOf(call->src->next)->src;
    else
        target = call->dst;
    tagSYM *targetSym = target->sym;

    if (Number(call) == (unsigned short)intrin) {
        Tuple *value;
        if (Number(call) == INTRIN_DE)
            value = Tuple::MakeDataAddr(SymAddressOpcode[from->sym->kind], from->sym);
        else
            value = Tuple::Copy(from, POOL_0);
        if (MdmHoistIntrinsicCalls(Number(call))) {
            RdrAddCvts(&value, target->type, &stack->tail);
            stack->tail = Tuple::MakeUnary(0x510, target->type, target, value, Tuple::InsertListAfter, stack->tail);
        } else {
            Tuple *where = DefOf(call->src->next)->prev;
            RdrAddCvts(&value, target->type, &where);
            Tuple::MakeUnary(0x510, target->type, target, value, Tuple::InsertBefore, DefOf(call->src->next));
        }
        if (MdmHoistIntrinsicCalls(Number(call))) {
            Tuple::RemoveDst(call, call->dst);
            SduRemoveNoEffect(call, 1);
        }
    }

    int copied = 0;
    Tuple *ref = DefOf(arg);
    Tuple *leaf = Read_src(ref);
    Tuple *def = 0;
    if (IsReg(leaf) && Read_definition(leaf->sym)) {
        def = Read_definition(leaf->sym);
        if (def->opcode == 0x579) {
            def->info->field_10 |= 1;
            leaf = def->src;
        }
    } else if (IsReg(leaf) && Read_sym(leaf)->kind == 3) {
        def = RdrFindDefSymFromTheInstr(ref, leaf->sym);
        if (!def) {
            RdrMergePrelists(s);
            def = RdrFindDefSymFromTheInstr(s->prelist->tail, leaf->sym);
            if (def->opcode == 0x545 && def->next && def->next->opcode == 0x54e) {
                Tuple::InsertListAfter(s->tail, s->prelist->head->next, 0);
                s->prelist = 0;
                s->tail = def->next;
                copied = 1;
            }
        }
        if (def->opcode == 0x579) {
            def->info->field_10 |= 1;
            leaf = def->src;
            copied = 1;
        } else {
            leaf = Read_src(ref);
        }
    }
    _ReadWriteBarrier();                        // keeps the paths together here
    if (def) {
        if (!copied) {
            Tuple *reg = Tuple::MakeTmpReg(def->dst->type);
            reg->sym->definition = def;
            Tuple::ReplaceDst(def, def->dst, reg);
        }
        Tuple::RemoveSrc(ref, ref->src);
        leaf = def->dst;
    }

    if (!inPlace && MdmHoistIntrinsicCalls(INTRIN_DE)) {
        Tuple *indir = Tuple::MakeIndir(0x4fe, top->dst->type, 0, 0, leaf, 0, 0, targetSym->align);
        Tuple::InsertListAfter(s->tail, indir, 0);
        s->tail = indir;
    } else if ((inPlace && !def) || copied) {
        Tuple *copy = Tuple::Copy(leaf, POOL_0);
        Tuple::InsertListAfter(s->tail, copy, 0);
        s->tail = copy;
    } else {
        s->tail = def;
    }

    if (top->next) {
        SduRemoveNoEffect(top, 1);
    } else {
        Tuple *last = SduRemoveNoEffect(top, 1);
        if (last != s->tail) {
            s->tail = last;
            Tuple *copy = Tuple::Copy(def->dst, POOL_0);
            Tuple::InsertListAfter(s->tail, copy, 0);
            s->tail = copy;
        }
    }

    if (tls_0.wvm && inPlace) {
        Tuple *t = s->tail;
        if (t->flags & 1 && t->dst) {
            t = t->dst;
            if (IsReg(t) && DefOf(t)) {
                Tuple::ChangeToSym(t);
                tagSYM *sym = t->sym;
                if (!sym->base->nextEquiv)
                    sym->definition = 0;
                else
                    SymSetSyDef(sym, 0);
            }
        }
    }
}
