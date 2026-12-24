// Batch 180: RdrAddVolatileAssignment (reader.obj) and PtInlThwartedTup (ptinl.obj).
//
// The back-end types these functions read are declared here as the code uses them, with
// 17.00.61030's offsets; the static members keep the compiler's own signatures so the calls
// carry the original names.

struct tagSYM;
struct tagSYMBOL;
struct tagSYMTAB;
struct tagFUNC;
struct tagCALLGRAPHNODE;
class ValidateNoWorkerWrite;

template <class T, class V> class AccessControlled {
public:
    T value;
};

class TupleType {
public:
    unsigned bits;                                  // 0x00: bits 0..11 the size, 12..16 the base type
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    unsigned short size() const { return (unsigned short)bits & 0xfff; }
};

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    unsigned long opcode;                           // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    unsigned char field_e;                          // 0x0e
    unsigned char condition;                        // 0x0f
    TupleType type;                                 // 0x10
    int field_14;                                   // 0x14
    Tuple *prev;                                    // 0x18
    union { void *block; unsigned operandFlags; };  // 0x1c
    unsigned short line;                            // 0x20
    unsigned short field_22;                        // 0x22
    union { tagSYM *sym; int field_24; };            // 0x24
    union { tagSYM *reg; int field_28; };            // 0x28
    union { tagSYM *indirectSym; Tuple *parameters; }; // 0x2c
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    int field_38;                                   // 0x38
    int field_3c;                                   // 0x3c
    int field_40;                                   // 0x40
    int field_44;                                   // 0x44
    unsigned short field_48;                        // 0x48
    unsigned short field_4a;                        // 0x4a

    typedef void (__fastcall *Insert)(Tuple *, Tuple *);

    static Tuple *__fastcall MakeTmpVar(TupleType);
    static Tuple *__fastcall MakeTmpReg(TupleType);
    static Tuple *__fastcall MakeUserVar(tagSYMBOL *);
    static void __fastcall InsertBefore(Tuple *, Tuple *);
    static void __fastcall InsertAfter(Tuple *, Tuple *);
    static void __fastcall Unlink(Tuple *);
    static void __fastcall Free(Tuple *);
    static Tuple *__fastcall FindUse(Tuple *, Tuple **);
    static Tuple *__fastcall UseLeaf(Tuple *);
    static Tuple *__fastcall ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *__fastcall ReplaceDst(Tuple *, Tuple *, Tuple *);
    static Tuple *__fastcall MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *__fastcall MakeTmpUnary(unsigned long, TupleType, Tuple *, Insert, Tuple *);
    static Tuple *__fastcall MakeMbUnary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *__fastcall MakeTmpMbUnary(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *__fastcall MakeIntConst(TupleType, __int64);
};

// The symbol behind a register, variable or address operand.
struct tagSYM {
    char field_0[8];                                // 0x00
    unsigned char field_8;                          // 0x08
    char field_9[2];                                // 0x09
    unsigned char field_b;                          // 0x0b
    char field_c[0xc];                              // 0x0c
    Tuple *definition;                              // 0x18
};

enum tagMEMPOOL { MEMPOOL_ZERO = 0 };

tagSYM *__fastcall SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
tagSYMBOL *__fastcall newnametab(tagSYMTAB *, unsigned int, long, unsigned short, tagMEMPOOL, int,
                                unsigned long, unsigned char);
unsigned long __fastcall MapOpcode(unsigned long);

extern TupleType g_103ea4b4;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;

// The compiler's per-thread state, from the start of the variable (thread offset 8).
struct tagSYMTAB {
    char field_0[0x18];                             // 0x00
    tagSYMTAB *field_18;                            // 0x18
};
struct ThreadState {
    char field_0[0xdcc8];                           // 0x0000
    tagSYMTAB *field_dcc8;                          // 0xdcc8
};
extern __declspec(thread) char tls_0[];

// ---- reader.obj ----

// @ 0x101a9110 forced 0,1,17,18,2,4,5,3/6,7,8,9,10,11,12,13,14,15,16
Tuple *__fastcall RdrAddVolatileAssignment(Tuple *t, Tuple *x, int flag)
{
    if (t->opcode == 0x527 || t->opcode == 0x511)
        return x;
    if (t->opcode == 0x525) {
        t->opcode = MapOpcode(0x527);
        return x;
    }
    if (t->opcode == 0x510) {
        t->opcode = MapOpcode(0x511);
        return x;
    }
    if (flag) {
        if (x->type.BaseType() == 6 || x->type.BaseType() == 7)
            return Tuple::ReplaceSrc(t, x, Tuple::MakeTmpMbUnary(
                0x527, x->type, x, Tuple::MakeIntConst(g_103ea4b4, x->type.size()),
                Tuple::InsertBefore, t)->dst);
        return Tuple::ReplaceSrc(t, x,
            Tuple::MakeTmpUnary(0x511, x->type, x, Tuple::InsertBefore, t)->dst);
    }
    {
        Tuple *reg = Tuple::MakeTmpReg(x->type);
        if (x->type.BaseType() == 6 || x->type.BaseType() == 7)
            Tuple::MakeMbUnary(0x527, x->type, x, reg,
                               Tuple::MakeIntConst(g_103ea4b4, x->type.size()),
                               Tuple::InsertAfter, t);
        else
            Tuple::MakeUnary(0x511, x->type, x, reg, Tuple::InsertAfter, t);
        reg->sym->definition = t;
        return Tuple::ReplaceDst(t, x, reg);
    }
}

// ---- ptinl.obj ----

struct tagCALLGRAPHNODE;

// What a symbol's field 0x58 points at, as far as these functions read it: the inlining data
// whose flags the partial-inliner tests, and the call-graph node it is passed to.
struct InlineData {
    char field_0[0xb2];                             // 0x00
    unsigned char field_b2;                         // 0xb2
};

struct tagSYMBOL {
    char field_0[0x58];                             // 0x00
    union {
        InlineData *inlineData;                     // 0x58
        tagCALLGRAPHNODE *node;
    };
};

struct tagFUNC {
    tagSYMBOL *symbol;                              // 0x00
};

// Read through an accessor so that each test of the flags stays a test in memory.
static __forceinline InlineData *Data(tagFUNC *f) { __assume(f != 0); return f->symbol->inlineData; }
struct tagINTR_INFO {
    unsigned __int64 attrs;                         // 0x00: tested as 64 bits (`or eax, 0`)
    int field_8[4];                                 // 0x08
};
extern const tagINTR_INFO Intrin_attrs[];

int __fastcall InlIsNormalCall(Tuple *);
tagSYMBOL *__fastcall GetCandidateEntry(Tuple *);
bool __fastcall SSGetEEAlwaysPartialInline(tagSYMBOL *);
int __fastcall PtInlCGCycle(tagCALLGRAPHNODE *, tagCALLGRAPHNODE *, tagCALLGRAPHNODE *);

static __forceinline bool IsOtherSymbol(tagSYM *sym)
{
    unsigned char k = sym->field_8;
    return !(k == 4 || k == 3 || k == 5 || k == 6);
}

// @ 0x1017fc30 forced 0,1,2,3,4,5,33,34,35,43,44,46,47,36,41,42,23,24,25,32,20,21,22,37,38,39,40,45,9,28,26,27,29,30,31~,13,14,16,17,18,19,15/6,7,8,10,11,12; frame align pad; reg t327 eax
int __fastcall PtInlThwartedTup(tagFUNC *func, Tuple *t, int *flag)
{
    switch (t->kind) {
    case 0xe:
        if (!PogoMasterFlag.value) {
            if ((Data(func)->field_b2 & 1) || (Data(func)->field_b2 & 2)) {
                if (InlIsNormalCall(t)) {
                    tagSYMBOL *entry = GetCandidateEntry(t);
                    if (func->symbol == entry)
                        return 1;
                    if (SSGetEEAlwaysPartialInline(func->symbol)
                        && SSGetEEAlwaysPartialInline(entry)
                        && PtInlCGCycle(func->symbol->node, entry->node, entry->node))
                        return 1;
                }
            }
            *flag = 1;
        }
        break;
    case 0x11:
        if (t->opcode == 0x54e)
            return 1;
        break;
    case 0x12: {
        unsigned n = t->field_48;
        *flag |= !(Intrin_attrs[n].attrs & 0x10);
        switch (n) {
        case 0xd8:
        case 0xdb:
        case 0x11e:
        case 0x14c:
            return 1;
        }
        break;
    }
    case 0x13:
        return 1;
    case 0x14:
        if (t->opcode == 0x579 || t->opcode == 0x56d || t->opcode == 0x57d || t->opcode == 0x57b)
            return 1;
        break;
    case 0x15:
        if (t->kind == 0x15 && t->opcode == 0x555)
            return 1;
        *flag = 1;
        return 0;
    }
    if (*flag)
        return 0;
    if (!(t->flags & 1))
        return 0;
    for (Tuple *d = t->dst; d; d = d->next) {
        if (!(d->kind == 2 && IsOtherSymbol(d->sym)) && !((1 << d->kind) & 0x60))
            continue;
        *flag = 1;
        return 0;
    }
    return 0;
}
