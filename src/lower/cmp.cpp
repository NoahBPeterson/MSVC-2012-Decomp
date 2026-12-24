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
    unsigned char condition : 5;                    // 0x0f
    unsigned char unordered : 1;
    unsigned char field_f_6 : 2;
    TupleType type;                                 // 0x10
    int field_14;
    Tuple *prev;
    unsigned operandFlags;
    unsigned short line, field_22;
    union { tagSYM *sym; tagSYMBOL *symbol; s_realt real; struct { int field_24; tagSYM *reg; }; };     // 0x24
    int field_2c;
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    int field_38;
    int field_3c;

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
// A copy of src/peeps/condcode.cpp: with its body the link knows that it leaves ecx alone.
__declspec(noinline) unsigned char CCPTupCondcode(Tuple *t)
{
    switch (t->opcode) {
    case 0xff: case 0x100: case 0x546:
        return t->condition;
    case 0x27: case 0x27b: return 2;
    case 0x26: case 0x27a: return 1;
    case 0x2a: case 0x27e: return 11;
    case 0x2e: case 0x282: return 3;
    case 0x31: case 0x285: return 4;
    case 0x28: case 0x27c: return 9;
    case 0x24: case 0x278: return 7;
    case 0x29: case 0x27d: return 8;
    case 0x25: case 0x279: return 10;
    case 0x2f: case 0x283: return 6;
    case 0x30: case 0x284: return 5;
    case 0x2b: case 0x27f: return 12;
    case 0x2c: case 0x280: return 13;
    case 0x2d: case 0x281: return 14;
    case 0x22: case 0x276: return 15;
    case 0x23: case 0x277: return 16;
    case 0x552:
        return (unsigned char)t->field_3c;
    }
    return 0;
}
void CCPChangeCC(Tuple *t, unsigned char cc);
unsigned char FPMOperationIsAllowed(FPMOperation op);
// A copy of src/lower/nancmp.cpp: with its body the link knows that it reads one byte of the third argument.
__declspec(noinline) unsigned char __fastcall LoCorrectRelativeCCForNanCompare(unsigned char cc, Tuple *t, bool b)
{
    if (!b) {
        if (cc == 8 || cc == 0xa) {
            Tuple::SwapSrcs(t);
            cc = TupCCReverse[cc];
        }
    } else if (cc == 7 || cc == 9) {
        Tuple::SwapSrcs(t);
        cc = TupCCReverse[cc];
    }
    return cc;
}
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
static __forceinline int IsKind(Tuple *t, unsigned char kind)
{
    int is = t->kind == kind;
    _ReadWriteBarrier();
    return is;
}
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    _ReadWriteBarrier();
    return kind;
}

static __forceinline int IsUnordered(Tuple *t) { return t->unordered; }

static __forceinline tagSYM *FlagsReg() { return &tls_block.registers[0x161]; }

// @ 0x101860b0 forced 0,5,6,15,2,3,18,4,14,19,33,13,7,8,9,21,22,38,44,45,12,16,17,31,32,1,20,23,34,35,37,39/36,10,24,25,40,26,27,28,41,42,43,46,47,48,29,30,11; counts entry=1000 fill; speed off; conv ?MakeBranch@Tuple@@SIPAV1@KEPAV1@00P6IX00@Z0@Z dead=3; prio _use$1 first; reg _use$1 ebx; reg _t$1 edi; reg _is$1 ecx; reg _dst$1 ecx; reg t494 ecx; reg t495 eax; order 0 13 < 7; reg _flags$1 ecx
Tuple *LoCmp(Tuple *t)
{
    TupleType type = t->type;
    Tuple *dst = t->dst;
    dst->reg = FlagsReg();
    Tuple *leaf;
    Tuple *use = Tuple::FindUseSym(t, t->dst->sym, &leaf);
    int keepOrder;
    unsigned long op = use->opcode;
    if (op == 2 || op > 0x109 && (op <= 0x10c || op == 0x21b))
        keepOrder = 1;
    else
        keepOrder = 0;

    if (1 << type.Base() & 0x1e) {
        t->opcode = MapOpcode(0x32);
        if (!keepOrder && t->src->kind == 7) {
            Tuple::SwapSrcs(t);
            CCPChangeCC(use, TupCCReverse[CCPTupCondcode(use)]);
        }
        return t;
    }

    unsigned char cc = TupCCUnsigned[CCPTupCondcode(use)];
    unsigned long cmp;
    if ((unsigned char)(cc - 1) > 1)
        cmp = (type.Size() == 4) + 0x57;
    else
        cmp = (type.Size() == 4) + 0x2a5;
    t->opcode = MapOpcode(cmp);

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
                CCPChangeCC(use, LoCorrectRelativeCCForNanCompare(cc, t, IsUnordered(use)));
            return t;
        }
        Tuple *flags = LoMakeTmpVarReg(g_103fa6fc);
        flags->reg = FlagsReg();
        Tuple::AppendDst(t, flags);
        Tuple *old = leaf;
        flags->sym->def = 0;
        Tuple::UnlinkSrc(use, old);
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
    } else if (keepOrder) {
        CCPChangeCC(use, cc);
    } else {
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
        CCPChangeCC(use, cc);
    }
    return t;
}
