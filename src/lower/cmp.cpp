// build: ltcg
// Lower a comparison: choose the compare opcode and fix up the condition code for swapped or floating operands.
class Tuple;
class TupleType {
public:
    unsigned bits;                                  // bits 0..11: size, 12..16: base type
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType &operator=(const TupleType &other) { bits = other.bits; return *this; }
    __forceinline unsigned Base() const { return bits >> 12 & 0x1f; }
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
};

#pragma pack(push, 1)
struct tagSYMBOL { char field_0[0x37]; Tuple *label; };     // 0x37: where a label stands
#pragma pack(pop)
// A symbol, or a register: those stand in a table, 0x64 bytes each.
struct tagSYM {
    char field_0[0x18];
    Tuple *def;                                     // 0x18: its one definition
    char field_1c[0x48];
};
#pragma pack(push, 4)
struct s_realt { double value; };
#pragma pack(pop)

class Tuple {
public:
    int vtable;
    Tuple *next;                                    // 0x04
    unsigned long opcode;                           // 0x08
    unsigned char kind, flags, field_e;             // 0x0c
    unsigned char condition : 5, unordered : 1, field_f_6 : 2;
    TupleType type;                                 // 0x10
    int field_14;
    Tuple *prev;
    unsigned operandFlags;
    unsigned short line, field_22;
    union { tagSYM *sym; tagSYMBOL *symbol; s_realt real; struct { int field_24; tagSYM *reg; }; };     // 0x24
    int field_2c;
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34

    static Tuple *FindUseSym(Tuple *t, tagSYM *sym, Tuple **leaf);
    static void SwapSrcs(Tuple *t);
    static Tuple *AppendDst(Tuple *t, Tuple *dst);
    static Tuple *AppendSrc(Tuple *t, Tuple *src);
    static Tuple *UnlinkSrc(Tuple *t, Tuple *src);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
    static Tuple *MakeBranch(unsigned long op, unsigned char cc, Tuple *target, Tuple *, Tuple *setter,
                             void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeInstr(unsigned long op, TupleType type, void (__fastcall *insert)(Tuple *, Tuple *),
                            Tuple *where);
    static Tuple *MakeLabel(tagSYMBOL *symbol);
};

struct tagMOD { char field_0[0x394]; unsigned flags_394; };
struct tagFUNC { char field_0[0xc]; int field_c; char field_10[0xe4 - 0x10]; unsigned flags_e4; };
enum FPMOperation { FPM_3 = 3 };

// The thread's state.
struct ThreadBlock {
    char field_0[0x850];
    tagMOD *module;                                 // 0x850
    char field_854[0xdccc - 0x854];
    tagFUNC *function;                              // 0xdccc: the current one
    char field_dcd0[0x1073c - 0xdcd0];
    int field_1073c;                                // 0x1073c
    char field_10740[0x113f4 - 0x10740];
    tagSYM *registers;                              // 0x113f4
    char field_113f8[0x116a8 - 0x113f8];
    int realConstants;                              // 0x116a8: real constants other than zero seen
};
__declspec(thread) ThreadBlock tls_block;

extern TupleType g_103fa6fc;                        // the type of the condition codes
extern const unsigned char TupCCReverse[];
extern const unsigned char TupCCUnsigned[];
extern s_realt Flzero;

unsigned long MapOpcode(unsigned long opcode);
unsigned char CCPTupCondcode(Tuple *t);
void CCPChangeCC(Tuple *t, unsigned char cc);
unsigned char FPMOperationIsAllowed(FPMOperation op);
unsigned char LoCorrectRelativeCCForNanCompare(unsigned char cc, Tuple *t, bool unordered);
Tuple *LoMakeTmpVarReg(TupleType type);
void PogoMdProbeFloatCmp(Tuple *branch, Tuple *use);
tagSYMBOL *newlabel();
// A stand-in for the C library's comparison: its body tells the link which registers it takes and leaves alone.
extern "C" __declspec(noinline) int __cdecl _FMcompare(unsigned short mask, const s_realt *a, const s_realt *b)
{
    volatile double x = a->value, y = b->value;
    double left = x, right = y;
    unsigned short relation = left == right ? 1 : left > right ? 2 : 4;
    if (mask & relation)
        return 1;
    return 0;
}
// Invented: a second caller, so the link does not take the arguments for constants.
int CompareElsewhere(unsigned short mask, const s_realt *a, const s_realt *b) { return _FMcompare(mask, a, b); }

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// The barrier keeps every read of the kind a read, as in the original.
static __forceinline bool IsKind(Tuple *t, unsigned char kind)
{
    bool is = t->kind == kind;
    _ReadWriteBarrier();
    return is;
}
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    _ReadWriteBarrier();
    return kind;
}

static __forceinline tagSYM *FlagsReg() { return &tls_block.registers[0x161]; }

// @ 0x101860b0 open 86%
Tuple *LoCmp(Tuple *t)
{
    TupleType type = t->type;
    Tuple *dst = t->dst;
    dst->reg = FlagsReg();
    Tuple *leaf;
    Tuple *use = Tuple::FindUseSym(t, t->dst->sym, &leaf);
    int keepOrder = 0;
    unsigned long op = use->opcode;
    if (op == 2 || op > 0x109 && (op <= 0x10c || op == 0x21b))
        keepOrder = 1;

    if (1 << type.Base() & 0x1e) {
        t->opcode = MapOpcode(0x32);
        if (!keepOrder && t->src->kind == 7) {
            Tuple::SwapSrcs(t);
            CCPChangeCC(use, TupCCReverse[CCPTupCondcode(use)]);
        }
        return t;
    }

    unsigned char cc = TupCCUnsigned[CCPTupCondcode(use)];
    if (cc == 1 || cc == 2)
        t->opcode = MapOpcode((type.Size() == 4) + 0x2a5);
    else
        t->opcode = MapOpcode((type.Size() == 4) + 0x57);

    if (tls_block.module->flags_394 & 0x80000000 && !FPMOperationIsAllowed(FPM_3)) {
        // A second branch for operands that are not ordered.
        Tuple *target;
        if (cc == 2) {
            target = use->src->symbol->label;
        } else if (cc == 1) {
            target = Tuple::MakeLabel(newlabel());
            Tuple::InsertAfter(use, target);
        } else {
            if (use->kind == 0x11)
                CCPChangeCC(use, LoCorrectRelativeCCForNanCompare(cc, t, use->unordered));
            return t;
        }
        Tuple *flags = LoMakeTmpVarReg(g_103fa6fc);
        flags->reg = FlagsReg();
        Tuple::AppendDst(t, flags);
        flags->sym->def = 0;
        Tuple::UnlinkSrc(use, leaf);
        Tuple *branch = Tuple::MakeBranch(0xff, 0xd, target, 0, dst->sym->def, Tuple::InsertBefore, use);
        if (tls_block.field_1073c)
            PogoMdProbeFloatCmp(branch, use);
        Tuple *instr = Tuple::MakeInstr(0x10c, g_103fa6fc, Tuple::InsertBefore, use);
        Tuple::AppendSrc(instr, flags);
        Tuple *result = LoMakeTmpVarReg(g_103fa6fc);
        result->reg = FlagsReg();
        Tuple::AppendDst(instr, result);
        result->sym->def = instr;
        Tuple::AppendSrc(use, result);
        CCPChangeCC(use, cc);
        return t;
    }

    if (!keepOrder) {
        Tuple *src = t->src;
        int swap = src->kind == 8 && KindOf(src->next) != 6;
        swap |= IsKind(src, 6);
        if (src->kind == 6 && KindOf(src->next) == 8 && _FMcompare(1, &src->next->real, &Flzero) && tls_block.function->field_c
            && tls_block.function->flags_e4 & 0x8000 && tls_block.realConstants <= 1)
            swap = 0;
        if (swap) {
            Tuple::SwapSrcs(t);
            CCPChangeCC(use, TupCCReverse[cc]);
            return t;
        }
    }
    CCPChangeCC(use, cc);
    return t;
}
