// Canonicalising the operation of a minimum or maximum (opcode 0x552) whose constants stand in an address, and
// reverting that.
struct tagBV;
struct tagSYM;
class Tuple;

class TupleType {
public:
    unsigned bits;                  // 0..11: size, 12..16: base type
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;                // +8
    unsigned char kind;             // +0xc
    TupleType type;                 // +0x10
    char pad_14[0x10];
    tagSYM *sym;                    // +0x24
    union {
        __int64 value;              // +0x28
        unsigned offset;            // +0x28
    };
    Tuple *src;                     // +0x30
    Tuple *dst;                     // +0x34
    char pad_38[4];
    unsigned char align;            // +0x3c

    static void ChangeToExtract(Tuple *t);
    static void ChangeToAddress(Tuple *t);
    static Tuple *ChangeLeafType(Tuple *t, TupleType type);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *AppendSrc(Tuple *t, Tuple *src);
    static void RemoveSrc(Tuple *t, Tuple *src);
    static Tuple *UnlinkDst(Tuple *t, Tuple *dst);
    static Tuple *ReplaceDst(Tuple *t, Tuple *old, Tuple *dst);
    static Tuple *ReplaceAndUnlinkDst(Tuple *t, Tuple *old, Tuple *dst);
    static void Remove(Tuple *t, int how = 0);
    static Tuple *MakeTmpReg(TupleType type);
    static void InsertAfter(Tuple *where, Tuple *t);
    static Tuple *MakeIndir(unsigned long opcode, TupleType type, tagSYM *sym, long offset, Tuple *base, Tuple *index,
                            unsigned displacement, unsigned char align);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
};

struct SymDecl {
    char pad_0[0x10];
    void *field_10;
};
struct tagSYM {
    char pad_0[0xc];
    SymDecl *decl;                  // +0xc
    char pad_10[8];
    Tuple *def;                     // +0x18: the one instruction that sets it
};
struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;                   // +0x1c
    Tuple *last;                    // +0x20
};
struct BlockList {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    char pad_0[8];
    BlockList *blocks;
};

void SymSetSyDef(tagSYM *sym, Tuple *t);

extern unsigned g_103e7930;             // the type of a 32-bit integer
extern unsigned g_103e7934;             // the type of an address
extern __declspec(thread) unsigned tls_dca0;    // the type of an address here
#define AS_TYPE(bits) (*(TupleType *)&(bits))

enum { KIND_ADDRESS = 3, KIND_INDIR = 6, KIND_INT_CONST = 7 };

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}
static __forceinline Tuple *Next(Tuple *t) { __assume(t != 0); return t->next; }
// These read the field again each time, as the original does.
static __forceinline Tuple *NextAgain(Tuple *t) { return *(Tuple *volatile *)&t->next; }
static __forceinline tagSYM *SymAgain(Tuple *t) { return *(tagSYM *volatile *)&t->sym; }
static __forceinline Tuple *Src(Tuple *t) { __assume(t != 0); return t->src; }
static __forceinline __int64 IntValue(Tuple *t) { Tuple *c = t; __assume(c != 0); return c->value; }
static __forceinline tagSYM *Sym(Tuple *t) { __assume(t != 0); return t->sym; }
static __forceinline Tuple *Def(tagSYM *s) { __assume(s != 0); return s->def; }
static __forceinline unsigned char Align(Tuple *t) { unsigned char n = t->align; __assume(t != 0); return n; }

// A register or symbol operand.
static __forceinline int IsSymLeaf(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline void SetDef(Tuple *leaf, Tuple *instr)
{
    if (IsSymLeaf(leaf) && leaf->sym->def) {
        tagSYM *sym = leaf->sym;
        if (!sym->decl->field_10)
            sym->def = instr;
        else
            SymSetSyDef(sym, instr);
    }
}

static __forceinline int IsWord(TupleType &type)
{
    unsigned base = (type.bits >> 12) & 0x1f;
    if (base == 5)
        return 1;
    int mask = (1 << base) & 0x1e;
    if (mask)
        return 1;
    if ((unsigned short)(type.bits & 0xfff) > (unsigned short)(g_103e7934 & 0xfff))
        return 0;
    return 1;
}

// @ 0x1018af30 forced 0,1,2,21,22,3,4,6,7,8,9,19,20,10,11,12,13,14,15,17,18,16/5; reg t662 edx; reg t671 ecx; reg t669 ecx; reg base#2 esi; reg next ebx; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; reg s747 ecx; reg s750 ecx; reg s754 ecx
void GoptCanonicalizeMinMaxOpquestion(tagFUNC *func)
{
    Tuple *end = func->blocks->last->last;
    Tuple *next;
    for (Tuple *t = func->blocks->first->first->next; t != end; t = next) {
        next = t->next;
        if (t->opcode != 0x512 || !IsWord(t->type))
            continue;
        if (t->src->kind != KIND_INDIR)
            continue;
        Tuple *base = t->src->src;
        if (!IsSymLeaf(base) || !Def(Sym(base)) || Def(Sym(base))->opcode != 0x552)
            continue;
        Tuple *op = Def(SymAgain(base));
        if (KindOf(Next(Src(op))) != KIND_ADDRESS || KindOf(Next(Next(Src(op)))) != KIND_ADDRESS)
            continue;
        Tuple::ChangeToExtract(Next(Src(op)));
        Tuple::ChangeToExtract(Next(Next(Src(op))));
        Tuple::ChangeLeafType(Next(Src(op)), t->type);
        Tuple::ChangeLeafType(Next(Next(Src(op))), t->type);
        op->type = t->type;
        Tuple::AppendSrc(op, Tuple::MakeIntConst(AS_TYPE(g_103e7930), t->src->offset));
        Tuple::AppendSrc(op, Tuple::MakeIntConst(AS_TYPE(g_103e7930), Align(t->src)));
        Tuple *old = op->dst;
        SetDef(Tuple::ReplaceDst(op, old, Tuple::UnlinkDst(t, t->dst)), op);
        Tuple::Remove(t);
    }
}

// @ 0x1018eb30 open 88% regalloc: with frame align pad, counts entry=1000 fill, speed off, recalc k0#1 off (the zero kept in esi) and 14 reg lines, what differs besides the block order is one copy: the original keeps `offset` in edx, copies it to eax and reads the displacement there after edx took offset->next. A second variable for either (four spellings) is merged with the first, copyprop off does not keep it, and a forced split goes through the stack
void GoptRevertMinMaxOpquestion(tagFUNC *func)
{
    Tuple *end = func->blocks->last->last;
    Tuple *next;
    for (Tuple *t = func->blocks->first->first->next; t != end; t = next) {
        next = t->next;
        if (t->opcode != 0x552)
            continue;
        Tuple *src = t->src;
        if (!NextAgain(Next(Next(src))) || KindOf(Next(Next(Next(src)))) != KIND_INT_CONST)
            continue;
        Tuple::ChangeToAddress(NextAgain(src));
        Tuple::ChangeToAddress(Next(Next(Src(t))));
        Tuple::ChangeLeafType(Next(Src(t)), AS_TYPE(tls_dca0));
        Tuple::ChangeLeafType(Next(Next(Src(t))), AS_TYPE(tls_dca0));
        t->type = AS_TYPE(tls_dca0);
        Tuple *offset = Next(Next(Next(Src(t))));
        __int64 align = NextAgain(offset)->value;
        __int64 displacement = offset->value;
        Tuple::RemoveSrc(t, NextAgain(offset));
        Tuple::RemoveSrc(t, Next(Next(Next(Src(t)))));
        Tuple *dst = t->dst;
        Tuple *address = Tuple::ReplaceAndUnlinkDst(t, dst, Tuple::MakeTmpReg(AS_TYPE(tls_dca0)));
        tagSYM *sym = address->sym;
        if (!sym->decl->field_10)
            sym->def = t;
        else
            SymSetSyDef(sym, t);
        Tuple *indir = Tuple::MakeIndir(0x4fe, dst->type, 0, 0, address, 0, (unsigned)displacement, (unsigned char)align);
        SetDef(dst, Tuple::MakeUnary(0x512, dst->type, dst, indir, Tuple::InsertAfter, t));
    }
}
