// build: ltcg /GS
// Finishing an expression on the reader's stack: a large value left in memory gets a copy on the stack, a temporary
// that is only assigned and then loaded from is replaced by the value, and so is one that a pending list ends with.

#include <intrin.h>

struct tagSYMBOL;
struct tagSYMTAB;
struct tagSYM;
enum tagMEMPOOL { POOL_0 };

class TupleType {
public:
    unsigned bits;
    // __forceinline: with a profile that leaves a call cold, `inline` alone is not enough.
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned short Size() const { return bits & 0xfff; }
    __forceinline unsigned BaseType() const { return bits >> 12 & 0x1f; }
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                    // 0x04
    int opcode;
    unsigned char kind;             // 0x0c
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                 // 0x10
    int field_14;
    Tuple *prev;                    // 0x18
    unsigned operandFlags;          // 0x1c
    int line;
    tagSYM *sym;                    // 0x24
    int field_28;
    int field_2c;
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    int field_38;
    unsigned char align;            // 0x3c

    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static void InsertListAfter(Tuple *, Tuple *, Tuple *);
    static Tuple *GetListTail(Tuple *);
    static Tuple *ReplaceDst(Tuple *, Tuple *, Tuple *);
    static void Free(Tuple *);
    static void Unlink(Tuple *);
    static void RemoveDst(Tuple *, Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *AppendDst(Tuple *, Tuple *);
    static Tuple *MakeDataAddr(unsigned long, tagSYM *);
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *MakeExcept(unsigned long, TupleType);
};

struct tagSYM {
    TupleType type;                 // 0x00
    tagSYMBOL *symbol;
    unsigned char kind;             // 0x08
    unsigned char field_9, field_a;
    unsigned char field_b;          // 0x0b
    int field_c, field_10, field_14;
    Tuple *definition;              // 0x18
};

struct tagTUPSTACK {
    tagTUPSTACK *next;
    Tuple *head;
    Tuple *tail;
    unsigned short flags;           // 0x0c  1: list is still to be appended, 0x20: a block copy
    Tuple *list;                    // 0x10
    tagTUPSTACK *prelist;           // 0x14
    tagTUPSTACK *postlist;          // 0x18
};

struct tagNODE {
    int field_0;
    TupleType type;                 // 0x04
    int field_8;
    unsigned short field_c;         // 0x0c
    char field_e[0x22];
    unsigned char align;            // 0x30
    char field_31[0x3c - 0x31];
};

struct tagFUNC {
    char field_0[0x18];
    tagSYMTAB *symtab;              // 0x18
};

struct ThreadState {
    char field_0[0xdca0];
    TupleType pointerType;          // 0xdca0
    char field_dca4[0xdcd0 - 0xdca4];
    tagFUNC *function;              // 0xdcd0
    char field_dcd4[0xdcf4 - 0xdcd4];
    int field_dcf4;                 // 0xdcf4
    char field_dcf8[0xf704 - 0xdcf8];
    tagSYMTAB *symtab;              // 0xf704
    char field_f708[0x108c4 - 0xf708];
    unsigned long size;             // 0x108c4  of the value the current node makes
    char field_108c8[0x108e0 - 0x108c8];
    tagNODE *node;                  // 0x108e0
    char field_108e4[0x123f4 - 0x108e4];
    int wvm;                        // 0x123f4
};
__declspec(thread) ThreadState tls_0;

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern TupleType g_103ea4cc, g_103ea4b8;

Tuple *RdrExtract(tagTUPSTACK *, TupleType, unsigned long, unsigned short, unsigned char);
Tuple *RdrTopStackDst(tagTUPSTACK *, int, TupleType);
void RdrInsertPrelist(tagTUPSTACK *);
void RdrTupStackPush(tagTUPSTACK **, Tuple *);
void RdrMemcpy(tagTUPSTACK **, tagNODE *);
tagSYMBOL *newname(unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long);
tagSYM *SymMakeUserVar(tagSYMBOL *);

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

template<class T> static __forceinline auto Read_prev(T *p) -> decltype(p->prev) { return *(decltype(p->prev) volatile *)&p->prev; }
template<class T> static __forceinline auto Read_dst(T *p) -> decltype(p->dst) { return *(decltype(p->dst) volatile *)&p->dst; }
template<class T> static __forceinline auto Read_sym(T *p) -> decltype(p->sym) { return *(decltype(p->sym) volatile *)&p->sym; }
template<class T> static __forceinline auto Read_src(T *p) -> decltype(p->src) { return *(decltype(p->src) volatile *)&p->src; }
template<class T> static __forceinline auto Read_opcode(T *p) -> decltype(p->opcode) { return *(decltype(p->opcode) volatile *)&p->opcode; }

static __forceinline tagNODE *CurrentNode()
{
    tagNODE *node = *(tagNODE *volatile *)&tls_0.node;
    return node;
}

// Kind masks, kept as values.
static __forceinline int IsOperand(const Tuple *t)
{
    int mask = 1 << t->kind & 0xffe;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline int IsReg(const Tuple *t)
{
    int mask = 1 << t->kind & 6;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline int IsDirect(const Tuple *t)
{
    // The kind first, then the 1: the original shifts a copy of it.
    unsigned char kind = t->kind;
    __assume(t != 0);
    int direct = 1 << kind & 0x1e;
    if (!direct)
        return 0;
    return direct;
}
static __forceinline int IsBlockType(TupleType type)
{
    return type.BaseType() == 6 || type.BaseType() == 7;
}

// The symbol a value is read from, directly or through its address.
static __forceinline tagSYM *SymOf(Tuple *t)
{
    if (t->kind == 2)
        return t->sym;
    if (t->kind == 6) {
        Tuple *address = t->src;
        if (address->kind == 2)
            return address->sym;
    }
    return 0;
}

// Whether t assigns to an operand that is no register set.
static __forceinline int AssignsTo(Tuple *t)
{
    return t->opcode == 0x510 && IsDirect(t->dst);
}

static __forceinline tagTUPSTACK *LastOf(tagTUPSTACK *list)
{
    while (list) {
        if (!list->next)
            return list;
        list = list->next;
    }
    return list;
}

static __forceinline void SwapTop(tagTUPSTACK **stack)
{
    tagTUPSTACK *top = *stack;
    tagTUPSTACK *second = top->next;
    *stack = second;
    top->next = second->next;
    second->next = top;
}

// @ 0x101785a0 open 95% regalloc: with `speed off`, `frame align pad`, `reg from ecx`, `reg address ecx` and `counts entry=1000 @37=1 @38=0 @309=0 @310=1 @313=1 @314=0 bi@269.0=0:0:0 fill` all instructions agree but one: after the test of the opcode the original copies the pointer (`mov edi, eax`), and this reads value->prev again (3 bytes for 2). With `load = prev` c2 propagates the copy and keeps the pointer in edi from the start; no spelling tried (cursor used again, struct, union, array, casts, accessors with an assertion, a volatile home) keeps the copy
void RdrEndOfExpr(tagTUPSTACK *s)
{
    // One slot for both: the original keeps them in the same place.
    union { tagTUPSTACK *stack; unsigned char align; };
    stack = s;
    if (s->flags & 1) {
        Tuple::InsertListAfter(s->tail, s->list, 0);
        s->tail = Tuple::GetListTail(s->list);
        _ReadWriteBarrier();
        s->list = 0;
        s->flags &= ~1;
    }

    if (!(s->flags & 0x20)) {
        Tuple *value = s->tail;
        unsigned long size;
        if (IsOperand(value) && IsBlockType(value->type) && value->operandFlags & 0x100
            && (size = tls_0.size) >= 0x1000 && !tls_0.wvm) {
            tagSYMTAB *symtab = tls_0.symtab;
            tls_0.symtab = tls_0.function->symtab;
            tagSYM *sym = SymMakeUserVar(newname(6, size, 1, POOL_0, 4, 0));
            tls_0.symtab = symtab;
            RdrTupStackPush(&stack, Tuple::MakeDataAddr(0x4fc, sym));
            SwapTop(&stack);
            tagNODE node;
            node.type = sym->type;
            node.align = CurrentNode()->align;
            node.field_c = CurrentNode()->field_c;
            RdrMemcpy(&stack, &node);
            TupleType none = g_103ea4cc;
            _ReadWriteBarrier();
            s = stack;
            RdrTopStackDst(s, 0, none);
            if (tls_0.field_dcf4 && !FWvmSafe.value) {
                Tuple *var = Tuple::MakeTmpVar(tls_0.pointerType);
                tagTUPSTACK *last = LastOf(s->prelist);
                Tuple::AppendDst(last->tail, var);
                Tuple *except = Tuple::MakeExcept(0x577, g_103ea4b8);
                Tuple::AppendSrc(except, var);
                Tuple::InsertListAfter(last->tail, except, 0);
                last->tail = except;
                var->sym->field_b |= 4;
            }
        }
    }

    Tuple *value = s->tail;
    if (IsReg(value) && Read_sym(value)->kind == 3 && Read_prev(value)) {
        Tuple *load, *from, *assign;
        Tuple *prev = value->prev;
        if (Read_opcode(prev) == 0x525 && (load = value->prev, from = Read_dst(load))->kind == 6 && Read_sym(from->src) == Read_sym(value)
            && AssignsTo(Read_prev(load)) && Read_sym((assign = Read_prev(load))->dst) == Read_sym(value)) {
            Tuple *copied = assign->src;
            align = Read_dst(load)->align;
            Tuple *copy = Tuple::Copy(copied, POOL_0);
            Tuple *before = load->prev->prev;
            before->next = 0;
            Tuple::InsertListAfter(before, copy, 0);
            s->tail = copy;
            Tuple *extract = RdrExtract(s, load->type, load->type.Size(), 0, align);
            Tuple *loaded = load->dst;
            Tuple::ReplaceDst(load, loaded, Tuple::Copy(extract, POOL_0));
            Tuple::Free(load->prev);
            Tuple::Free(load->next);
            load->next = 0;
            Tuple::InsertListAfter(extract->prev, load, 0);
            load->next = 0;
            s->tail = load;
            Tuple::Free(extract);
        }
    }

    tagTUPSTACK *last = s->prelist;
    if (!last)
        return;
    while (tagTUPSTACK *next = last->next)
        last = next;
    if (s->head->next == s->tail && IsOperand(s->tail)) {
        tagSYM *sym = SymOf(s->tail);
        if (sym && sym->kind == 3 && !sym->definition) {
            Tuple *t = last->tail;
            if (IsOperand(t))
                t = t->prev;
            if ((t->kind == 0xe || t->kind == 0x12) && t->dst && t->dst->sym == sym) {
                Tuple::RemoveDst(t, t->dst);
                if (t != last->tail) {
                    Tuple::Unlink(last->tail);
                    Tuple::Free(last->tail);
                    last->tail = t;
                }
                Tuple::Unlink(s->tail);
                Tuple::Free(s->tail);
                s->tail = s->head;
                RdrInsertPrelist(s);
            }
        }
    }
}
