// build: /O2
// Tuple::AppendSrc: append an operand to a tuple's source list (tuple.obj).
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9;
    unsigned char flags;            // 0x40: holds a reference the garbage collector follows
};

// The names of tuple.h; three of the callees are not declared there.
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind;
    unsigned char flags;
    char field_e[2];
    unsigned type;
    char field_14[4];
    Tuple *prev;
    unsigned operandFlags;
    char field_20[4];
    tagSYM *sym;
    tagSYM *reg;
    char field_2c[4];
    Tuple *src;
    Tuple *dst;

    static Tuple *UseLeaf(Tuple *t);
    static Tuple *GetListTail(Tuple *t);
    static Tuple *GetListTailBeforeVolatilePas(Tuple *t);
    static void AppendSrcMemRefRegs(Tuple *t, Tuple *memref);
    static Tuple *__fastcall AppendSrc(Tuple *t, Tuple *src);
};

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

// The mask in a local, returned by value, keeps the full-width `and` of the original (docs/codegen.md).
static __forceinline int LeafKindMask(Tuple *t)
{
    int mask = (1 << t->kind) & 0xffe;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int MemRefKindMask(Tuple *t)
{
    int mask = (1 << t->kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool IsAuxiliary(Tuple *t)
{
    return (LeafKindMask(t) && (t->operandFlags & 0x80)) || t->kind == 0xb || t->kind == 0xa;
}

// The loop stands in a helper of its own: its end then sets the null result again, as in the original.
static __forceinline Tuple *LastBeforeAuxiliary(Tuple *list)
{
    while (list) {
        Tuple *following = list->next;
        if (!following || IsAuxiliary(following))
            return list;
        list = list->next;
    }
    return 0;
}

// Tuple::GetListTailBeforeAuxiliaries (operand_walks.cpp), in line here.
static __forceinline Tuple *TailBeforeAuxiliaries(Tuple *list)
{
    Tuple *tail;
    if (!list || IsAuxiliary(list))
        tail = 0;
    else
        tail = LastBeforeAuxiliary(list);
    return tail;
}

// @ 0x100bebc0 forced 0,1,2,14,15,3,22,23,24,28,29,7,8,9,10,13,16,33,37,38,34,35,36,41,42,43,47,48,44,45,46,49,50,30,31,32,39,40,17,18,25,4,5,6,11,12,19,20,26,27,21; lines docs/forced/100bebc0.txt
Tuple *Tuple::AppendSrc(Tuple *t, Tuple *src)
{
    Tuple *leaf = LeafKindMask(src) ? UseLeaf(src) : src;
    Tuple *rest = t->src;
    Tuple *after;
    if ((LeafKindMask(leaf) && (leaf->operandFlags & 0x80)) || leaf->kind == 0xb || leaf->kind == 0xa) {
        if (t->kind == 0xe && (leaf->kind != 0xb || !(leaf->operandFlags & 0x100)))
            after = GetListTailBeforeVolatilePas(rest);
        else
            after = GetListTail(rest);
    } else if (t->kind == 0xe && KindOf(leaf) == 1 && leaf->reg && leaf->reg->kind == 1) {
        after = GetListTailBeforeVolatilePas(rest);
    } else {
        after = TailBeforeAuxiliaries(rest);
    }
    if (after) {
        rest = after->next;
        after->next = leaf;
    } else {
        t->src = leaf;
    }
    if (MemRefKindMask(leaf) && !(leaf->operandFlags & 0x8000))
        AppendSrcMemRefRegs(t, leaf);
    if (rest) {
        Tuple *next;
        while ((next = leaf->next) != 0)
            leaf = next;
        leaf->next = rest;
        return leaf;
    }
    return leaf;
}
