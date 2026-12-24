// SduRemoveNoEffectLeaf (sdsu.obj): removes a leaf that is used as a statement, with the tree it is the root of. A
// leaf with a side effect stays, as the source of an assignment to a temporary.
#include <intrin.h>

class Tuple;

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

struct tagSYM {
    TupleType type;
    int field_4;
    unsigned char kind;                             // +8
    unsigned char pad_9;
    unsigned char pad_a;
    unsigned char flags;
    tagSYM *home;                                   // +0xc
    int field_10;
    int field_14;
    Tuple *def;                                     // +0x18
};

class Tuple {
public:
    void *vtable;                                   // +0
    Tuple *next;                                    // +4
    int opcode;                                     // +8
    unsigned char kind;                             // +0xc
    unsigned char flags;                            // +0xd
    unsigned char field_e;                          // +0xe
    unsigned char condition;                        // +0xf
    TupleType type;                                 // +0x10
    int field_14;                                   // +0x14
    union { Tuple *prev; Tuple *ud_link; };          // +0x18
    union { void *block; unsigned operandFlags; };   // +0x1c
    int line;                                       // +0x20
    union { tagSYM *sym; int field_24; };            // +0x24
    union { tagSYM *reg; int field_28; };            // +0x28
    union { int field_2c; tagSYM *indirectSym; };    // +0x2c
    union { Tuple *src; Tuple *base; };              // +0x30
    union { Tuple *dst; Tuple *index; };             // +0x34

    static unsigned char QuerySideEffectHelper(Tuple *, unsigned char);
    static void Unlink(Tuple *);
    static void Free(Tuple *);
    static void InsertListAfter(Tuple *, Tuple *);
    static void InsertListAfter(Tuple *, Tuple *, Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *MakeTmpReg(TupleType);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeExcept(unsigned long, TupleType);
    static Tuple *MakeMbUnary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *,
                              void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *,
                            void (__fastcall *)(Tuple *, Tuple *), Tuple *);
};

Tuple *SduRemoveNoEffectDef(Tuple *);
extern TupleType g_103f336c;

static __forceinline bool IsTree(Tuple *leaf)
{
    return ((1 << leaf->kind) & 6) && leaf->sym->def != 0;
}

// @ 0x10184b50 forced 0,1,2,3,5,15,20,25,16,17,18,6,7,8,9,12,13,14,19/4,10,11,21,22,23,24; reg _base$1 edi
Tuple *SduRemoveNoEffectLeaf(Tuple *leaf)
{
    unsigned char effect = Tuple::QuerySideEffectHelper(leaf, 1);
    Tuple *prev = leaf->prev;
    if (!effect) {
        // volatile: the original keeps prev on the stack while its register holds the base below
        Tuple *volatile saved = prev;
        if (prev)
            prev->next = leaf->next;
        if (leaf->next)
            leaf->next->prev = leaf->prev;
        leaf->prev = 0;
        leaf->next = 0;
        Tuple *tree = leaf;
        if (leaf->kind == 6) {
            Tuple *base = *(Tuple *volatile *)&leaf->src;
            if ((!base || IsTree(base)) && (!leaf->dst || IsTree(leaf->dst)) && base)
                tree = base;
            prev = saved;
        }
        if (IsTree(tree)) {
            if (tree->sym->def == prev)
                prev = SduRemoveNoEffectDef(tree);
            else
                SduRemoveNoEffectDef(tree);
        }
        Tuple::Free(leaf);
        return prev;
    }
    Tuple::Unlink(leaf);
    if (leaf->type.BaseType() == 6 || leaf->type.BaseType() == 7) {
        Tuple *assign = Tuple::MakeMbUnary(0x525, leaf->type, Tuple::MakeTmpReg(leaf->type), leaf,
                                           Tuple::MakeIntConst(g_103f336c, (int)((unsigned short)leaf->type.bits & 0xfff)),
                                           Tuple::InsertListAfter, prev);
        Tuple *except = Tuple::MakeExcept(0x577, leaf->type);
        Tuple::AppendSrc(except, assign->dst);
        assign->dst->sym->def = assign;
        Tuple::InsertListAfter(assign, except, 0);
        return except;
    }
    return Tuple::MakeUnary(0x510, leaf->type, Tuple::MakeTmpVar(leaf->type), leaf, Tuple::InsertListAfter, prev);
}
