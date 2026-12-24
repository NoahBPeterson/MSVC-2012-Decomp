// Build a reference instruction from the call operands and their definitions.
class Tuple;
struct tagSYMBOL {
    char field_0[0x50];
    unsigned flags;
    unsigned char Mode() const {
        unsigned mode = flags & 0x7f;
        __assume(mode <= 0x7f);
        return (unsigned char)mode;
    }
};
struct tagSYM {
    char field_0[0x18];
    Tuple *definition;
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
    unsigned char kind, flags, field_e, condition;        // 0x0c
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
    static Tuple *CopySdsuLeaf(Tuple *, Tuple *, Tuple **);
    static Tuple *FindReturnUserVar(Tuple *, Tuple **, bool);
public:
    static Tuple *TryCreateRefInstrFromCall(Tuple *, tagSYMBOL *, Tuple **);
};

// @ 0x100ba400 open 82% regalloc: the copied operands use different stack slots, with the extraction and volatility paths still in the main body
Tuple *RefCounting::TryCreateRefInstrFromCall(Tuple *call, tagSYMBOL *sym, Tuple **out)
{
    if (!RefCountingOpt::IsEnabled())
        return 0;
    if (sym->Mode() != 4 && sym->Mode() != 5 && sym->Mode() != 6)
        return 0;

    Tuple *where = *out;
    Tuple *dstDef = 0;
    Tuple *srcDef = 0;
    Tuple *dst = 0;
    Tuple *arg;
    unsigned long opcode;
    if (sym->Mode() == 4) {
        opcode = 0x520;
        dst = FindReturnUserVar(call, &srcDef, false);
        dstDef = srcDef;
        arg = call->src->next;
    } else if (sym->Mode() == 5) {
        opcode = 0x522;
        arg = call->src->next;
        dstDef = arg->sym->definition;
        dst = dstDef->src;
        arg = arg->next;
    } else {
        opcode = 0x521;
        arg = call->src->next;
    }
    srcDef = arg->sym->definition;
    Tuple *srcLeaf = srcDef->src;
    if (sym->Mode() == 4) {
        if (dst->kind != 2)
            return 0;
    } else if (sym->Mode() == 5) {
        if (dst->kind != 3)
            return 0;
    } else if (sym->Mode() == 6 && srcLeaf->kind != 2 && srcLeaf->kind != 3) {
        return 0;
    }

    RefState *state = &tls_8;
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
