// Batch 48: functions of lower.obj, lur.obj and mdmisc.obj.
#include "tuple.h"

// A symbol. Only the fields these functions read are named.
struct tagSYM {
    char field_0[4];
    tagSYM *symbol;                                 // 4  the next symbol of the class
    int field_8;                                    // 8
    tagSYM *root;                                   // 0xc
    int field_10;                                   // 0x10
    int field_14;                                   // 0x14
    Tuple *field_18;                                // 0x18
    int field_1c;                                   // 0x1c
    int field_20;                                   // 0x20
    int field_24;                                   // 0x24
    int field_28;                                   // 0x28
};

// The pool of register assignments at the end of LoProcessArgs.
struct LowerPool {
    char pad_0[0xa4];
    int field_a4;                                   // 0xa4
};

// The compiler's thread state, as far as these functions reach into it.
struct TlsBlock {
    char pad_0[0xb918];
    tagSYM *field_b918;                             // 0xb918
    char pad_b91c[0xdccc - 0xb91c];
    LowerPool *field_dccc;                          // 0xdccc
    char pad_dcd0[0x116bc - 0xdcd0];
    int field_116bc;                                // 0x116bc
    char pad_116c0[0x11968 - 0x116c0];
    int field_11968;                                // 0x11968
};
extern __declspec(thread) TlsBlock tls_0;

extern int g_103fa6fc, g_103fa7b8;

Tuple *__fastcall LoLoadArgIntoReg(Tuple *t, Tuple *arg, Tuple *def, int n);
Tuple *__fastcall FindDstSym(Tuple *t, tagSYM *sym);
void __fastcall Remove(Tuple *t);
void __fastcall RemoveSrc(Tuple *t, Tuple *src);
Tuple *__fastcall MakePhysReg(unsigned reg, unsigned a, unsigned b, unsigned c);
Tuple *__fastcall MakeIndir(unsigned long op, TupleType type, tagSYM *sym, long off, Tuple *a, Tuple *b,
                            unsigned n, unsigned char cc);
unsigned long __fastcall LoMoveOpcode(TupleType type);
Tuple *__fastcall MakeUnary(unsigned long op, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
bool __fastcall LoRemoveArgIfDead(Tuple *t);
void __fastcall SymSetSyDef(tagSYM *sym, Tuple *t);
int __fastcall LoTrulySmallMB(Tuple *t);
void __fastcall InsertAfter(Tuple *where, Tuple *t);

// The two words of a tuple's 64-bit field (field_28, field_2c) as one value.
static __forceinline __int64 TupValue(Tuple *t)
{
    return *(__int64 *)&t->field_28;
}

// The kind of a tuple that has a symbol: kinds 1 and 2.
static __forceinline int KindMask(Tuple *t)
{
    return (1 << t->kind) & 6;
}

// A symbol whose value is known: its class byte is 13 and value points to the constant.
struct ValueSymbol {
    char field_0[8];
    unsigned char symbolClass;                      // 8
    char field_9[0x2c - 9];
    Tuple *value;                                   // 0x2c
};

// Checked reads, as the original's accessors do them: the assertion keeps two reads of one field apart.
static __forceinline Tuple *SrcOf(Tuple *t) { __assume(t != 0); return t->src; }
static __forceinline Tuple *DstOf(Tuple *t) { __assume(t != 0); return t->dst; }
static __forceinline Tuple *NextOf(Tuple *t) { __assume(t != 0); return t->next; }
static __forceinline unsigned char KindOf(Tuple *t) { __assume(t != 0); return t->kind; }
static __forceinline tagSYM *RegOf(Tuple *t) { __assume(t != 0); return (tagSYM *)t->field_28; }
static __forceinline ValueSymbol *ValueSymOf(Tuple *t) { __assume(t != 0); return (ValueSymbol *)t->field_24; }
static __forceinline Tuple *ConstantOf(ValueSymbol *s) { __assume(s != 0); return s->value; }
static __forceinline __int64 ValueOf(Tuple *t) { __assume(t != 0); return *(__int64 *)&t->field_28; }

// The low 12 bits of a type are its size. The wanted size is a 16-bit parameter: the constant gets a register of its own (push 4 / pop, cmp).
static __forceinline bool HasSize(Tuple *t, unsigned short size)
{
    return size == (unsigned short)(t->type.bits & 0xfff);
}

// @ 0x101410b0 forced 0,1,2,3,4,5,11,54,55,13,14,6,7,8,26,27,28,29,48,49,70,71,32,23,24,25,41,42,61,12,17,18,19,30,9,10,33,34,50,83,51,52,53,84,20,21,22,38,39,56,57,80,31,15,16,35,36,37,74,75,64,65,66,67,68,43,44,45,46,47,76,77,78,79,69,58,59,60,72,73,40,62,63/81,82; counts entry=1000 vflags@1=2 v@1=2:200,4:50,6:300,8:100,10:150,12:300,14:400,16:300,18:200,20:100 fill; speed off; reg _res$1 edi; reg _src$1 edx; reg _n$2 edx; reg _n$1 edx; reg t847 ecx; reg t882 ecx
Tuple *__fastcall MdmGetLoadedImmed(Tuple *t, tagSYM **res)
{
    Tuple *n;
    Tuple *src, *dst;
    tagSYM *sym;
    unsigned char kind;

    switch ((unsigned)t->opcode) {
    case 0x13b:
        dst = t->dst;
        if (dst->kind != 1)
            return 0;
        n = t->src;
        kind = n->kind;
        if (kind != 7 && kind != 3)
            return 0;
        sym = (tagSYM *)dst->field_28;
        // The store stands in both arms: the compiler joins the two behind the operands of the type test.
        if (HasSize(t, 4)) {
            *res = sym;
            if (kind == 7 && TupValue(n) >= 0 && TupValue(n) <= 0x7fffffff)
                *res = sym->root;
        } else {
            *res = sym;
        }
        return n;

    case 0x32:
        src = t->src;
        if (src->kind != 1)
            return 0;
        n = src->next;
        if (n->kind != 7)
            return 0;
        if (t->next->opcode != 0xff || (t->next->condition & 0x1f) != 2)
            return 0;
        *res = (tagSYM *)src->field_28;
        return n;

    case 0x16d:
        if (KindOf(DstOf(t)) == 1 && KindOf(NextOf(SrcOf(t))) == 7 &&
            ((NextOf(SrcOf(t))->field_28 == -1 && NextOf(SrcOf(t))->field_2c == -1) ||
             (HasSize(t, 4) && ValueOf(NextOf(SrcOf(t))) == 0xffffffff) ||
             (HasSize(t, 2) && ValueOf(NextOf(SrcOf(t))) == 0xffff))) {
            n = t->src->next;
            sym = (tagSYM *)t->dst->field_28;
            if (HasSize(t, 4)) {
                *res = sym;
                if (TupValue(n) >= 0)
                    *res = sym->root;
            } else {
                *res = sym;
            }
            return n;
        }
        break;

    case 0x2a4:
        if (KindOf(SrcOf(t)) != 1 || KindOf(NextOf(SrcOf(t))) != 1)
            return 0;
        if (RegOf(SrcOf(t)) != RegOf(NextOf(SrcOf(t)))) {
            if (ValueSymOf(NextOf(SrcOf(t)))->symbolClass != 0xd)
                return 0;
            if (KindOf(ConstantOf(ValueSymOf(NextOf(SrcOf(t))))) != 7)
                return 0;
            if (ValueOf(ConstantOf(ValueSymOf(NextOf(SrcOf(t))))) != 0)
                return 0;
        }
        if (t->next->opcode != 0xff || (t->next->condition & 0x1f) != 2)
            return 0;
        *res = RegOf(SrcOf(t));
        return (Tuple *)tls_0.field_11968;

    case 0x2b5:
        if (t->src->kind == 1 && t->src->next->kind == 1 && t->src->field_28 == t->src->next->field_28) {
            sym = (tagSYM *)t->dst->field_28;
            // The same shape as above.
            if (HasSize(t, 4)) {
                *res = sym;
                *res = sym->root;
            } else {
                *res = sym;
            }
            return (Tuple *)tls_0.field_11968;
        }
        break;

    case 3:
    case 0xa:
    case 0x75:
    case 0xf7:
    case 0x29e:
        break;

    default:
        return 0;
    }

    // The tail several cases share.
    if (KindOf(SrcOf(t)) != 1)
        return 0;
    if (t->next->opcode != 0xff || (t->next->condition & 0x1f) != 2)
        return 0;
    *res = RegOf(SrcOf(t));
    return (Tuple *)tls_0.field_11968;
}

// @ 0x10147180 open 82% frame: the original's frame is 8 bytes larger; the inner loop is rotated and the registers differ.
void __fastcall LoProcessArgs(Tuple *t)
{
    TlsBlock *tls = &tls_0;
    Tuple *p, *next, *cur, *def, *r;
    tagSYM *sym;
    int n = 0;
    int index;
    TupleType type;

    tls->field_116bc = 0;
    t->field_40 |= 0x2000;          // byte [t+0x41] |= 0x20
    cur = t;

    // Move the definitions of the argument symbols into t's list.
    for (p = t->src->next; p != 0; p = p->next) {
        if (!KindMask(p) || p->sym == 0 || p->sym->field_18 == 0)
            continue;
        def = p->sym->field_18;
        if (def->prev != 0)
            def->prev->next = def->next;
        if (def->next != 0)
            def->next->prev = def->prev;
        def->prev = 0;
        def->next = 0;
        def->prev = cur->prev;
        cur->prev = def;
        def->prev->next = def;
        def->next = cur;
        cur = def;
        n += 8;
    }
    *(int *)&t->field_48 = n;

    for (p = t->src->next; p != 0; p = next) {
        next = p->next;
        if (!KindMask(p) || p->sym == 0 || p->sym->field_18 == 0)
            continue;
        def = p->sym->field_18;
        for (r = def->src; r != 0; r = r->next) {
            if (!KindMask(r) || r->sym == 0 || r->sym->field_18 == 0)
                continue;
            sym = r->sym;
            if (r->type.bits == (unsigned)g_103fa6fc)
                continue;
            type.bits = r->type.bits;
            if ((type.BaseType() == 6 || type.BaseType() == 7) && !LoTrulySmallMB(r))
                continue;
            if (sym->field_18->opcode == 0x50d || sym->field_18->opcode == 0x524)
                continue;
            if (r->kind == 1 && r->reg != 0 && ((tagSYM *)r->reg)->field_8 != 1) {
                Tuple *d = FindDstSym(sym->field_18, sym);
                d->field_28 = 0;
                r->reg = 0;
            }
            if (sym->root->field_10 != 0)
                SymSetSyDef(sym, 0);
            else
                sym->field_18 = 0;
        }

        // No source of the definition has a symbol: remove the definition.
        if (p->sym->root->field_10 != 0) {
            SymSetSyDef(p->sym, 0);
        } else {
            p->sym->field_18 = 0;
        }
        if (p->kind == 1) {
            p->reg = 0;
            def->dst->field_28 = 0;
        }
        if (tls->field_116bc >= 4) {
            index = -1;
        } else {
            index = tls->field_116bc;
            tls->field_116bc = index + 1;
        }
        if (index == -1) {
            Tuple *phys = MakePhysReg(g_103fa7b8, 0, 3, 0xff);
            Tuple *ind = MakeIndir(0x4fe, p->type, (tagSYM *)phys, 0, p, 0, 0, 0);
            unsigned long op = LoMoveOpcode(def->src->type);
            Tuple *u = MakeUnary(op, ind->type, ind, 0, InsertAfter, def);
            Remove(def);
            n += 8;
            RemoveSrc(t, p);
            LoRemoveArgIfDead(u);
        } else if (tls->field_b918 != 0) {
            if (KindMask(def->src) && def->src->sym->root->symbol == tls->field_b918) {
                Remove(def);
                RemoveSrc(t, p);
            } else {
                LoLoadArgIntoReg(t, p, def, index);
            }
        } else {
            LoLoadArgIntoReg(t, p, def, index);
        }
    }

    LowerPool *pool = tls->field_dccc;
    int used = n;
    if (used <= pool->field_a4)
        used = pool->field_a4;
    pool->field_a4 = used;
}


// A record of the loop's secondary induction variables, walked at the end of LurCalculateFinalValues.
struct StrideEntry {
    Tuple *field_0;                                 // 0
    Tuple *field_4;                                 // 4
    Tuple *field_8;                                 // 8
    char field_c[8];                                // 0xc
    StrideEntry *next;                              // 0x14
};

struct tagLUR {
    char field_0[0x38];
    Tuple *field_38;                                // 0x38
    Tuple *field_40;                                // 0x40
    Tuple *field_44;                                // 0x44
    Tuple *field_48;                                // 0x48
};

struct tagLOOP {
    char field_0[0x40];
    tagLUR *lur;                                    // 0x40
    StrideEntry *field_44;                          // 0x44
    void *field_48;                                 // 0x48
};

Tuple *__fastcall LurGenBinary(unsigned long op, Tuple *a, Tuple *b, Tuple *c, Tuple *d);
Tuple *__fastcall MakeIntConst(TupleType type, __int64 value, Tuple *where);
Tuple *__fastcall Copy(Tuple *t, int pool);
Tuple *__fastcall MakeUnary(unsigned long op, Tuple *a, TupleType type, void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
Tuple *__fastcall MakeTmpUnary(unsigned long op, Tuple *a, TupleType type, void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
Tuple *__fastcall MakeTmpBinary(unsigned long op, Tuple *a, TupleType type, void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
void __fastcall ChangeSDSUtoSDMU(Tuple *a, Tuple *b);
int __fastcall EquivType(TupleType &a, TupleType &b);
int __fastcall LurCanRenameSecondaryIV(void *sec);

// The tail every kind of LurCalculateFinalValues shares: the final value tuple and the
// line bookkeeping for the next one.
#define FINAL_TAIL(prev)                                                                    \
    do {                                                                                    \
        q = LurGenBinary(0x534, 0, (prev)->dst, konst, t);                                  \
        q->line = t->line;                                                                  \
        p = LurGenBinary(0x52e, 0, q->dst, konst, t);                                       \
        p = LurGenBinary(0x52c, 0, p->dst, src, t);                                         \
        p->line = t->line;                                                                  \
        ChangeSDSUtoSDMU(q, 0);                                                             \
        dst = p->dst;                                                                       \
        x = Copy(lur->field_48, 0);                                                          \
        x = MakeUnary(0x510, x, dst->type, InsertAfter, p);                                  \
        final = x;                                                                          \
        linep = &x->line;                                                                   \
        *linep = p->line;                                                                   \
    } while (0)

// @ 0x1008ad50 open 90% regalloc: registers of the value tuples differ, the 64-bit count negation is expanded differently (cdq against neg/adc/neg) and the frame is 4 bytes larger.
void __fastcall LurCalculateFinalValues(tagLOOP *loop, unsigned char kind, Tuple *t)
{
    tagLUR *lur = loop->lur;
    Tuple *src = lur->field_38;
    Tuple *konst = lur->field_44;
    Tuple *final = lur->field_40;
    int lo = konst->field_28;
    int hi = konst->field_2c;
    Tuple *p, *q, *x, *dst;
    unsigned short *linep;
    StrideEntry *sec;
    int a, b;

    if (kind == 5) {
        p = LurGenBinary(0x52d, 0, final, src, t);
        p->line = t->line;
        p = LurGenBinary(0x52c, 0, p->dst, konst, t);
        p->line = t->line;
        FINAL_TAIL(p);
    } else if (kind == 3) {
        p = LurGenBinary(0x52d, 0, final, src, t);
        p->line = t->line;
        x = MakeIntConst(konst->type, (((__int64)hi << 32) | (unsigned)lo) - 1, t);
        p = LurGenBinary(0x52c, 0, p->dst, x, t);
        p->line = t->line;
        FINAL_TAIL(p);
    } else if (kind == 6) {
        x = MakeIntConst(konst->type, -(((__int64)hi << 32) | (unsigned)lo), t);
        p = LurGenBinary(0x52d, 0, final, src, t);
        p = LurGenBinary(0x52c, 0, p->dst, x, t);
        p->line = t->line;
        FINAL_TAIL(p);
    } else {
        x = MakeIntConst(konst->type, -(((__int64)hi << 32) | (unsigned)lo), t);
        p = LurGenBinary(0x52d, 0, final, src, t);
        x = MakeIntConst(konst->type, (((__int64)hi << 32) | (unsigned)lo) + 1, t);
        p = LurGenBinary(0x52c, 0, p->dst, x, t);
        p->line = t->line;
        FINAL_TAIL(p);
    }

    for (sec = (StrideEntry *)loop->field_44; sec != 0; sec = sec->next) {
        if (!LurCanRenameSecondaryIV(sec))
            continue;
        dst = t->dst;
        if (!EquivType(dst->type, sec->field_0->type)) {
            x = MakeTmpUnary(0x514, dst, sec->field_0->type, InsertAfter, final);
            dst = x->dst;
            final = x;
        }
        a = ((dst->type.bits >> 12) & 0x1f) == 1;
        b = ((sec->field_4->type.bits >> 12) & 0x1f) == 1;
        if (a != b)
            x = MakeIntConst(sec->field_4->type, *(__int64 *)&sec->field_4->field_28, sec->field_4);
        else
            x = Copy(sec->field_4, 0);
        x = MakeTmpBinary(0x52e, Copy(dst, 0), dst->type, InsertAfter, x);
        q = x;
        x = Copy(x->dst, 0);
        x = MakeTmpBinary(0x52c, x, q->type, InsertAfter, sec->field_0);
        x = MakeUnary(0x510, Copy(x->dst, 0), x->dst->type, InsertAfter, sec->field_0);
        final = x;
        linep = &x->line;
        *linep = x->line;
    }
}
