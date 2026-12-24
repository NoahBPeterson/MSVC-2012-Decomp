// build: ltcg
// Copies of address values into variables of their own, and numbers for the symbols the points-to analysis follows.
struct tagSYM;
class Tuple;
typedef void (__fastcall *Insert)(Tuple *, Tuple *);

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    unsigned short Size() const { return bits & 0xfff; }
};

struct tagSYM {
    TupleType type;
    char field_4[4];
    unsigned char kind;
    tagSYM *base;                                   // 0xc
    tagSYM *equiv;                                  // 0x10
    int field_14;
    Tuple *def;                                     // 0x18
    char field_1c[8];
    unsigned long size;                             // 0x24
    long offset;                                    // 0x28
    char field_2c[0x10];
    unsigned index;                                 // 0x3c
    char field_40[0x10];
    unsigned char flags;                            // 0x50
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind, flags;
    TupleType type;                                 // 0x10
    char field_14[0x10];
    tagSYM *sym;                                    // 0x24
    char field_28[8];
    Tuple *src, *dst;                               // 0x30

    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeMbUnary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeTmpVar(TupleType);
    static void InsertBefore(Tuple *, Tuple *);
};
extern TupleType g_103fa594;

// Also written as 0x101137a0 in src/sym/setdef.cpp, which counts: the link sees here that it leaves edx alone.
__declspec(noinline) void SymSetSyDef(tagSYM *sym, Tuple *def)
{
    for (tagSYM *s = sym->base; s; s = s->equiv)
        if (s == sym || (s->offset < (long)(sym->size + sym->offset) && sym->offset < (long)(s->size + s->offset)))
            s->def = def;
}

// Makes `dst = src`: a block copy when the type is an aggregate, else a plain one.
// @ 0x10235210 forced frame align on
extern "C" __declspec(noinline) Tuple *sub_10235210(Tuple *, Tuple *dst, Tuple *src, Insert insert, Tuple *where)
{
    TupleType type = dst->type;
    if (type.BaseType() == 6 || type.BaseType() == 7)
        return Tuple::MakeMbUnary(0x525, type, dst, src, Tuple::MakeIntConst(g_103fa594, src->type.Size()), insert, where);
    return Tuple::MakeUnary(0x510, type, dst, src, insert, where);
}

// Copies `src` into a new variable and gives back the copy.
// @ 0x102352a0 exact
extern "C" __declspec(noinline) Tuple *sub_102352a0(Tuple *instr, Tuple *src, Insert insert, Tuple *where)
{
    Tuple *tmp = Tuple::MakeTmpVar(src->type);
    Tuple *copy = sub_10235210(instr, tmp, src, insert, where);
    if (!tmp->sym->base->equiv)
        tmp->sym->def = copy;
    else
        SymSetSyDef(tmp->sym, copy);
    return copy;
}

// The two calls Preprocess makes: they fix `insert` and show that `instr` is not read.
void PreprocessCopies(Tuple *t, Tuple *leaf)
{
    t->src = sub_102352a0(t, t->src, Tuple::InsertBefore, t)->dst;
    t->dst = sub_102352a0(t, leaf, Tuple::InsertBefore, t)->dst;
}

// The call of sub_10235210 in CleanupEHStates, with the same insert.
void CleanupCopy(Tuple *t, Tuple *dst, Tuple *src)
{
    t->src = sub_10235210(t, dst, src, Tuple::InsertBefore, t);
}

struct DPCState { char field_0[0x44]; unsigned nextIndex; };
DPCState *sub_102342d0();
int sub_10234a20(tagSYM *);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
struct tagSYMWALKDATA { tagSYM **slot; Tuple *leaf; Tuple *instr; };

// The leaf's kind, if it is one that names a symbol. The local keeps the `and`, which the original has.
static __forceinline int SymbolKind(Tuple *leaf)
{
    int mask = (1 << leaf->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline void NumberSym(tagSYM *sym)
{
    sym->index = sub_102342d0()->nextIndex;
    sub_102342d0()->nextIndex++;
}

// Numbers a symbol that can hold an address, and for a block copy the parts of the target such symbols are copied to.
// @ 0x10235590 exact
void sub_10235590(tagSYMWALKDATA *walk)
{
    tagSYM *sym = *walk->slot;
    if (sub_10234a20(sym) && !sym->def && !sym->index)
        NumberSym(sym);
    Tuple *instr = walk->instr;
    Tuple *leaf = walk->leaf;
    if ((instr->flags & 1) && instr->opcode == 0x525) {
        Tuple *src = instr->src;
        if (leaf == instr->dst && leaf->kind != 6 && src->kind != 6 &&
            !(SymbolKind(leaf) && leaf->sym->def)) {
            tagSYM *from = src->sym;
            tagSYM *to = leaf->sym;
            tagSYM *base = to->base;
            for (tagSYM *part = from->base; part; part = part->equiv) {
                if (part->offset >= from->offset &&
                    (long)(part->size + part->offset) <= (long)(from->size + from->offset) && sub_10234a20(part)) {
                    tagSYM *copy = SymMakeEquiv(to, part->type, part->size, part->offset - from->offset);
                    if (!copy->index)
                        NumberSym(copy);
                }
            }
            if (base != base->base && (base->flags & 8))
                base->base->flags |= 8;
        }
    }
    if (leaf->kind == 3)
        leaf->sym->base->flags |= 8;
}
