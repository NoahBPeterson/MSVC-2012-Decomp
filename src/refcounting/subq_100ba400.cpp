// refcounting.obj: builds the reference instruction that stands for a call of a reference-count helper, from the
// call's operands and their definitions.
class Tuple;
struct tagSYMBOL {
    char field_0[0x50];
    unsigned field_50;                                  // 0x50
};
struct tagSYM {
    char field_0[0x18];
    Tuple *definition;                                  // 0x18
};
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *vtable;
    Tuple *next;                                        // 0x04
    unsigned opcode;                                    // 0x08
    unsigned char kind, flags, field_e, condition;      // 0x0c
    TupleType type;                                     // 0x10
    int field_14;
    Tuple *prev;                                        // 0x18
    unsigned operandFlags;                              // 0x1c
    int field_20;
    tagSYM *sym;                                        // 0x24
    int field_28, field_2c;
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34

    static Tuple *MakeTupList(unsigned long opcode, TupleType type);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *AppendDst(Tuple *, Tuple *);
    static int HasVolatile(Tuple *);
    static Tuple *UseLeaf(Tuple *);
    static void ChangeToExtract(Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
    static Tuple *ExtractLeaf(Tuple *, TupleType, unsigned, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *Volatilize(Tuple *, int);
};

class RefCountingOpt {
public:
    static bool IsEnabled();
};

struct RefState { char pad[0x108e8]; bool hasRefs; };
extern __declspec(thread) RefState tls_8;

class RefCounting {
    // noalias: both write through their Tuple ** and keep that address nowhere (their bodies are in subq_10198f40.cpp
    // and subq_1008d130.cpp). On the first it keeps `where` in a register over the call of UseLeaf, as in the original;
    // on the second it gives `srcDef` and `srcLeaf` the original's registers.
    __declspec(noalias) static Tuple *CopySdsuLeaf(Tuple *, Tuple *, Tuple **);
    __declspec(noalias) static Tuple *FindReturnUserVar(Tuple *, Tuple **, bool);
public:
    static Tuple *TryCreateRefInstrFromCall(Tuple *, tagSYMBOL *, Tuple **);
};

// Which helper the callee is; 4, 5 and 6 are the ones handled here. With the word in a local of its own the mask is
// applied anew for every compare, as in the original; `return sym->field_50 & 0x7f;` gives one mask for all of them.
static __forceinline unsigned HelperKind(tagSYMBOL *sym)
{
    unsigned bits = sym->field_50;
    return bits & 0x7f;
}

// The assertion keeps two reads of the same link apart (the arm of helper 5 has both).
static __forceinline Tuple *NextOf(Tuple *t)
{
    Tuple *next = t->next;
    __assume(t != 0);
    return next;
}

// @ 0x100ba400 forced 0,1,37,2,3,4,5,7,9,10,11,15,17,18,20,22,23,28,29,30,32,34,36,12,13,14,6,21,25,31,8,16,19/24,26,27,33,35; frame align pad; conv ?FindReturnUserVar@RefCounting@@CIPAVTuple@@PAV2@PAPAV2@_N@Z dead=2; conv ?ExtractLeaf@Tuple@@SIPAV1@PAV1@VTupleType@@IP6IX00@Z0@Z dead=2,3; tailmerge L32,L38#1 off
Tuple *RefCounting::TryCreateRefInstrFromCall(Tuple *call, tagSYMBOL *sym, Tuple **out)
{
    if (!RefCountingOpt::IsEnabled())
        return 0;
    if (HelperKind(sym) != 4 && HelperKind(sym) != 5 && HelperKind(sym) != 6)
        return 0;

    Tuple *where = *out;
    Tuple *dstDef = 0;
    Tuple *srcDef = 0;
    Tuple *dst;
    Tuple *arg;
    unsigned long opcode;
    if (HelperKind(sym) == 4) {
        opcode = 0x520;
        dst = FindReturnUserVar(call, &srcDef, false);
        arg = NextOf(call->src);
        dstDef = srcDef;
    } else if (HelperKind(sym) == 5) {
        opcode = 0x522;
        dstDef = NextOf(call->src)->sym->definition;
        dst = dstDef->src;
        arg = NextOf(NextOf(call->src));
    } else {
        opcode = 0x521;
        dst = 0;
        arg = NextOf(call->src);
    }
    srcDef = arg->sym->definition;
    Tuple *srcLeaf = srcDef->src;
    if (HelperKind(sym) == 4) {
        if (dst->kind != 2)
            return 0;
    } else if (HelperKind(sym) == 5) {
        if (dst->kind != 3)
            return 0;
    } else if (HelperKind(sym) == 6) {
        if (srcLeaf->kind != 2 && srcLeaf->kind != 3)
            return 0;
    }

    RefState *state = &tls_8;    // the original adds up the address of the state before the store
    state->hasRefs = true;
    Tuple *src = CopySdsuLeaf(srcLeaf, srcDef, &where);
    if (dst)
        dst = CopySdsuLeaf(dst, dstDef, &where);
    if (opcode == 0x521 && src->kind == 3) {
        src = Tuple::UseLeaf(src);
        src->operandFlags &= ~0x40u;
        Tuple::ChangeToExtract(src);
    } else if (opcode == 0x522) {
        Tuple *next = where->next;
        Tuple *use = Tuple::UseLeaf(dst);
        use->operandFlags &= ~0x40u;
        dst = Tuple::ExtractLeaf(use, src->type, 1, Tuple::InsertAfter, where);
        where = next->prev;
    }
    Tuple *list = Tuple::MakeTupList(opcode, dst ? dst->type : src->type);
    if (dst)
        Tuple::AppendDst(list, dst);
    Tuple::AppendSrc(list, src);
    if (opcode == 0x522)
        Tuple::AppendSrc(list, CopySdsuLeaf(dst, dstDef, &where));
    if (Tuple::HasVolatile(list))
        Tuple::Volatilize(list, 0);
    *out = where;
    return list;
}
