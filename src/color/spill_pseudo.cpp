// build: ltcg /Ob1
// Spilling a pseudo-register across a live range (color.obj).
#include "context.h"

struct tagBV { void *head; unsigned char pool; };
struct tagFUNC;
struct tagSYM;

enum GLOBREGLASS_ENUM {
    GRE_CLASS0 = 0
};
enum tagMEMPOOL {
    MEMPOOL_9 = 9
};

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &o) : bits(o.bits) {}
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

struct SymInfo {
    char pad_00[0x10];
    int field_10;               // 0x10
};

struct tagSYM {
    char pad_00[0x08];
    unsigned char kind;         // 0x08
    char pad_09[0x03];
    SymInfo *info;              // 0x0c
    char pad_10[0x08];
    struct Tuple *def;          // 0x18
    char pad_1c[0x04];
    unsigned long bit;          // 0x20
    int size;                   // 0x24
    int offset;                 // 0x28
};

class Tuple {
public:
    char pad_00[0x04];
    Tuple *next;                // 0x04
    char pad_08[0x04];
    unsigned char kind;         // 0x0c
    unsigned char flags;        // 0x0d
    char pad_0e[0x02];
    TupleType type;             // 0x10
    char pad_14[0x04];
    Tuple *prev;                // 0x18
    unsigned int flags2;        // 0x1c
    unsigned short line;        // 0x20
    char pad_22[0x02];
    tagSYM *sym24;              // 0x24
    tagSYM *sym28;              // 0x28
    char pad_2c[0x04];
    Tuple *src;                 // 0x30
    Tuple *dst;                 // 0x34

    static void __fastcall InsertAfter(Tuple *where, Tuple *t);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static Tuple *__fastcall FindReg(Tuple *list, tagSYM *sym);
    static Tuple *__fastcall FindDstSym(Tuple *instr, tagSYM *sym);
    static Tuple *__fastcall MakeTmpVar(TupleType type);
    static Tuple *__fastcall MakeUnary(unsigned long op, TupleType type, Tuple *dst, Tuple *src,
                                       void (__fastcall *fn)(Tuple *, Tuple *), Tuple *where);
    static Tuple *__fastcall MakeTmpUnary(unsigned long op, TupleType type, Tuple *src,
                                          void (__fastcall *fn)(Tuple *, Tuple *), Tuple *where);
    static Tuple *__fastcall Volatilize(Tuple *t, int v);
};

struct tagFUNC {
    char pad_00[0x48];
    unsigned int baseLine;      // 0x48
};

tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
void __fastcall SbvFree(tagBV *bv);
unsigned long __fastcall LoMoveOpcode(TupleType type);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long off);
tagSYM *__fastcall SymMakeTmpReg(TupleType type);
void __fastcall SymSetSyDef(tagSYM *sym, Tuple *def);

extern const int RegClass[];

// From tuple/navigation.cpp: the link sees that the search leaves `reg` in edx.
__declspec(noinline) Tuple *__fastcall Tuple::FindReg(Tuple *list, tagSYM *reg)
{
    while (list) {
        if (list->kind == 1 && list->sym28 == reg)
            break;
        list = list->next;
    }
    return list;
}

// Reads of a tuple through accessors with an assertion in them (`__assume` in a release build).
static __forceinline unsigned char KindOf(Tuple *t)
{
    __assume(t != 0);
    return t->kind;
}

static __forceinline tagSYM *RegOf(Tuple *opr)
{
    __assume(opr->kind == 1);
    return opr->sym28;
}

static __forceinline tagSYM *SymOf(Tuple *opr)
{
    __assume(opr->kind != 0x19);
    return opr->sym24;
}

static __forceinline unsigned short LineOf(Tuple *t)
{
    __assume(t->flags & 1);
    return t->line;
}

// The second test is folded away; the kind is a value of its own until the registers are chosen.
static __forceinline Tuple *NextOf(Tuple *t)
{
    __assume(t != 0);
    return t->next;
}

static __forceinline bool IsInstr(Tuple *t)
{
    __assume(t != 0);
    return (t->flags & 1) != 0;
}

static __forceinline bool IsReg(Tuple *opr)
{
    unsigned char k = opr->kind;
    return k == 1;
}

// Takes the address of the thread's variable: with that a store into it may change what a pointer points to, and the line
// is read again after it, as in the original.
static __forceinline void SetLine(unsigned *slot, unsigned line)
{
    *slot = line;
}

static __forceinline void SetLines(tagFUNC *func, Tuple *t)
{
    SetLine(&((unsigned &)tlsContext.line), LineOf(t));
    if (LineOf(t))
        SetLine(&((unsigned &)tlsContext.sourceLine), LineOf(t) + func->baseLine);
}

static __forceinline int IsUseOf(Tuple *t, tagSYM *sym)
{
    return IsReg(t) && t->sym28 == sym;
}

// The first use of `pseudo` from `instr` on. `instr` is left at its instruction. Without one the result is 0: `none` is the operand variable of the loops
// before, which is 0 by then.
static __forceinline Tuple *FindNextUse(Tuple *&instr, tagSYM *pseudo, Tuple *none)
{
    Tuple *use = none;
    for (; instr; instr = instr->next) {
        if (instr->flags & 1) {
            for (use = instr->src; use; use = use->next) {
                if (IsUseOf(use, pseudo))
                    return use;
            }
        }
    }
    return use;
}

// From `first` on, the uses and definitions of the spilled register become the reloaded one, up to its last use.
static __forceinline void ReplaceRest(Tuple *first, tagSYM *pseudo, tagSYM *newPseudo)
{
    for (Tuple *it = first; it; it = NextOf(it)) {
        if (!IsInstr(it))
            continue;
        for (Tuple *u = it->src; u; u = u->next) {
            if (IsUseOf(u, pseudo)) {
                tagSYM *s24 = u->sym24;
                if (s24->info == pseudo->info &&
                    (s24 == pseudo ||
                     (s24->offset < pseudo->size + pseudo->offset &&
                      pseudo->offset < s24->size + s24->offset))) {
                    Tuple *defOp = Tuple::FindDstSym(pseudo->def, pseudo);
                    tagSYM *tmpReg;
                    if (defOp->type.Size() > u->type.Size())
                        tmpReg = SymMakeTmpReg(defOp->type);
                    else
                        tmpReg = SymMakeTmpReg(u->type);
                    u->sym24 = SymMakeEquiv(tmpReg, u->type, u->type.Size(), 0);
                    defOp->sym24 = SymMakeEquiv(tmpReg, defOp->type, defOp->type.Size(), 0);
                    if (tmpReg->info->field_10 == 0)
                        tmpReg->def = pseudo->def;
                    else
                        SymSetSyDef(tmpReg, pseudo->def);
                }
                u->sym28 = newPseudo;
                if (u->flags2 & 0x4000)
                    return;
            }
        }
        for (Tuple *d = it->dst; d; d = NextOf(d)) {
            if (IsUseOf(d, pseudo))
                d->sym28 = newPseudo;
        }
    }
}

// @ 0x101bb700 forced counts entry=0 fill bi@37.0=0:0:0; speed off
tagSYM *__fastcall SpillPseudo(tagFUNC *func, GLOBREGLASS_ENUM cls, Tuple *t, tagBV *bv)
{
    Tuple *pickedInstr = 0;
    Tuple *pickedDst = 0;
    Tuple *s;
    Tuple *cur;
    Tuple *useInstr;
    tagBV *seen = BvAllocPbv(MEMPOOL_9);
    seen->pool = 9;

    for (s = t->src; s; s = s->next) {
        if (IsReg(s) && RegOf(s)->kind == 3)
            SbvSetBit(seen, RegOf(s)->bit);
    }

    for (cur = t->prev;; cur = cur->prev) {
        if (KindOf(cur) == 0x19)
            break;
        if (cur->flags & 1) {
            for (Tuple *d = cur->dst; d; d = d->next) {
                if (IsReg(d) && RegOf(d)->kind == 3 && RegClass[d->type.BaseType()] == cls &&
                    !SbvTestBit(seen, RegOf(d)->bit)) {
                    pickedInstr = cur;
                    pickedDst = d;
                }
            }
            for (s = cur->src; s; s = s->next) {
                if (IsReg(s) && RegOf(s)->kind == 3)
                    SbvSetBit(seen, RegOf(s)->bit);
            }
        }
    }

    SbvFree(seen);

    tagSYM *pseudo = RegOf(pickedDst);
    useInstr = t->next;
    Tuple *use = FindNextUse(useInstr, pseudo, s);

    TupleType maxType = pickedDst->type;
    unsigned maxSize = pickedDst->type.Size();
    Tuple *reg = Tuple::FindReg(pickedInstr->src, pseudo);
    Tuple *def = reg ? SymOf(reg)->def : 0;
    while (def) {
        if (reg && reg->type.Size() > maxSize) {
            maxType = reg->type;
            maxSize = reg->type.Size();
        }
        reg = Tuple::FindReg(def->src, pseudo);
        if (!reg)
            break;
        def = SymOf(reg)->def;
    }

    pickedDst->sym24 = SymMakeEquiv(pickedDst->sym24, maxType, maxSize, 0);
    Tuple *tmp = Tuple::MakeTmpVar(maxType);

    SetLines(func, pickedInstr);

    Tuple *store = Tuple::MakeUnary(LoMoveOpcode(maxType), maxType, tmp, pickedDst, Tuple::InsertAfter, pickedInstr);
    if (pickedDst->flags2 & 0x100)
        Tuple::Volatilize(store, 0);
    store->src->flags2 |= 0x4000;

    SetLines(func, useInstr);

    Tuple *load = Tuple::MakeTmpUnary(LoMoveOpcode(maxType), maxType, tmp, Tuple::InsertBefore, useInstr);
    load->dst->flags2 |= 0x4000;
    use->sym24 = SymMakeEquiv(SymOf(load->dst), maxType, maxSize, 0);
    tagSYM *newPseudo = SymOf(load->dst);

    ReplaceRest(load->next, pseudo, newPseudo);
    return pseudo;
}
