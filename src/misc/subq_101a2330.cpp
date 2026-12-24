// @ 0x101a2330 open 93% regalloc: with conv dead=1 on Tuple::Remove and spill k1 forced the calls agree; t and dst get other registers (the original has t in edx and dst, then src, in ebx), the original copies x to eax before each 64-bit compare, reads the found symbol's def through eax, and has the 0x89e4 as an immediate twice; the block order is not searched yet
// build: ltcg
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct tagFUNC;
struct tagBLOCK;
struct tagSYM;

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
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
    char pad[0x18];
    Tuple *def;
    char pad2[0x64 - 0x1c];
};

// volatile: the original reads it again for the second operand.
extern __declspec(thread) tagSYM *volatile tls_113f4;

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
static __forceinline Tuple *DstOf(Tuple *p) { __assume(p != 0); return p->dst; }
static __forceinline __int64 ValueOf(Tuple *p) { __assume(p != 0); return p->value; }
static __forceinline tagSYM *SymOf(Tuple *p) { __assume(p != 0); return p->sym; }
// The physical register table entry the add-with-carry rewrite gives both operands.
static __forceinline tagSYM *Reg353() { tagSYM *p = &tls_113f4[353]; __assume(p != 0); return p; }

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
    Tuple *x = NextOf(src);
    if (KindOf(NextOf(x)) != 7)
        return 0;

    _ReadWriteBarrier();
    unsigned char cc = t->field_3c;
    if (!((cc == 3 && ValueOf(x) == 1 && ValueOf(NextOf(x)) == 0) ||
          (cc == 6 && ValueOf(x) == 0 && ValueOf(NextOf(x)) == 1)))
        return 0;

    Tuple *found = 0;
    Tuple *p;
    for (p = t->next; p; p = p->next) {
        if (!(p->flags & 1))
            continue;
        if (!Tuple::FindSrcSym(p, dstSym)) {
            if (!found && (p->opcode == 3 || p->opcode == 0x52c))
                found = p;
            continue;
        }
        if (p->opcode != 0x52c && p->opcode != 3 && p->opcode != 0x114)
            return 0;
        break;
    }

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
    tagSYM *reg = Reg353();
    src->reg = reg;
    def->dst->reg = Reg353();
    int oldOp = found->opcode;
    found->opcode = MapOpcode(2);
    if (found != p) {
        Tuple *n = Tuple::MakeUnary(0x510, p->type, p->dst, found->dst, Tuple::InsertBefore, p);
        if (In(DstOf(p)->kind, 6) && DstOf(p)->sym->def)
            n->dst->sym->def = n;
        Tuple::Remove(p, 0);
        Tuple::AppendSrc(found, src);
        return 1;
    }

    Tuple *n = p->next;
    if (n && oldOp != 0x114 && (n->opcode == 3 || n->opcode == 0x52c)) {
        Tuple *d2 = found->dst;
        if (In(d2->kind, 6) && d2->sym->def) {
            Tuple *a = Tuple::FindSrcSym(n, p->dst->sym);
            if (a) {
                Tuple *b = Tuple::FindSrcSym(p, SymOf(dst));
                if (b == p->src) {
                    Tuple *s = p->src->next;
                    Tuple::AppendSrc(n, src);
                    Tuple::ReplaceSrc(n, a, s);
                    n->opcode = MapOpcode(2);
                    Tuple::Remove(p, 0);
                    *pp = n;
                    return 1;
                }
                Tuple::AppendSrc(p->src, src);
                Tuple *ps = p->src;
                Tuple *c = Tuple::FindSrcSym(p, dst->sym);
                if (ps->kind == 5 && c == ps->src) {
                    Tuple::ReplaceSrc(p, ps, ps->dst);
                    Tuple::PrependSrc(p, Tuple::MakeIntConst(p->type, 0));
                } else {
                    Tuple::ReplaceSrc(p, c, Tuple::MakeIntConst(p->type, 0));
                    if (p->src->kind == 7)
                        Tuple::SwapSrcs(p);
                }
                Tuple::Remove(t, 0);
                return 1;
            }
        }
    }
    return 1;
}
