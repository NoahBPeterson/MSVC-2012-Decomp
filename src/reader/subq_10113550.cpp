// build: ltcg
// @ 0x10113550 open 90% frame: with spill k0, corder _rest<_instr$1 and reg _info$1 eax forced two instructions are left: the second loop starts with `mov esi, [ebp-0x10]` (ours: mov esi, eax) and ours loads rest into ebx again after the tests of src; tried counts, speed, prio, the flow sites
// RdrOpPushState (reader.obj): an IL push-state node becomes a PUSHSTATE tuple plus its aux
// block, and the reader's tuple stack is popped for it.

class Tuple;
class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

struct tagSYM {
    char field_0[0xc];
    tagSYM *root;                                       // 0x0c
    tagSYM *nextEquiv;                                  // 0x10
    int field_14;
    Tuple *definition;                                  // 0x18
    char field_1c[8];
    int size;                                           // 0x24
    int offset;                                         // 0x28
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                                        // 0x04
    int opcode;
    unsigned char kind;                                 // 0x0c
    unsigned char flags;                                // 0x0d
    unsigned char field_e, condition;
    TupleType type;                                     // 0x10
    int field_14;
    Tuple *prev;                                        // 0x18
    unsigned operandFlags;                              // 0x1c
    unsigned short line, field_22;
    tagSYM *sym;                                        // 0x24
    int field_28, field_2c;                             // of a constant: its value
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34
    int field_38;
    struct PushStateInfo *info;                         // 0x3c

    static Tuple *MakeExcept(unsigned long code, TupleType type);
    static Tuple *MakeBlock();
    static void Free(Tuple *t);
    static void FreeList(Tuple *t);
    static Tuple *Copy(Tuple *t, int pool);
    static Tuple *AppendSrc(Tuple *t, Tuple *a, Tuple *b);
    static Tuple *AppendSrc(Tuple *a, Tuple *b);
    static Tuple *MakeTmpReg(TupleType type);
    static void InsertListAfter(Tuple *where, Tuple *list);
    static void InsertListAfter(Tuple *where, Tuple *list, Tuple *tail);
};

struct tagNODE {
    char pad_0[0x2c];
    int field_2c;
};
struct tagTUPSTACK {
    tagTUPSTACK *next;                                  // 0x00
    Tuple *head, *tail;                                 // 0x04, 0x08
    int field_c;
    Tuple *list;                                        // 0x10
    tagTUPSTACK *prelist;                               // 0x14
    tagTUPSTACK *postlist;                              // 0x18
};
// What a PUSHSTATE tuple has at +0x3c.
struct PushStateInfo {
    Tuple *code;                                        // 0x00
    int field_4;
    int kind;                                           // 0x08: the lowest three bits
    int field_c;
    unsigned char flags;                                // 0x10
};

struct ReaderState {
    char field_0[0x108bc];
    unsigned long field_108bc;
    char field_108c0[0x20];
    tagTUPSTACK *freeStacks;                            // 0x108e0
};
struct ThreadBlock { int field_0[2]; ReaderState state; };
// Defined here, so that the link puts it at the start of the thread's block.
__declspec(thread) ThreadBlock tls_0;

extern TupleType g_103ea4bc, g_103ea4cc;
void *getmem(unsigned pool, unsigned size);
Tuple *RdrTupStackGen(tagTUPSTACK *, Tuple *);

// Its body stands in reader/tuple_stack.cpp. It is here because the linked caller knows that the address it passes
// is not kept: the stack slot of the local is used again after the call.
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
    s->next = tls_0.state.freeStacks;
    tls_0.state.freeStacks = s;
    return list;
}
Tuple *RdrTopStackDst(tagTUPSTACK *, int, TupleType);
void RdrExtract(tagTUPSTACK *, TupleType, unsigned long, unsigned short, unsigned char);

// Its body stands in sym/setdef.cpp. It is here because the linked caller keeps the tuple in edx over the call.
__declspec(noinline) void SymSetSyDef(tagSYM *sym, Tuple *def)
{
    for (tagSYM *s = sym->root; s; s = s->nextEquiv)
        if (s == sym || (s->offset < sym->size + sym->offset && sym->offset < s->size + s->offset))
            s->definition = def;
}

static __forceinline PushStateInfo *Info(Tuple *t)
{
    __assume(t != 0);
    return t->info;
}

static __forceinline int IsSymLeaf(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// The original reads the fields again for each test here; volatile keeps the reads apart.
static __forceinline Tuple *Definition(Tuple *t)
{
    tagSYM *sym = *(tagSYM *volatile *)&t->sym;
    return *(Tuple *volatile *)&sym->definition;
}

static __forceinline int HasFlaggedDefinition(Tuple *t)
{
    tagSYM *sym = t->sym;
    if (*(Tuple *volatile *)&sym->definition == 0)
        return 0;
    return (*(Tuple *volatile *)&sym->definition)->flags & 0x80 || Definition(t)->src->flags & 0x80;
}

static __forceinline int IsZero(Tuple *t)
{
    return *(volatile unsigned char *)&t->kind == 7 && *(__int64 *)&t->field_28 == 0;
}

// `and`, then a compare of the low byte: the original does not fold the two.
static __forceinline unsigned char InfoKind(PushStateInfo *info)
{
    unsigned kind = info->kind & 7;
    __assume(kind < 8);
    return kind;
}

static __forceinline unsigned long CurrentOpcode()
{
    ReaderState *state = &tls_0.state;
    __assume(state != 0);
    return state->field_108bc;
}

void __fastcall RdrOpPushState(tagTUPSTACK **stack, tagNODE *node)
{
    tagTUPSTACK *rest = *stack;
    tagTUPSTACK *top = rest;
    Tuple *instr = Tuple::MakeExcept(0x579, g_103ea4bc);
    instr->info = (PushStateInfo *)getmem(0, sizeof(PushStateInfo) + 8);
    Info(instr)->kind = node->field_2c;

    Tuple *head = Tuple::MakeBlock();
    Tuple *tail = head;
    tagTUPSTACK *p;
    for (p = top->prelist; p; RdrTupStackPop(&p))
        tail = RdrTupStackGen(p, tail);
    top->prelist = 0;
    tail = RdrTupStackGen(top, tail);
    for (p = top->postlist; p; RdrTupStackPop(&p))
        tail = RdrTupStackGen(p, tail);
    top->postlist = 0;
    RdrTupStackPop(&rest);
    if (head->next) {
        Info(instr)->code = head;
    } else {
        Info(instr)->code = 0;
        Tuple::Free(head);
    }
    if (Info(instr)->code)
        Info(instr)->code->prev = 0;

    Tuple *value = RdrTopStackDst(rest, 0, g_103ea4cc);
    top = rest;
    if (value->operandFlags & 0x40)
        value = Tuple::Copy(value, 0);
    if (value->kind == 6)
        instr->src = Tuple::AppendSrc(instr, value->src);
    else
        instr->src = Tuple::AppendSrc(instr, value);
    Tuple *src = instr->src;
    instr->type = src->type;
    PushStateInfo *info = Info(instr);
    if (InfoKind(info) == 2
        && ((src->flags & 0x80)
            || (IsSymLeaf(src) && HasFlaggedDefinition(src))
            || IsZero(src)))
        info->flags |= 1;
    instr->dst = Tuple::MakeTmpReg(instr->src->type);
    SymSetSyDef(instr->dst->sym, instr);
    instr->dst->operandFlags |= 0x40;
    Tuple::InsertListAfter(top->tail, instr, 0);
    top->tail = instr;
    if (value->kind == 6) {
        RdrExtract(top, value->type, CurrentOpcode(), 0, 0xff);
        value->src = 0;
        Tuple::Free(value);
    }
    *stack = top;
}
