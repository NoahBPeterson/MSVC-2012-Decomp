// build: ltcg
// The scan of the instructions that stay in a partially inlined function (ptinl.obj).
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct tagSYM;
struct tagBV;
class Tuple;

class TupleType {
public:
    unsigned bits;                                  // bits 0..11: the size in bytes, bits 12..16: the base type
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short Size() const { return bits & 0xfff; }
};

struct ThreadState {
    char field_0[0xdd28];
    int fromInlining;                               // 0xdd28
};
struct ThreadBlock {
    int field_0[2];
    ThreadState state;                              // 0x08
};
__declspec(thread) ThreadBlock tls_0;

struct tagCALL {
    tagCALL *next;                                  // 0x00
    char field_4[8];
    struct tagCALLGRAPHNODE *callee;                // 0x0c
    int field_10;
    unsigned char field_14_0 : 1;                   // 0x14
    unsigned char partiallyInlined : 1;
};

struct tagCALLGRAPHNODE {
    char field_0[0xc];
    tagCALL *calls;                                 // 0x0c
};

struct tagSYMBOL {
    char field_0[0x58];
    tagCALLGRAPHNODE *node;                         // 0x58
};

struct tagFUNC {
    tagSYMBOL *symbol;                              // 0x00
    char field_4[0xe0];
    unsigned flags;                                 // 0xe4
    unsigned flags2;                                // 0xe8
};

enum WPA_PHASE { WPA_PHASE_2 = 2 };

class Tuple {
public:
    typedef void (__fastcall *Insert)(Tuple *, Tuple *);
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    unsigned opcode;                                // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    unsigned short field_e;
    TupleType type;                                 // 0x10
    int field_14;
    Tuple *prev;                                    // 0x18
    unsigned char field_1c;                         // 0x1c
    char field_1d[7];
    tagSYM *sym;                                    // 0x24
    int field_28[2];
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    int field_38;
    Tuple *asmCode;                                 // 0x3c
    int field_40[2];
    unsigned short intrinsic;                       // 0x48

    static Tuple *__fastcall MakeSym(unsigned long opcode, TupleType type, tagSYM *sym);
    static Tuple *__fastcall MakeIndir(unsigned long opcode, TupleType type, tagSYM *sym, long offset, Tuple *base,
                                       Tuple *index, unsigned scale, unsigned char align);
    static Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
    static Tuple *__fastcall MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b, Insert insert,
                                           Tuple *place);
    static Tuple *__fastcall MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *a, Insert insert, Tuple *place);
    static void __fastcall Remove(Tuple *t, int);
    static void __fastcall InsertBefore(Tuple *place, Tuple *t);
    static Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *old, Tuple *replacement);
    static Tuple *__fastcall ReplaceDst(Tuple *t, Tuple *old, Tuple *replacement);
};

struct tagSYM {
    TupleType type;                                 // 0x00
    tagSYMBOL *symbol;                              // 0x04
    unsigned char kind;                             // 0x08
    char field_9[2];
    unsigned char field_b;                          // 0x0b
    tagSYM *base;                                   // 0x0c
    char field_10[0x10];
    unsigned key;                                   // 0x20
    int size;                                       // 0x24
    int offset;                                     // 0x28
    int field_2c;
    unsigned char align;                            // 0x30: log2 of the alignment, plus 1
    char field_31[3];
    tagSYM *replacement;                            // 0x34
};

struct SymbolFlags {
    char field_0[0x3f];
    unsigned char noRestrict : 1;                   // 0x3f
};

extern const unsigned long SymExtractOpcode[];
extern const unsigned short g_1002a7c8[];           // the name of the source file

__declspec(noreturn) void __fastcall assert(const unsigned short *file, int line);
unsigned char SbvTestBit(tagBV *, unsigned long);
int InlIsNormalCall(Tuple *);
tagSYMBOL *GetCandidateEntry(Tuple *);
void RdrSetXmmFlagsFromTuple(tagFUNC *, Tuple *);
void WpaBUProcessUses(tagFUNC *, Tuple *, WPA_PHASE, int);
unsigned SSGetIsWpaNoRestrict(tagSYMBOL *);

static __forceinline ThreadState *State()
{
    ThreadState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

// The alignment code of a value as large as the operand's: log2 of its size, plus 1.
static __forceinline unsigned char AlignOfType(TupleType *type)
{
    int bits = 0;
    unsigned size = type->Size() >> 1;
    while (size) {
        bits++;
        size >>= 1;
    }
    return bits + 1;
}

static __forceinline int KindIn(Tuple *t, int kinds)
{
    if (int mask = (1 << t->kind) & kinds)
        return mask;
    return 0;
}

static __forceinline int IsNoRestrict(tagSYMBOL *symbol)
{
    if (int noRestrict = ((SymbolFlags *)symbol)->noRestrict)
        return noRestrict;
    return 0;
}

static __forceinline int IsLocal(tagSYM *sym)
{
    return sym->kind == 5 || sym->kind == 4 || sym->kind == 3 || sym->kind == 6;
}

#define MIN(a, b) ((a) < (b) ? (a) : (b))

// `parameters` and `locals` are the symbols that get another one in the part that is cut out.
// @ 0x1017e860 forced 0,1,2,3,4,5,27,36,37,38,39,40,41,43,44,45,77,78,88,89,46,50,51,73,74,75,76,79,80,84,85,86,87,47,48,49,28,29,30,33,34,31,32,42,35,16,18,19,20,21,26,52,53,54,56,66,67,69,70,71,72,57,58,59,61,62,63,64,7,9,25,22,60/6,8,10,11,12,13,14,15,23,24,17,55,65,68,81,82,83; frame align on; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; reg _func$1 edi
void PtInlProcessInstr(tagFUNC *func, Tuple *t, tagBV *parameters, tagBV *locals, int nested)
{
    switch (t->opcode) {
    case 0x550:
        func->flags |= 0x8000;
        break;
    case 0x553: {
        int intrinsic = t->intrinsic;
        if (intrinsic == 0xd8)
            func->flags |= 0x1000;
        else if (intrinsic == 0xdb || intrinsic == 0x11e || intrinsic == 0x14c)
            func->flags |= 0x800;
        else if (intrinsic > 0x6c1) {
            _ReadWriteBarrier();                    // keeps the two tests apart, as in the original
            if (intrinsic <= 0x6c3)
                func->flags2 |= 0x100;
        }
        break;
    }
    case 0x555:
        func->flags |= 0x40;
        for (Tuple *inner = t->asmCode; inner;) {
            Tuple *next = inner->next;
            if (inner->flags & 1)
                PtInlProcessInstr(func, inner, parameters, locals, 1);
            inner = next;
        }
        break;
    case 0x57a:
        if (State()->fromInlining) {
            Tuple::Remove(t, 0);
            return;
        }
        break;
    case 0x57b:
        if (State()->fromInlining)
            assert(g_1002a7c8, 0xb4c);
        break;
    case 0x583:
        func->flags2 |= 0x20000;
        break;
    }

    if (t->kind == 0xe && State()->fromInlining && InlIsNormalCall(t)) {
        tagCALLGRAPHNODE *callee = GetCandidateEntry(t)->node;
        for (tagCALL *call = func->symbol->node->calls; call; call = call->next)
            if (call->callee == callee) {
                call->partiallyInlined = 1;
                break;
            }
    }

    Tuple *operand = t->src;
    int inDst = 0;
    for (;; operand = operand->next) {
        if (!operand) {
            if (inDst++)
                break;
            operand = t->dst;
            if (!operand)
                break;
        }
        if (!KindIn(operand, 0x7e))
            continue;
        if ((operand->type.bits & 0x1f000) == 0x5000)
            func->flags |= 0x80;
        else
            RdrSetXmmFlagsFromTuple(func, operand);
        unsigned char kind = operand->kind;
        if (kind == 2 || kind == 3) {
            tagSYM *sym = operand->sym;
            if (IsLocal(sym)) {
                tagSYM *base;
                if (parameters && (base = sym->base, SbvTestBit(parameters, base->key))) {
                    tagSYM *address = base->replacement;
                    Tuple *use = Tuple::MakeSym(SymExtractOpcode[address->kind],
                                                kind == 2 ? address->type : operand->type, address);
                    int offset = sym->offset - sym->base->offset;
                    if (offset) {
                        Tuple::MakeTmpBinary(0x52c, use->type, use, Tuple::MakeIntConst(use->type, offset),
                                             Tuple::InsertBefore, t);
                        use = t->prev->dst;
                    }
                    if (operand->kind == 2) {
                        use = Tuple::MakeIndir(0x4fe, operand->type, 0, 0, use, 0, 0,
                                               MIN(sym->align, AlignOfType(&operand->type)));
                        if (operand->field_1c & 0x80) {
                            Tuple::MakeTmpUnary(0x510, use->type, use, Tuple::InsertBefore, t);
                            use = t->prev->dst;
                        }
                    }
                    if (inDst) {
                        operand = Tuple::ReplaceDst(t, operand, use);
                    } else {
                        operand = Tuple::ReplaceSrc(t, operand, use);
                        tagSYMBOL *symbol = address->symbol;
                        if (KindIn(operand, 0x1e) && IsNoRestrict(symbol)) {
                            WpaBUProcessUses(func, t, WPA_PHASE_2, 0);
                            if (SSGetIsWpaNoRestrict(symbol))
                                ((SymbolFlags *)symbol)->noRestrict = 0;
                        }
                    }
                } else if (locals && SbvTestBit(locals, sym->key)) {
                    operand->sym = sym->replacement;
                }
            }
        }
        if (operand->kind == 2 || operand->kind == 3) {
            tagSYM *sym = operand->sym;
            if ((sym->field_b & 0x10) && (sym->kind == 4 || sym->kind == 3 || sym->kind == 5 || sym->kind == 6)
                && (1i64 << (unsigned char)(sym->align - 1)) > 16)
                func->flags2 |= 8;
        }
    }
}
