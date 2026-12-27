// build: ltcg
// Lowering: loading an argument into the register it is passed in (lower.obj).
//
// The state's regs is the compiler's file of register symbols, 0x64 bytes each. g_100068d8, g_100068e8 and g_100068f8
// map an argument number to the register used for a general, a floating-point and a vector argument.

enum TyBaseType { };
enum TyFEAlign { };

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }

private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
};

struct tagSYMBOL;

// A symbol or a register: the type word, its base (the parent register), the next symbol of
// the same register, and for a register its number, size in bits and offset in bits.
struct tagSYM {
    unsigned type;                                      // 0x00
    tagSYMBOL *field_4;                                  // 0x04
    char field_8[4];                                    // 0x08
    tagSYM *base;                                       // 0x0c
    tagSYM *next;                                       // 0x10
    char field_14[0xc];                                 // 0x14
    int reg;                                            // 0x20
    int size;                                           // 0x24
    int offset;                                         // 0x28
    char field_2c[0x38];                                // 0x2c
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    void *block;
    unsigned short line;
    unsigned short field_22;
    union { int field_24; tagSYM *sym; };
    union { int field_28; tagSYM *reg; };
    int field_2c;
    Tuple *src;
    Tuple *dst;
    int field_38;
    unsigned char field_3c;
    char field_3d[3];
    int field_40;
    int field_44;
    unsigned short field_48;
    unsigned short field_4a;
    int field_4c;
    int field_50;
    int field_54;

    static Tuple *__fastcall MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                       void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
    static Tuple *__fastcall AppendSrc(Tuple *t, Tuple *src);
    static void __fastcall InsertAfter(Tuple *where, Tuple *t);
    static void __fastcall SetKind(Tuple *t, unsigned char kind);
    static void __fastcall ChangeMbOpToOp(Tuple *t, unsigned long op);
};

extern const int g_100068d8[4];
extern const int g_100068e8[4];
extern const int g_100068f8[4];
extern TupleType g_103fa7c0;
extern const TupleType g_103e7370;
extern const TupleType g_103e736c;
extern const TupleType g_103e7368;
extern unsigned g_103ea52c;
extern const int Vex_Opcodes[];
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

struct VexState {
    char field_0[0x364];
    unsigned char field_364;
};
struct ThreadState {
    char field_0[0x848];
    VexState *vex;                                      // 0x848
    char field_84c[0x113ec - 0x84c];
    tagSYM *regs;                                       // 0x113ec: the registers' symbols
};
__declspec(thread) unsigned char tls_0[0x113f8];

// The thread's state starts at offset 8 of its block. The __assume keeps the add of 8 apart from the member's offset.
static __forceinline ThreadState *State()
{
    ThreadState *state = (ThreadState *)(tls_0 + 8);
    __assume(state != 0);
    return state;
}
// The same where the original reads the member straight from the thread's block.
static __forceinline ThreadState *Thread()
{
    return (ThreadState *)(tls_0 + 8);
}

tagSYM *__fastcall SymMakeTmpVar(TupleType type);
tagSYM *__fastcall RegGetSubReg(tagSYM *sym, int size, int offset);

// The size of a type, as an int.
static __forceinline int SizeOf(const TupleType &type) { return (unsigned short)type.bits & 0xfff; }

static __forceinline bool IsVectorType(const TupleType &type)
{
    return (type.BaseType() == 0xc && SizeOf(type) <= 16) || (type.BaseType() == 0xd && SizeOf(type) <= 16) ||
           (type.BaseType() == 0xe && SizeOf(type) <= 16);
}

// The body of RegGetSubReg, for the places where the original compiler inlined it.
static __forceinline tagSYM *SubReg(tagSYM *sym, int size, int offset)
{
    if ((sym->type == g_103ea52c || ((sym->type & 0x1f000) == 0xd000 && SizeOf(*(TupleType *)&sym->type) <= 16)) &&
        size <= 32) {
        _ReadWriteBarrier();                            // the original reads the table's address again here
        sym = &Thread()->regs[sym->reg + 16];
    }
    for (tagSYM *sub = sym->base; ; sub = sub->next)
        if (size == sub->size && offset == sub->offset && !((sub->type ^ sym->type) & 0x1f000))
            return sub;
}

static __forceinline unsigned char UsesVex()
{
    unsigned char uses = Thread()->vex->field_364;
    __assume(Thread()->vex != 0);
    return uses;
}

// Make an operand the register itself.
static __forceinline void SetRegister(Tuple *t, tagSYM *reg)
{
    Tuple::SetKind(t, 1);
    t->opcode = 0x4fb;
    t->reg = reg;
}

unsigned long __fastcall MapOpcode(unsigned long op);
unsigned long __fastcall LoMOVorLEA(Tuple *t);
Tuple *__fastcall LoConvert(Tuple *t);
Tuple *__fastcall LoMakeTmpVarReg(TupleType type);

static __forceinline unsigned char FlagsOf(Tuple *t)
{
    unsigned char flags = *(unsigned char *)&t->field_40;
    __assume(t != 0);
    return flags;
}

static __forceinline int NeedsRegisterUse(Tuple *t)
{
    if ((FlagsOf(t) & 0x40) || FlagsOf(t) == 0x1c)
        return 1;
    return 0;
}

extern void *TupleTables[];

// A stand-in for SetKind (0x10148220), which constructs the tuple again as one of another kind. It shows the link that the
// call leaves ecx alone, so the operand stays there over it.
__declspec(noinline) void __fastcall Tuple::SetKind(Tuple *t, unsigned char kind)
{
    kind &= 0x1f;
    t->kind = kind;
    t->vtable = TupleTables[kind];
}

// Passes a kind it was given, so the link keeps the argument.
void ChangeKind(Tuple *t, int kind)
{
    Tuple::SetKind(t, (unsigned char)kind);
}

// @ 0x10147ae0 forced 0,1,2,4,5,6,7,8,10,12,14,16,19,20,24,25,29,30,31,32,34,35,41,42,43,44,46,52,33,45,3,21,23,48,50,51,15,22,11,47,49,38/9,13,17,18,26,27,28,36,37,39,40; reg _flag$1#1 edi; reg _op$1 esi; reg t766 eax; reg t815 ecx
void __fastcall LoLoadArgIntoReg(Tuple *a, Tuple *b, Tuple *c, int d)
{
    int flag = NeedsRegisterUse(a);

    if (b->type.BaseType() == 5 || b->type.bits == g_103e7370.bits || b->type.bits == g_103e736c.bits ||
        b->type.bits == g_103e7368.bits || IsVectorType(b->type)) {
        tagSYM *sub;
        // The volatile read keeps the size's computation between that of the number's address and its load.
        if (b->type.BaseType() == 5) {
            ThreadState *state = State();
            const int *number = &g_100068e8[d];
            __assume(number != 0);
            sub = RegGetSubReg(&state->regs[*number], (*(volatile unsigned short *)&b->type.bits & 0xfff) << 3, 0);
        } else {
            ThreadState *state = State();
            const int *number = &g_100068f8[d];
            __assume(number != 0);
            sub = RegGetSubReg(&state->regs[*number], (*(volatile unsigned short *)&b->type.bits & 0xfff) << 3, 0);
        }
        b->reg = sub;
        c->dst->reg = sub;
        c->opcode = (int)MapOpcode(LoMOVorLEA(c->src));
        if (flag) {
            TupleType made((TyBaseType)2, (unsigned short)SizeOf(c->type), (TyFEAlign)0xfff);
            TupleType type = made;
            Tuple *tmp = LoMakeTmpVarReg(type);
            tmp->reg = RegGetSubReg(&State()->regs[g_100068d8[d]], SizeOf(type) << 3, 0);
            Tuple::MakeUnary(0x13e, type, tmp, b, Tuple::InsertAfter, c);
            Tuple::AppendSrc(a, tmp);
        }
        return;
    }

    d = g_100068d8[d];
    *((unsigned char *)a + 0x41) |= 0x20;
    if (c->opcode == 0x524)
        Tuple::ChangeMbOpToOp(c, 0x50d);
    unsigned long op = LoMOVorLEA(c->src);
    if (UsesVex() && op - 1 <= 0x4f3)
        op = Vex_Opcodes[op];
    c->opcode = (int)op;

    int size;
    if (!flag) {
        size = SizeOf(c->type) << 3;
    } else {
        if (SizeOf(b->type) < 4) {
            tagSYM *tmp = SymMakeTmpVar(g_103fa7c0);
            b->sym = tmp;
            b->type = g_103fa7c0;
            Tuple *dst = c->dst;
            dst->sym = tmp;
            dst->type = g_103fa7c0;
            c->type = g_103fa7c0;
            c->opcode = (int)MapOpcode(0x514);
            c = LoConvert(c);
        }
        size = SizeOf(b->type) << 3;
    }

    SetRegister(c->dst, SubReg(&Thread()->regs[d], size, 0));
    SetRegister(b, SubReg(&Thread()->regs[d], size, 0));
}
