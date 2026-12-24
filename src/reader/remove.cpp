// Removing the base component from a tuple.
enum TyBaseType { TYPE_INT = 1 };
enum TyFEAlign {};
class TupleType {
public:
    unsigned bits;                                   // bits 0..11: the size
    unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
    TupleType(const TupleType &other) : bits(other.bits) {}
private:
    void Init(TyBaseType, unsigned short, TyFEAlign);
};

struct tagSYM {
    char field_0[0x18];
    void *field_18;
};

// Only what this file calls (include/tuple.h does not declare TupleType::Init).
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags, field_e, condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    int field_1c;
    int line;
    tagSYM *sym;                                     // +0x24
    int field_28, field_2c;
    Tuple *src;
    Tuple *dst;                                      // of an indirect operand: its index

    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *replacement);
};
enum { KIND_INDIR = 6 };
Tuple *SduRemoveNoEffectDef(Tuple *leaf);

// A test for one of two kinds that keeps its mask in a local (docs/codegen.md).
static __forceinline int IsSymOrReg(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// Reads through accessors with an assertion (docs/codegen.md).
static __forceinline Tuple *SrcOf(Tuple *t) { __assume(t != 0); return t->src; }
static __forceinline Tuple *NextOf(Tuple *t) { __assume(t != 0); return t->next; }
static __forceinline int HasDef(Tuple *leaf) { return IsSymOrReg(leaf) && leaf->sym->field_18; }

// Whether the address of an indirect operand is made of single definitions only.
static __forceinline int HasSimpleAddress(Tuple *t)
{
    if (SrcOf(t) && !HasDef(SrcOf(t)))
        return 0;
    if (t->dst && !HasDef(t->dst))
        return 0;
    return 1;
}

// @ 0x101e2300 forced conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; reg s29 esi; reg t334 eax
void RdrRemoveBaseComp(Tuple *t)
{
    Tuple *base = t->src->next;
    if (HasDef(base))
        SduRemoveNoEffectDef(base);
    else if (NextOf(t->src)->kind == KIND_INDIR && HasSimpleAddress(NextOf(t->src)))
        SduRemoveNoEffectDef(SrcOf(NextOf(t->src)));
    Tuple::ReplaceSrc(t, t->src->next,
                      Tuple::MakeIntConst(TupleType(TYPE_INT, t->src->next->type.Size(), (TyFEAlign)0), 0));
}
