// build: ltcg
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void _WriteBarrier();
#pragma intrinsic(_WriteBarrier)

struct tagFUNC;
struct tagBLOCK;
struct tagSYM;

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    union { Tuple *prev; Tuple *ud_link; };
    union { tagBLOCK *block; unsigned operandFlags; };
    unsigned short line;
    unsigned short field_22;
    union { int field_24; tagSYM *sym; };
    union {
        struct {
            union { int field_28; tagSYM *reg; };
            union { int field_2c; tagSYM *indirectSym; };
        };
        unsigned __int64 value;
    };
    Tuple *src;
    Tuple *dst;
    int field_38;
    union { unsigned char field_3c; Tuple *condSetterList; };
    int field_40;
    int field_44;
    unsigned short field_48;
    unsigned short field_4a;

    static Tuple *FindSrcSym(Tuple *t, tagSYM *sym);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static void Remove(Tuple *t, int how);
    static Tuple *AppendSrc(Tuple *a, Tuple *b);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *nw);
    static Tuple *PrependSrc(Tuple *t, Tuple *a);
    static void SwapSrcs(Tuple *t);
    static Tuple *UnlinkSrc(Tuple *t, Tuple *src);
};

struct tagSYM {
    char pad_0[0xc];
    tagSYM *home;
    char pad_10[8];
    Tuple *def;
    char pad_1c[8];
    int size;
    int offset;
    char pad_2c[0x64 - 0x2c];
};

// The thread's block up to the table of physical registers. A struct, defined here, so that the member keeps the
// original's offset in this file's own link.
struct RegisterTls {
    char pad_0[0x113f4];
    tagSYM *volatile regs;  // 0x113f4; volatile: the original reads it again for the second operand
};
__declspec(thread) RegisterTls tls_0;

unsigned long MapOpcode(unsigned long op);
void LoMakeCmpAdjacent(Tuple *a, Tuple *b);

// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}

// Reading a field through a small inline accessor with an assertion: c2 keeps
// each result as a value of its own, so equal reads are not merged.
static __forceinline Tuple *NextOf(Tuple *p) { Tuple *next = p->next; __assume(next != 0); return next; }
static __forceinline unsigned char KindOf(Tuple *p) { unsigned char kind = p->kind; __assume(p != 0); return kind; }
static __forceinline Tuple *SrcOf(Tuple *p) { Tuple *inner = p->src; __assume(p != 0); return inner; }
static __forceinline Tuple *DstOf(Tuple *t) { Tuple *result = t->dst; __assume(t != 0); return result; }
static __forceinline __int64 ValueOf(Tuple *t) { __assume(t != 0); __int64 value = t->value; return value; }
static __forceinline Tuple *ReadNext(Tuple *p) { Tuple *next = p->next; __assume(p != 0); return next; }
static __forceinline tagSYM *SymOf(Tuple *p) { __assume(p != 0); return p->sym; }
// The physical register table entry the add-with-carry rewrite gives both operands.
static __forceinline tagSYM *Reg353() { tagSYM *reg = &tls_0.regs[353]; __assume(reg != 0); return reg; }

// The first source operand that shares storage with a symbol (src/tuple/findsrcsym.cpp). Its body stands here because
// MscAddWithCarry keeps the symbol in edx over the calls in its loop: the link knows that this function leaves it alone.
__declspec(noinline) Tuple *Tuple::FindSrcSym(Tuple *t, tagSYM *sym)
{
    Tuple *leaf;
    for (leaf = t->src; leaf; leaf = leaf->next)
        if ((1 << leaf->kind) & 6) {
            tagSYM *s = leaf->sym;
            if (s == sym || (s->home == sym->home &&
                             (s->offset < sym->size + sym->offset && sym->offset < s->size + s->offset)))
                break;
        }
    return leaf;
}

// @ 0x101a2330 forced 0,1,2,3,4,60,61,5,6,11,12,13,14~,7,8,9,15,16,17,18,24,25,26,10,23/19,20,21,22,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; cse L26#2 off; cse L26#5 off; cse L26#8 off; cse L26#11 off; reg _cc$1 cl; reg _p$1 edi; corder _src$1 < _def$1 < _dst$1; reg _x$1 esi; reg _rest$1 ecx; copyprop L102#17 off; reg t836 eax; reg t822 eax; reg t826 edx
int MscAddWithCarry(tagFUNC *, tagBLOCK *, Tuple *t, Tuple **pp)
{
    Tuple *dst = t->dst;
    if (!In(dst->kind, 6))
        return 0;
    tagSYM *dstSym = dst->sym;
    if (!dstSym->def)
        return 0;
    Tuple *src = t->src;
    Tuple *def = src->sym->def;
    unsigned base = def->type.BaseType();
    if (!In(base, 0x1e))
        return 0;
    if (base != 2)
        return 0;
    if (KindOf(NextOf(src)) != 7)
        return 0;
    _ReadWriteBarrier();  // the original reads the operand again
    Tuple *x = src->next;
    __assume(x != 0);
    if (KindOf(NextOf(x)) != 7)
        return 0;

    unsigned char cc = t->field_3c;
    if (!((cc == 3 && ValueOf(ReadNext(src)) == 1 && ValueOf(ReadNext(x)) == 0) ||
          // (no code: without the barrier c2 sends a failed first pair straight to the return; the original tests on)
          (_WriteBarrier(), cc == 6 && ValueOf(ReadNext(src)) == 0 && ValueOf(ReadNext(x)) == 1)))
        return 0;

    Tuple *found = 0;
    Tuple *p;
    for (p = t->next; p; p = p->next) {
        if (!(p->flags & 1))
            continue;
        if (Tuple::FindSrcSym(p, dstSym))
            break;
        if (!found && (p->opcode == 3 || p->opcode == 0x52c))
            found = p;
    }
    // (the original does not test p here either)
    if (p->opcode != 0x52c && p->opcode != 3 && p->opcode != 0x114)
        return 0;

    if (found) {
        Tuple *d = found->dst;
        if (!In(d->kind, 6) || !d->sym->def)
            return 0;
        if (!Tuple::FindSrcSym(p, d->sym))
            return 0;
    }
    if (p->opcode == 0x114) {
        Tuple *s = p->src;
        if (s->opcode != 0x4ff)
            return 0;
        if (s->operandFlags & 0xf)
            return 0;
        if (s->field_38 != 0)
            return 0;
    }
    if (!found)
        found = p;
    Tuple::UnlinkSrc(t, src);
    LoMakeCmpAdjacent(found, def);
    src->reg = Reg353();
    Tuple *defDst = def->dst;
    defDst->reg = Reg353();
    int oldOp = found->opcode;
    found->opcode = MapOpcode(2);
    if (found != p) {
        Tuple *n = Tuple::MakeUnary(0x510, p->type, p->dst, found->dst, Tuple::InsertBefore, p);
        if (In(KindOf(DstOf(p)), 6) && DstOf(p)->sym->def)
            n->dst->sym->def = n;
        Tuple::Remove(p, 0);
        Tuple::AppendSrc(found, src);
    } else {
        Tuple *n = p->next;
        Tuple *a;
        if (n && oldOp != 0x114 && (n->opcode == 3 || n->opcode == 0x52c) &&
            In(found->dst->kind, 6) && found->dst->sym->def &&
            (a = Tuple::FindSrcSym(n, p->dst->sym)) != 0) {
            // The operand of p that is not t's result takes the place of p's result in n.
            Tuple *b = Tuple::FindSrcSym(p, SymOf(dst));
            Tuple *other = SrcOf(p);
            if (b == other)
                other = other->next;
            Tuple::AppendSrc(n, src);
            Tuple::ReplaceSrc(n, a, other);
            n->opcode = MapOpcode(2);
            Tuple::Remove(p, 0);
            *pp = n;
        } else {
            Tuple::AppendSrc(found, src);
            Tuple *ps = p->src;
            Tuple *c = Tuple::FindSrcSym(p, dst->sym);
            if (ps->kind == 5) {
                Tuple *rest = ps->src;
                if (c == rest)
                    rest = ps->dst;
                Tuple::ReplaceSrc(p, ps, rest);
                Tuple::PrependSrc(p, Tuple::MakeIntConst(p->type, 0));
            } else {
                ps = c;
                Tuple::ReplaceSrc(p, ps, Tuple::MakeIntConst(p->type, 0));
            }
            // Both arms are the same and c2 joins them, so the inner test leaves no code. It is needed for the bytes: a
            // read of ps after both branches above keeps ps one variable, and c another one that is copied to it.
            if (p->src->kind == 7) {
                if (ps)
                    Tuple::SwapSrcs(p);
                else
                    Tuple::SwapSrcs(p);
            }
        }
    }
    Tuple::Remove(t, 0);
    return 1;
}
