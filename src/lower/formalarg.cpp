// build: ltcg
// Lowering: give a formal argument its register, and store the register where the function expects the argument.
class Tuple;
enum tagMEMPOOL { MP_HEAP = 0 };

class TupleType {
public:
    unsigned bits;                                  // bits 0..11: size, 12..16: base type
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType &operator=(const TupleType &other) { bits = other.bits; return *this; }
    __forceinline bool IsBase(unsigned base) const { return (bits & 0x1f000) == base << 12; }
    __forceinline int Bits() const { return (bits & 0xfff) * 8; }
};

struct tagSYMBOL;
// A symbol, or a register: those stand in a table, 0x64 bytes each.
struct tagSYM {
    char field_0[4];
    tagSYMBOL *symbol;                      // 0x04
    unsigned char kind;                     // 0x08
    unsigned char flags;                    // 0x09
    char field_a[2];
    tagSYM *root;                           // 0x0c
    tagSYM *nextEquiv;                      // 0x10
    char field_14[0xc];
    unsigned long number;                   // 0x20: of a register
    char field_24[0x40];
};

class Tuple {
    static void *operator new(unsigned, tagMEMPOOL);
    virtual int virtual_function_to_aid_debuggability();
public:
    Tuple *next;
    unsigned long opcode;
    unsigned char kind, flags, field_e, condition;
    TupleType type;                         // 0x10
    int field_14;
    Tuple *prev;                            // 0x18
    unsigned operandFlags;                  // 0x1c
    unsigned short line;                    // 0x20
    unsigned short field_22;
    tagSYM *sym;                            // 0x24

    __forceinline Tuple(unsigned char k) : kind(k) {}
    static Tuple *MakePhysRegInline(unsigned long number, TupleType type);

    static void InsertAfter(Tuple *where, Tuple *t);
    static Tuple *MakeReg(unsigned long op, TupleType type, tagSYM *sym, tagSYM *reg);
    static Tuple *MakeIndir(unsigned long op, TupleType type, tagSYM *sym, long off, Tuple *base, Tuple *index,
                            unsigned pas, unsigned char segment);
    static Tuple *MakeUnary(unsigned long op, TupleType type, Tuple *dst, Tuple *src,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeExcept(unsigned long op, TupleType type);
    static Tuple *AppendDst(Tuple *t, Tuple *dst);
};
class RegTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    tagSYM *reg;                            // 0x28
    __forceinline RegTuple() : Tuple(1) {}
};
class OpTuple : public Tuple {
public:
    int field_28[2];
    Tuple *src;                             // 0x30
    Tuple *dst;                             // 0x34
};

struct tagFUNC;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

// What is compiled for.
struct Module {
    char field_0[0x364];
    bool vex;                               // 0x364: AVX encodings
};

// The thread's state, reached through a pointer to its offset 8.
struct LowerState {
    char field_8[0x850 - 8];
    Module *module;                         // 0x850
    char field_854[0xdcf4 - 0x854];
    int managed;                            // 0xdcf4
    char field_dcf8[0x113f4 - 0xdcf8];
    tagSYM *registers;                      // 0x113f4
    char field_113f8[0x116b8 - 0x113f8];
    int field_116b8;                        // 0x116b8
    int argRegisters;                       // 0x116bc: argument registers taken so far
};
struct ThreadBlock { char field_0[8]; LowerState state; };
__declspec(thread) ThreadBlock tls_block;
static __forceinline LowerState *State() { LowerState *state = &tls_block.state; __assume(state != 0); return state; }

extern const int g_100068d8[];              // register numbers of the arguments
extern const int g_100068e8[];              // and of those of base type 5
extern TupleType g_103fa7b8;                // the type of an address

int LoFindArgReg();
tagSYM *RegGetSubReg(tagSYM *reg, int bits, int offset);
unsigned long LoMoveOpcode(TupleType type);
tagSYM *SymMakeTmpVar(TupleType type);
unsigned SSGetPASIndex(tagSYMBOL *symbol);

// A copy of tuple.obj's (0x100c0750): it leaves ecx alone, and its callers count on that.
extern const int Vex_Opcodes[];
__declspec(noinline) unsigned long MapOpcode(unsigned long opcode)
{
    LowerState *state = &tls_block.state;
    __assume(state != 0);
    if (state->module->vex && opcode - 1 <= 0x4f3)
        return Vex_Opcodes[opcode];
    return opcode;
}
// Invented: a second caller, so the link does not take the opcode for a constant.
unsigned long MapOpcodeElsewhere(unsigned long opcode)
{
    return MapOpcode(opcode);
}

__forceinline Tuple *Tuple::MakePhysRegInline(unsigned long number, TupleType type)
{
    tagSYM *reg = &State()->registers[number];
    RegTuple *t = new(MP_HEAP) RegTuple;
    t->opcode = MapOpcode(0x4fb);
    t->sym = reg;
    t->reg = reg;
    t->type = type;
    return t;
}

// The index of the next free argument register, or -1.
static __forceinline int NextArgReg()
{
    if (State()->argRegisters < 4)
        return State()->argRegisters++;
    return -1;
}

// @ 0x10064e40 forced 0,4,5,6,7,9,13,14,15,16,17,18,19,20,21,22,23,3,10,11,29,30,31,32,2,12,1,8,24,25/26,27,28; counts entry=1000 fill; speed off; order 3 5 < 3; order 7 10 < 4; order 9 11 < 14; order 18 8 < 2; order 18 9 < 3
unsigned long LoAllocFormalArgReg(tagFUNC *, Tuple *entry, Tuple *arg, Tuple *where, int *offset, Tuple **last)
{
    TupleType type = arg->type;
    tagSYM *reg;
    unsigned long op;
    if (type.IsBase(5)) {
        int n = LoFindArgReg();
        if (n == -1)
            return 0;
        reg = RegGetSubReg(&State()->registers[g_100068e8[n]], type.Bits(), 0);
        op = LoMoveOpcode(type);
    } else {
        int n = NextArgReg();
        if (n == -1)
            return 0;
        reg = RegGetSubReg(&State()->registers[g_100068d8[n]], type.Bits(), 0);
        op = LoMoveOpcode(type);
    }
    Tuple *move;
    // restrict: the original pushes the offset before it stores the type of the base register.
    const int *__restrict from = offset;
    if (State()->managed && !FWvmSafe.value && !State()->field_116b8) {
        Tuple *tmp = Tuple::MakeReg(0x4fb, type, SymMakeTmpVar(type), reg);
        move = Tuple::MakeUnary(op, type, arg, tmp, Tuple::InsertAfter, where);
        if (!*last)
            *last = Tuple::MakeExcept(0x577, g_103fa7b8);
        Tuple::AppendDst(*last, tmp);
    } else {
        unsigned pas;
        if (State()->managed && !FWvmSafe.value)
            pas = SSGetPASIndex(arg->sym->root->symbol);
        else
            pas = 0;
        move = Tuple::MakeUnary(op, type,
                                Tuple::MakeIndir(0x4fe, type, 0, *from, Tuple::MakePhysRegInline(5, g_103fa7b8), 0, pas, 0xff),
                                Tuple::MakePhysRegInline(reg->number, type), Tuple::InsertAfter, where);
        if (!(arg->sym->flags & 2))
            for (tagSYM *sym = arg->sym->root; sym; sym = sym->nextEquiv)
                sym->flags |= 2;
        static_cast<OpTuple *>(move)->dst->operandFlags |= 0x2000;
    }
    // Through a volatile: with it c2 keeps the stores of the two copied types, which nothing reads, as in the original.
    *(volatile unsigned short *)&move->line = entry->line;
    *offset += 8;
    return 8;
}
