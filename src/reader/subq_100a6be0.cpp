// build: ltcg
// RdrAssign (reader.obj): assigns the value below the top of the reader's stack to the lvalue on its top.
#include "accessors.h"
CHECKED_READ(kind)
struct tagBLOCK;
enum tagMEMPOOL { MP_HEAP = 0 };
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned BaseType() const { return bits >> 12 & 0x1f; }
    __forceinline bool IsBlock() const;
    __forceinline unsigned short Size() const { return (unsigned short)(bits & 0xfff); }
};
__forceinline bool TupleType::IsBlock() const
{
    return BaseType() == 6 || BaseType() == 7;
}
class Tuple;
struct tagSYMBOL {
    char field_0[0x1c];
    int size;                                           // 0x1c
};
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;                                  // 0x04
    unsigned char kind;                                 // 0x08
    unsigned char field_9[2];
    unsigned char field_b;                              // 0x0b
    tagSYM *base;                                       // 0x0c
    int field_10[2];
    Tuple *definition;                                  // 0x18
};
class Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    typedef void (*Insert)(Tuple *, Tuple *);
    Tuple *next;                                        // 0x04
    unsigned long opcode;
    unsigned char kind;                                 // 0x0c
    unsigned char flags;
    unsigned char allocationFlags;
    unsigned char condition;
    TupleType type;                                     // 0x10
    int field_14;
    Tuple *prev;                                        // 0x18
    unsigned operandFlags;                              // 0x1c, 0x40: already hangs in an instruction
    union { unsigned short line; unsigned lineAndTag; };    // 0x20
    tagSYM *sym;                                        // 0x24
    int field_28[2];
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34

    __forceinline Tuple(unsigned char k) : kind(k) {}
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static void FreeList(Tuple *);
    static void InsertListAfter(Tuple *, Tuple *);
    static void InsertListAfter(Tuple *, Tuple *, Tuple *);
    static void MarkAsManagedPtrType(Tuple *);
    static void AppendSrcMemRefRegs(Tuple *, Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeTmpMbUnary(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeMbUnary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
};
class OpTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    int field_38[2];
    __forceinline OpTuple() : Tuple(0xc) {}
};
struct tagTUPSTACK {
    tagTUPSTACK *next;                                  // 0x00
    Tuple *head;
    Tuple *tail;                                        // 0x08
    unsigned short flags;                               // 0x0c
    Tuple *list;                                        // 0x10
    tagTUPSTACK *prelist;                               // 0x14
    tagTUPSTACK *postlist;                              // 0x18
};
struct tagNODE {
    int field_0;
    TupleType type;                                     // 0x04
    int field_8;
    unsigned short flags;                               // 0x0c, 0x1000: a managed pointer
    unsigned long size;                                 // 0x10
    char field_14[0x1c];
    unsigned char align;                                // 0x30
};
enum { ENTRY_BITFIELD = 4, ENTRY_ASSIGNED = 0x40 };

struct ReaderState {
    char field_8[0x7fc - 8];                            // the names count from the start of the thread's block
    Tuple *freeOpTuples;                                // 0x7fc
    char field_800[0xdcbc - 0x800];
    unsigned short line;                                // 0xdcbc
    char field_dcbe[0x108c4 - 0xdcbe];
    unsigned long blockSize;                            // 0x108c4
    char field_108c8[0x108e8 - 0x108c8];
    tagTUPSTACK *freeEntries;                           // 0x108e8
    char field_108ec[0x123f4 - 0x108ec];
    int managed;                                        // 0x123f4
};
struct ThreadState {
    char field_0[8];
    ReaderState reader;
};
__declspec(thread) ThreadState tls_0;
// The assertion keeps the pointer a value of its own, so the field is read at an offset from it.
static __forceinline ReaderState *State()
{
    ReaderState *state = &tls_0.reader;
    __assume(state != 0);
    return state;
}

extern TupleType g_103ea4cc, g_103ea4bc;

char *getmem(unsigned, unsigned);
__forceinline void *operator new(unsigned, void *p) { return p; }
extern "C" void *__cdecl memset(void *, int, unsigned);
void __cdecl warning(unsigned, int, ...);
unsigned short *und_namew(tagSYMBOL *, int);
void GCSetPtrRefTuple(Tuple *);
int MdmHoistIntrinsicCalls(unsigned short);
Tuple *RdrTopStackDst(tagTUPSTACK *, int, TupleType);
Tuple *RdrExtract(tagTUPSTACK *, TupleType, unsigned long, unsigned short, unsigned char);
Tuple *RdrAddCvts(Tuple **, TupleType, Tuple **);
void RdrMemcpy(tagTUPSTACK **, tagNODE *);
void RdrBitAssign(tagTUPSTACK **, tagNODE *);
void RdrHoistMbAssign(tagTUPSTACK **);

// The real bodies (0x101e25b0, 0x100bd910): both leave edx alone, and the caller below goes on using it.
__declspec(noinline) int RdrTopStackIsCall(tagTUPSTACK *s)
{
    Tuple *t = s->tail;
    return t != 0 && t->kind == 0xe;
}

// Tuple::InsertListAfter's body, also inlined here: `tail` is the last tuple of the list, if the caller knows it.
static __forceinline void LinkListAfter(Tuple *where, Tuple *list, Tuple *tail)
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
__declspec(noinline) void Tuple::InsertListAfter(Tuple *where, Tuple *list, Tuple *tail)
{
    LinkListAfter(where, list, tail);
}
// Invented: a second caller, so that the link does not fold the constant 0 into InsertListAfter.
void SpliceWithTail(Tuple *where, Tuple *list, Tuple *tail) { Tuple::InsertListAfter(where, list, tail); }

// Whether the kind is one of a set, as the mask itself: returned this way, c2 keeps the full-width `and`
// (docs/codegen.md). The copies of this and of the next templates only differ in how often their branches are taken.
template<int Site> static __forceinline int IsKind(unsigned char kind, int kinds)
{
    int mask = 1 << kind & kinds;
    if (!mask)
        return 0;
    return mask;
}

// Swaps the two entries on the top of the stack.
static __forceinline void SwapTop(tagTUPSTACK **stack)
{
    tagTUPSTACK *top = *stack;
    *stack = top->next;
    top->next = (*stack)->next;
    (*stack)->next = top;
}
// Puts a list behind the code of a stack entry.
static __forceinline void AppendList(tagTUPSTACK *entry, Tuple *list)
{
    LinkListAfter(entry->tail, list, 0);
    entry->tail = list;
}

// The same through the call; the list stays in its register over it.
static __forceinline void AppendListCall(tagTUPSTACK *entry, Tuple *list)
{
    Tuple::InsertListAfter(entry->tail, list, 0);
    entry->tail = list;
}

// RdrTupStackPop (0x10113740), inlined.
static __forceinline Tuple *PopStack(tagTUPSTACK **stack)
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
    s->next = tls_0.reader.freeEntries;
    tls_0.reader.freeEntries = s;
    return list;
}

// RdrTopStackMerge (0x10176540), inlined.
static __forceinline void MergeTop(tagTUPSTACK **stack, Tuple **left, Tuple **right)
{
    *right = RdrTopStackDst(*stack, 0, g_103ea4cc);
    Tuple *tail = (*stack)->tail;
    tagTUPSTACK *pre = (*stack)->prelist;
    (*stack)->prelist = 0;
    tagTUPSTACK *post = (*stack)->postlist;
    (*stack)->postlist = 0;
    Tuple *code = PopStack(stack);
    *left = RdrTopStackDst(*stack, 0, g_103ea4cc);

    tagTUPSTACK *s = *stack;
    tagTUPSTACK *p = s->prelist;
    if (!p) {
        s->prelist = pre;
    } else if (pre) {
        for (; p->next; p = p->next) {
        }
        p->next = pre;
    }
    if (post) {
        s = *stack;
        p = s->postlist;
        s->postlist = post;
        if (p) {
            for (; post->next; post = post->next) {
            }
            post->next = p;
        }
    }
    if (code) {
        Tuple::InsertListAfter((*stack)->tail, code, 0);
        (*stack)->tail = tail;
    }
}

static __forceinline OpTuple *AllocateOpTuple()
{
    Tuple *p = tls_0.reader.freeOpTuples;
    if (p) {
        tls_0.reader.freeOpTuples = p->next;
        memset(p, 0, sizeof(OpTuple));
    } else {
        p = (Tuple *)getmem(0, sizeof(OpTuple));
    }
    __assume(p != 0);
    p->allocationFlags |= 1;
    return ::new(p) OpTuple;
}

// Tuple::UseLeaf: an operand that already hangs in an instruction is copied. The operand to use is a variable of its
// own: the original gives it a register apart from the parameter.
template<int Site> static __forceinline Tuple *UseLeaf(Tuple *leaf)
{
    if (IsKind<Site>(leaf->kind, 0xffe)) {
        Tuple *used = leaf->operandFlags & 0x40 ? Tuple::Copy(leaf, MP_HEAP) : leaf;
        used->operandFlags |= 0x40;
        return used;
    }
    return leaf;
}

// Adds the base and index registers of every memory reference in an operand list to the instruction's sources.
template<int Site> static __forceinline void AppendMemRefRegs(Tuple *t, Tuple *list)
{
    for (; list; list = list->next)
        if (IsKind<Site + 2>(list->kind, 0x60) && !(list->operandFlags & 0x8000))
            Tuple::AppendSrcMemRefRegs(t, list);
}

// Tuple::MakeUnary (0x100da230) for a move, inlined.
static __forceinline Tuple *MakeMove(TupleType type, Tuple *to, Tuple *from, Tuple::Insert insert, Tuple *where)
{
    OpTuple *t = AllocateOpTuple();
    t->flags |= 1;
    t->type = type;
    t->opcode = 0x510;
    t->dst = to = UseLeaf<0>(to);
    t->src = from = UseLeaf<1>(from);
    if (to->type.Size() == from->type.Size() && !to->lineAndTag)
        to->lineAndTag = from->lineAndTag;
    AppendMemRefRegs<0>(t, t->src);
    AppendMemRefRegs<1>(t, t->dst);
    if (insert)
        LinkListAfter(where, t, 0);
    unsigned short line = tls_0.reader.line;            // a local of its own: movzx, as in the original
    t->line = line;
    GCSetPtrRefTuple(t);
    return t;
}

// @ 0x100a6be0 forced 0,1,2,3,4,5,7,8,9,10,11,12,13,14,15,16,17,18,54,55,56,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,38,39,40,41,42,43,47,53,63,44,45,46~,36,37,6,86,58,59,48,49,50,51,52,64,60,61,62,71,69,70,72,73,90~,65,66,78,79,67,68,83,98,100,75,76,93~,77,74,80,81,91,92,94,95,82,99/84,85,87,88,89,57,96,97,101; frame align on; counts entry=23900 fill L2#1=22281/1619 L4#1=1601/18 L5#1=18/0 L14#1=15711/8171 L14#2=7106/1065 L18#1=17036/5781 L21#3=12423/0 L26#1=23834/48 L34#1=22233/1601 L37#1=1601/0 L43#1=11548/10685 L45#2=0/10685 L45#3=10685/0 L51#1=11590/12244 L51#2=0/12244 L53#1=8367/3877 L53#2=0/3877 L53#3=70/3807 L53#4=0/3807 L53#5=3807/0 L53#6=5653/2784; reg t1465 eax; lines docs/forced/100a6be0.txt
void RdrAssign(tagTUPSTACK **stack, tagNODE *node)
{
    if (node->type.IsBlock()) {
        tls_0.reader.blockSize = node->size;
        if (tls_0.reader.blockSize >= 0x1000) {
            if (!(tls_0.reader.managed && RdrTopStackIsCall(*stack))) {
                RdrMemcpy(stack, node);
                (*stack)->flags &= ~ENTRY_ASSIGNED;
                return;
            }
            tls_0.reader.blockSize = 0;
        }
    }
    Tuple *from = RdrTopStackDst(*stack, 0, g_103ea4cc);
    if (Read_kind(from) == 6 && node->type.IsBlock()) {     // the checked read loads the kind into a register
        Tuple *size = Tuple::MakeIntConst(g_103ea4bc, State()->blockSize);
        (*stack)->tail = Tuple::MakeTmpMbUnary(0x525, from->type, from, size, Tuple::InsertListAfter, (*stack)->tail);
    } else {
        if (from->operandFlags & 0x40)
            from = Tuple::Copy(from, MP_HEAP);
        unsigned char kind = from->kind;                    // one load for both tests
        if ((kind == 2 || kind == 6) && (node->flags & 0x1000))
            Tuple::MarkAsManagedPtrType(from);
        AppendList(*stack, from);
    }
    SwapTop(stack);
    if ((*stack)->flags & ENTRY_BITFIELD) {
        RdrBitAssign(stack, node);
        (*stack)->flags &= ~ENTRY_ASSIGNED;
        return;
    }
    RdrExtract(*stack, node->type, node->size, node->flags, node->align);
    Tuple *value, *target;
    MergeTop(stack, &value, &target);
    if (node->type.IsBlock()) {
        Tuple *size = Tuple::MakeIntConst(g_103ea4bc, State()->blockSize);
        (*stack)->tail = Tuple::MakeMbUnary(0x525, target->type, target, value, size, Tuple::InsertListAfter, (*stack)->tail);
        if (MdmHoistIntrinsicCalls(0xac)) {
            RdrHoistMbAssign(stack);
            (*stack)->flags &= ~ENTRY_ASSIGNED;
            return;
        }
    } else {
        if (target->kind == 2) {
            tagSYMBOL *symbol = target->sym->base->symbol;
            if (symbol && symbol->size && symbol->size < target->type.Size())
                warning(1, 0x2e3, und_namew(symbol, 0));
        }
        RdrAddCvts(&value, node->type, &(*stack)->tail);
        (*stack)->tail = MakeMove(target->type, target, value, Tuple::InsertListAfter, (*stack)->tail);
    }
    if (target->kind != 2 && !IsKind<4>(target->kind, 0x180)) {
        if ((Read_kind(value) == 2 && !(IsKind<5>(Read_kind(value), 6) && value->sym->definition)
             && !(value->sym->field_b & 2) && !(value->operandFlags & 0x100)) || (1 << Read_kind(value) & 0x180)) {  // `test`
            value = Tuple::Copy(value, MP_HEAP);
            AppendListCall(*stack, value);
        }
    }
    (*stack)->flags &= ~ENTRY_ASSIGNED;
}
