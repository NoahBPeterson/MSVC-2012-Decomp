// build: ltcg
// MdmTransformArgs: arguments that do not fit a register are copied to a temporary and passed by address.
//
// The bodies of log2, TupleType::Init and TupleType::EquivType stand here too: the original keeps edx over the call of
// the first, drops the argument the second does not read, and knows that the third leaves the types as they are.
enum TyBaseType { TY_BLOCK = 6 };
enum TyFEAlign { TY_ALIGN_DEFAULT = 0 };
enum tagMEMPOOL { MEMPOOL_ZERO = 0 };

class Tuple;
struct tagSYM;
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct tagSYMTAB;
struct tagFUNC;

class TupleType {
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
public:
    unsigned bits;                                  // bits 0..11: size, 12..16: base type
    __forceinline TupleType() {}
    __forceinline TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    static bool EquivType(const TupleType &a, const TupleType &b);
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
};

struct tagSYM {
    TupleType type;                                 // 0
    char field_4[7];
    unsigned char flags;                            // 0xb
    char field_c[0xc];
    Tuple *def;                                     // 0x18
    char field_1c[8];
    int size;                                       // 0x24
    char field_28[8];
    int alignment;                                  // 0x30
};

// Offsets as in src/include/tuple.h.
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                                 // 0x10
    int field_14;
    Tuple *prev;                                    // 0x18
    int field_1c;
    unsigned short line;                            // 0x20
    unsigned short field_22;
    union { tagSYM *sym; unsigned char pragmaStart; };                  // 0x24
    union { tagSYM *reg; int value; void *pragmaData; };                // 0x28
    int field_2c;
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    int field_38;
    unsigned char alignment;                        // 0x3c
    char field_3d[3];
    unsigned char callFlags;                        // 0x40

    static Tuple *ChangeLeafType(Tuple *t, TupleType type);
    static Tuple *FindSrcSym(Tuple *t, tagSYM *sym);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeSym(unsigned long op, TupleType type, tagSYM *sym);
    static Tuple *MakeMbUnary(unsigned long op, TupleType type, Tuple *a, Tuple *b, Tuple *c,
                              void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeUnary(unsigned long op, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeDataAddr(unsigned long op, tagSYM *sym);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *nw);
    static void SetKind(Tuple *t, unsigned char kind);
    static Tuple *ChangeToReg(Tuple *t, tagSYM *sym);
    static Tuple *MakePragma(unsigned long code);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void InsertListAfter(Tuple *where, Tuple *list, Tuple *tail);
};

struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;                                 // 0x20
    char field_24[0x1f];
    unsigned char field_43;                         // 0x43
};

struct tagFUNC {
    char field_0[0x18];
    tagSYMTAB *symbols;                             // 0x18
    char field_1c[0x2c];
    int firstLine;                                  // 0x48
};

// What a pragma tuple points at to name the temporary.
struct PragmaSymbol {
    int field_0;
    tagSYMBOL *symbol;                              // 4
};

struct TlsBlock {
    char field_180[0xdcb0 - 0x180];
    int currentLine;                                // 0xdcb0
    char field_dcb4[8];
    int tupleLine;                                  // 0xdcbc
    char field_dcc0[0x34];
    int field_dcf4;                                 // 0xdcf4
};
extern __declspec(thread) TlsBlock tls_180;

template <class T, class Policy> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

extern TupleType g_103fa7f8;
extern TupleType g_103fa7fc;
extern TupleType g_103fa800;
extern TupleType g_103fa804;
extern TupleType g_103fa808;

unsigned long MapOpcode(unsigned long op);
tagSYMBOL *newnametab(tagSYMTAB *tab, unsigned a, long b, unsigned short c, tagMEMPOOL pool,
                      int d, unsigned long e, unsigned char f);
tagSYM *SymMakeUserVar(tagSYMBOL *sym);
char *getmem(unsigned pool, unsigned size);

__declspec(noinline) long log2(unsigned long value)
{
    long exponent = 0;
    while (value >>= 1)
        ++exponent;
    return exponent;
}

__declspec(noinline) void TupleType::Init(TyBaseType base, unsigned short size, TyFEAlign)
{
    bits = (size & 0xfff) | ((base & 0x1f) << 12);
}

__declspec(noinline) bool TupleType::EquivType(const TupleType &a, const TupleType &b)
{
    return a.bits == b.bits;
}

// Not in the original: a second caller, without which the link would put the constant arguments into Init and log2.
TupleType MakeType(TyBaseType base, unsigned long size, TyFEAlign align)
{
    return TupleType(base, (unsigned short)log2(size), align);
}

static __forceinline int KindIn(Tuple *t, int kinds) { int mask = (1 << t->kind) & kinds; if (!mask) return 0; return mask; }
static __forceinline bool Exceeds(unsigned short size, unsigned short limit) { return size > limit; }
static __forceinline tagSYM *SymOf(Tuple *t) { __assume(t != 0); return t->sym; }
static __forceinline Tuple *SrcOf(Tuple *t) { __assume(t != 0); return t->src; }
static __forceinline Tuple *DstOf(Tuple *t) { __assume(t != 0); return t->dst; }
static __forceinline Tuple *DefOf(tagSYM *s) { __assume(s != 0); return s->def; }
static __forceinline unsigned short LineOf(Tuple *t) { __assume(t != 0); return t->line; }
static __forceinline void SetSymType(tagSYM *sym, const TupleType &type)
{
    TupleType value = type;
    _ReadWriteBarrier();                            // both are read before the store
    sym->type = value;
}
static __forceinline void SetLine(tagFUNC *func, Tuple *t)
{
    tls_180.tupleLine = LineOf(t);
    _ReadWriteBarrier();                            // the line is read again
    if (LineOf(t))
        tls_180.currentLine = LineOf(t) + func->firstLine;
}

// @ 0x100dfda0 forced 0,1,2,5,6,7,8,9,10,11,12,3,4,13,14,48,49,50,51,15,16,17,18,34,35,36,21,23,24,25,26,27,28,29,30,31,45,46,47,37,52,32,33,38,39,42,43,44,40,41,19,20,22/53,54,55,56,57,58,59,60,61,62; speed off; recalc k0xfff off; reg _call$1#1 ebx; reg _arg$1 ebx; reg _copy$1 ebx; reg s1090 esi; prio s1090 first; reg t896 eax; counts entry=1000 vflags@1=4 v@1=0:99 L14#1=999/1 L29#1=1/99 L29#2=1/99 L29#3=1/99 L29#4=1/9 L67#1=1/0 L67#2=1/0 L114#1=0/1 L108#1=0/1 fill; order 16 10 < 8; order 22 7 < 5
void __fastcall MdmTransformArgs(tagFUNC *func, Tuple *call)
{
    int widen = (call->callFlags >> 6) & 1;
    for (Tuple *arg = call->src->next; arg != 0; arg = arg->next) {
        if (!KindIn(arg, 6))
            continue;
        tagSYM *sym = arg->sym;
        if (sym->def == 0)
            continue;
        _ReadWriteBarrier();                        // sym->def is read again
        Tuple *def = sym->def;
        if (def->opcode != 0x50d && def->opcode != 0x524)
            continue;
        TupleType type = def->type;
        if (widen && def->src->kind == 7 && def->type.Size() == 4 && def->src->value == 0) {
            // A null pointer passed as 4 bytes: it becomes 8 bytes wide.
            TupleType wide((TyBaseType)type.BaseType(), 8, TY_ALIGN_DEFAULT);
            def->type = wide;
            Tuple::ChangeLeafType(SrcOf(def), wide);
            Tuple::ChangeLeafType(DstOf(def), wide);
            Tuple *dst = DstOf(def);
            dst->reg = dst->sym;
            Tuple *use = Tuple::FindSrcSym(call, DstOf(def)->sym);
            Tuple::ChangeLeafType(use, wide);
            use->reg = use->sym;
            continue;
        }
        unsigned base = type.BaseType();
        if (base != 0xf && !Exceeds(type.Size(), 8) && type.Size() != 0
            && (type.Size() & (type.Size() - 1)) == 0)
            continue;
        unsigned symbolType;
        switch (base) {
        case 6:
            symbolType = 6;
            break;
        case 12:
            symbolType = TupleType::EquivType(type, g_103fa7f8) ? 0x14 : 0x13;
            break;
        case 13:
            symbolType = TupleType::EquivType(type, g_103fa7fc) ? 0x15 : 0x12;
            break;
        case 14:
            symbolType = TupleType::EquivType(type, g_103fa800) ? 0x16 : 0x11;
            break;
        default:
            symbolType = 0xd;
            break;
        }
        // The temporary is as aligned as the argument, and at least to 16 bytes.
        Tuple *leaf = SrcOf(def);
        unsigned char align = (unsigned char)(log2(0x10) + 1);
        unsigned char kind = leaf->kind;
        int mask = (1 << kind) & 0xc;
        Tuple *src = SrcOf(def);
        if (mask != 0 && (src->sym->flags & 0x10)) {
            if ((unsigned char)src->sym->alignment > align)
                align = (unsigned char)src->sym->alignment;
        } else if (kind == 6 && src->alignment != 0 && src->alignment > align) {
            align = src->alignment;
        }
        unsigned size = type.Size();
        tagSYMBOL *symbol = newnametab(func->symbols, symbolType, (unsigned short)size, 1, MEMPOOL_ZERO, 1, 0, align);
        symbol->flags |= 0x2000;
        symbol->field_43 |= 1;
        tagSYM *copy = SymMakeUserVar(symbol);
        SetLine(func, def);
        if (base == 6 || base == 7)
            Tuple::MakeMbUnary(0x525, type, Tuple::MakeSym(0x4fc, type, copy), def->src,
                               Tuple::MakeIntConst(g_103fa804, (int)(size & 0xffff)), Tuple::InsertBefore, def);
        else
            Tuple::MakeUnary(0x510, type, Tuple::MakeSym(0x4fc, type, copy), def->src, Tuple::InsertBefore, def);
        Tuple *old = def->src;
        Tuple::ReplaceSrc(def, old, Tuple::MakeDataAddr(0x4fc, copy));
        def->type = g_103fa808;
        if (def->opcode == 0x524) {
            Tuple::SetKind(def, 0xc);
            def->opcode = MapOpcode(0x50d);
        }
        SetSymType(SymOf(arg), g_103fa808);
        SymOf(arg)->size = 8;
        SymOf(arg)->flags |= 0x20;
        _ReadWriteBarrier();                        // the type is read again for each
        arg->type = g_103fa808;
        _ReadWriteBarrier();
        DstOf(def)->type = g_103fa808;
        Tuple::ChangeToReg(DstOf(def), SymOf(arg));
        Tuple::ChangeToReg(arg, SymOf(arg));

        if (tls_180.field_dcf4 && !FWvmSafe.value) {
            // The debugger is told where the temporary lives: from before its copy until after the call.
            PragmaSymbol *data = (PragmaSymbol *)getmem(0, 8);
            data->symbol = symbol;
            Tuple *pragma = Tuple::MakePragma(0x598);
            pragma->pragmaStart = 1;
            pragma->pragmaData = data;
            Tuple *where = def->prev;
            while (where != 0) {
                if (where->opcode == 0x598 || where->opcode == 0x599 || where->opcode == 0x591)
                    break;
                where = where->prev;
            }
            Tuple::InsertAfter(where, pragma);
            pragma = Tuple::MakePragma(0x599);
            pragma->pragmaStart = 1;
            pragma->pragmaData = data;
            Tuple *last;
            where = call->next;
            while (where != 0) {
                if (where->opcode == 0x599 || where->opcode == 0x598)
                    break;
                last = where;
                where = where->next;
            }
            if (where != 0)
                Tuple::InsertBefore(where, pragma);
            else
                Tuple::InsertListAfter(last, pragma, 0);
        }
    }
}
