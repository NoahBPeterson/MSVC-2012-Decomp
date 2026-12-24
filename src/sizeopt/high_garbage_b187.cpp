// SzoHiGarbage (sizeopt.obj): walks a block backwards and finds how many high bits of each value nobody reads, so that
// instructions can be made smaller or dropped. The original of this function is compiled for speed.
// build: /O2
struct tagSYM;

class TupleType {
public:
    unsigned bits;                                 // bits 12..16: the base type
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    volatile unsigned char kind;    // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    TupleType type;                 // 0x10
    int field_14;                   // 0x14
    union { Tuple *prev; Tuple *ud_link; };          // 0x18
    union { void *block; unsigned operandFlags; };   // 0x1c
    unsigned short line;            // 0x20
    unsigned short field_22;        // 0x22
    union { int field_24; tagSYM *sym; };            // 0x24
    union { int field_28; tagSYM *reg; };            // 0x28
    union { int field_2c; tagSYM *indirectSym; };    // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    int field_38;                   // 0x38
    int field_3c;                   // 0x3c

};


struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                                   // 0x1c
    Tuple *end;                                     // 0x20
};

// The symbol fields the size-optimisation passes read.
struct SzoSym {
    char field_0[0xc];
    SzoSym *field_c;                                // 0xc: first of a chain of symbols
    SzoSym *field_10;                               // 0x10: next in the chain
    char field_14[4];
    int field_18;                                   // 0x18: nonzero when something defines it
    char field_1c[0xc];
    int field_28;                                   // 0x28, 0x2c: a 64-bit value
    int field_2c;
    char field_30[9];
    unsigned char field_39;                         // 0x39: the high-garbage count
};

struct tagFUNC {
    char field_0[0x48];
    int lineBase;                                   // 0x48
};

struct ThreadBlock {
    char field_0[0xdcb0];
    int absoluteLine;                               // 0xdcb0
    char field_dcb4[8];
    int line;                                       // 0xdcbc
    char field_dcc0[0xc];
    tagFUNC *func;                                  // 0xdccc
};
extern __declspec(thread) ThreadBlock tls_0;

int __fastcall SmdRemoveHiGarbage(Tuple *);
Tuple *__fastcall SmdDeleteHalfInit(Tuple *);
int __fastcall SzoInstrChangeable(Tuple *, int);
int __fastcall SmdResizeWorthIt(Tuple *, int);
void __fastcall SzoResizeInstr(Tuple *, int);
int __fastcall SzoRemoveOpImp(Tuple *, int, TupleType *);
int __fastcall SzoInstrSrc1HiGarb(Tuple *);
int __fastcall SzoInstrSrc2HiGarb(Tuple *);
int __fastcall SzoInstrPropagatesHiGarbage(Tuple *);

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// The barrier: the original reads these again each time it asks.
static __forceinline Tuple *Next(Tuple *t)
{
    _ReadWriteBarrier();
    return t->next;
}

static __forceinline SzoSym *Sym(Tuple *t)
{
    return (SzoSym *)t->sym;
}

static __forceinline unsigned char Kind(Tuple *t)
{
    unsigned char kind = t->kind;
    _ReadWriteBarrier();
    return kind;
}

static __forceinline int Offset(SzoSym *sym)
{
    _ReadWriteBarrier();
    return sym->field_28;
}

static __forceinline unsigned short Line(Tuple *t)
{
    _ReadWriteBarrier();
    return t->line;
}

static __forceinline unsigned short typeSize(Tuple *t)
{
    return (unsigned short)t->type.bits & 0xfff;
}

static __forceinline unsigned regKindMask(Tuple *t)
{
    unsigned mask = (1u << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int IsDefined(Tuple *t)
{
    return regKindMask(t) && Sym(t)->field_18;
}

static __forceinline int IsInteger(Tuple *t)
{
    unsigned mask = (1u << ((t->type.bits >> 12) & 0x1f)) & 0x1e;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline void setHiGarbage(SzoSym *sym, unsigned char value)
{
    for (SzoSym *p = sym->field_c; p; p = p->field_10)
        if (!p->field_28)
            p->field_39 = value;
}

// @ 0x10143a50 forced lines docs/forced/10143a50.txt
int __fastcall SzoHiGarbage(tagBLOCK *block)
{
    int changed = 0;
    Tuple *first = block->first;
    Tuple *next;
    for (Tuple *t = block->end->prev; t != first; t = next) {
        next = t->prev;
        unsigned char kind = t->kind;
        if (kind >= 0xd && (kind == 0xd || (unsigned char)(kind - 0x11) <= 0xa))
            continue;

        if (t->type.BaseType() == 5 || t->type.BaseType() == 0xf)
            continue;
        if (t->type.BaseType() == 0xc && typeSize(t) <= 0x10)
            continue;
        if (t->type.BaseType() == 0xd && typeSize(t) <= 0x10)
            continue;
        if (t->type.BaseType() == 0xe && typeSize(t) <= 0x10)
            continue;
        if (typeSize(t) > 8)
            continue;
        if (t->src && (typeSize(t->src) > 8 || (t->src->type.bits & 0x1f000) == 0x5000))
            continue;
        tls_0.line = t->line;
        unsigned short line = Line(t);
        if (line)
            tls_0.absoluteLine = line + tls_0.func->lineBase;
        for (Tuple *s = t->src; s; s = s->next) {
            if (!IsDefined(s))
                continue;
            SzoSym *sym = Sym(s);
            if (!IsInteger(s))
                continue;
            int size = typeSize(s);
            if (size + sym->field_28 > 4 || t->opcode == 0x51c)
                continue;
            if (Offset(sym) + size == 1)
                setHiGarbage(sym, 0x38);
            else if (Offset(sym) + size == 2)
                setHiGarbage(sym, 0x30);
            else
                setHiGarbage(sym, 0x20);
        }
        Tuple *a = t->src;
        if (a && IsDefined(a)) {
            int garbage = SzoInstrSrc1HiGarb(t);
            if (garbage && regKindMask(a))
                setHiGarbage(Sym(a), (unsigned char)garbage);
        }
        a = t->src;
        if (a->next && IsDefined(Next(a))) {
            int garbage = SzoInstrSrc2HiGarb(t);
            if (garbage && regKindMask(Next(a)))
                setHiGarbage(Sym(Next(a)), (unsigned char)garbage);
        }
        if (SmdRemoveHiGarbage(t)) {
            changed = 1;
            continue;
        }
        if (!t->dst)
            continue;
        if (t->opcode == 0x510)
            next = SmdDeleteHalfInit(t);
        if (IsDefined(t->dst) && typeSize(t) > 1 && SzoInstrChangeable(t, 1) && SmdResizeWorthIt(t, 1)) {
            SzoResizeInstr(t, 1);
            changed = 1;
        }
        if (IsDefined(t->dst) && typeSize(t) > 4 && SzoInstrChangeable(t, 4) && SmdResizeWorthIt(t, 4)) {
            SzoResizeInstr(t, 4);
            changed = 1;
        }
        if (typeSize(t) < 4 && SzoInstrChangeable(t, 4) && SmdResizeWorthIt(t, 4)) {
            SzoResizeInstr(t, 4);
            changed = 1;
        }
        Tuple *dst = t->dst;
        if (IsDefined(dst) && t->opcode == 0x531 && Kind(t->src->next) == 7) {
            // An `and` whose mask keeps every bit that somebody reads.
            int bits = 0x40 - Sym(dst)->field_39;
            unsigned __int64 mask = (unsigned __int64)((__int64)0x8000000000000000i64 >> (bits - 1)) >> (0x40 - bits);
            if ((*(unsigned __int64 *)&Next(t->src)->field_28 & mask) == mask) {
                SzoRemoveOpImp(t, 1, 0);
                changed = 1;
                continue;
            }
        }
        if (((1 << dst->kind) & 6) && Sym(dst)->field_18 && Sym(dst)->field_39) {
            int garbage = SzoInstrPropagatesHiGarbage(t);
            if (garbage) {
                for (Tuple *s = t->src; s; s = s->next) {
                    if ((s->operandFlags & 0x80) || !((1 << s->kind) & 6) || !Sym(s)->field_18)
                        continue;
                    if (!Sym(s)->field_28 && garbage > Sym(s)->field_39)
                        setHiGarbage(Sym(s), (unsigned char)garbage);
                }
            }
        }
    }
    return changed;
}
