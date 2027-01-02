// build: ltcg
// @ 0x10113550 forced 0,4,8,9,11,12,13,15,17,18,27,29,14,16,28,19,20,21,24,10,22,23,26,1,5/2,3,6,7,25; spill k0; spill k128
// RdrOpPushState (reader.obj): an IL push-state node becomes a PUSHSTATE tuple plus its aux
// block, and the reader's tuple stack is popped for it.
#include "context.h"
#include "symbol.h"

enum tagMEMPOOL { POOL_0 };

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

extern TupleType g_103ea4bc, g_103ea4cc;
char *getmem(unsigned pool, unsigned size);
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
    s->next = tlsContext.freeStacks;
    tlsContext.freeStacks = s;
    return list;
}
Tuple *RdrTopStackDst(tagTUPSTACK *, int, TupleType);
Tuple *RdrExtract(tagTUPSTACK *, TupleType, unsigned long, unsigned short, unsigned char);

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
    return (PushStateInfo *)t->field_3c;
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

static __forceinline unsigned char Kind(Tuple *t) { __assume(t != 0); return t->kind; }
static __forceinline int IsZero(Tuple *t)
{
    return Kind(t) == 7 && *(__int64 *)&t->field_28 == 0;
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
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state->tls_108c4;
}

void __fastcall RdrOpPushState(tagTUPSTACK **stack, tagNODE *node)
{
    tagTUPSTACK *rest = *stack;
    tagTUPSTACK *top = rest;
    Tuple *instr = Tuple::MakeExcept(0x579, g_103ea4bc);
    instr->field_3c = (int)getmem(0, sizeof(PushStateInfo) + 8);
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

    TupleType type = g_103ea4cc;
    top = *(tagTUPSTACK *volatile *)&rest;
    Tuple *value = RdrTopStackDst(top, 0, type);
    if (value->operandFlags & 0x40)
        value = Tuple::Copy(value, POOL_0);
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
