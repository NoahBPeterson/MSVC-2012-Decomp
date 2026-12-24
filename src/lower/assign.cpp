// build: ltcg
// Lowering: turning an assignment into a move, or into several where memory is copied that is not aligned for one.
class Tuple;
enum TyBaseType { TY_UINT = 2 };
enum TyFEAlign { ALIGN_DEFAULT = 0 };

class TupleType {
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
public:
    unsigned bits;                                  // bits 0..11: size, 12..16: base type
    __forceinline TupleType() {}
    __forceinline TupleType(TyBaseType base, unsigned short size) { Init(base, size, ALIGN_DEFAULT); }
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType &operator=(const TupleType &other) { bits = other.bits; return *this; }
    __forceinline unsigned Base() const { return bits >> 12 & 0x1f; }
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
};

struct tagSYM;
class Tuple {
public:
    int vtable;
    Tuple *next;
    unsigned long opcode;                           // 0x08
    unsigned char kind, flags, field_e, condition;  // 0x0c
    TupleType type;                                 // 0x10
    int field_14;
    Tuple *prev;
    unsigned operandFlags;
    unsigned short line, field_22;
    tagSYM *sym;                                    // 0x24
    unsigned pas;                                   // 0x28: the memory an address may refer to
    int field_2c;
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    int offset;                                     // 0x38
    unsigned char align;                            // 0x3c: 1 + the logarithm of an address's alignment

    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *MakeUnary(unsigned long op, TupleType type, Tuple *dst, Tuple *src,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeReg(unsigned long op, TupleType type, tagSYM *sym, tagSYM *reg);
    static Tuple *MakeIndir(unsigned long op, TupleType type, tagSYM *sym, long offset, Tuple *base, Tuple *index,
                            unsigned pas, unsigned char align);
    static void Remove(Tuple *t, int);
};

struct Module {
    char field_0[0x364];
    bool vex;                                       // 0x364: AVX encodings
    char field_365[0x394 - 0x365];
    unsigned flags_394;
};
// The thread's state, reached through a pointer to its offset 8.
struct LowerState {
    char field_8[0x850 - 8];
    Module *module;                                 // 0x850
};
struct ThreadBlock {
    char field_0[8];
    LowerState state;                               // 0x8
};
__declspec(thread) ThreadBlock tls_block;
static __forceinline LowerState *State() { LowerState *state = &tls_block.state; __assume(state != 0); return state; }

extern TupleType g_103fa7bc;                        // the type of an address
extern const int Vex_Opcodes[];

unsigned long LoMOVorLEA(Tuple *t);
unsigned long LoUnalignedMoveOpcode(TupleType type);
unsigned long MapOpcode(unsigned long opcode);
Tuple *LoMapAddr(Tuple *t);
Tuple *LoMakeTmpVarReg(TupleType type);
tagSYM *SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);
// A copy of src/misc/log2.cpp: with its body the link knows that it only computes, and moves the call out of a loop.
__declspec(noinline) long log2(unsigned long value)
{
    long exponent = 0;
    while (value >>= 1)
        ++exponent;
    return exponent;
}

// The assumptions keep the masks values (and eax, 0x60), as in the original.
static __forceinline unsigned IsMemory(Tuple *t)
{
    unsigned char kind = t->kind;
    unsigned mask = 1u << kind & 0x60;
    __assume(mask <= 0x60);
    return mask;
}
static __forceinline unsigned IsInteger(const TupleType &type)
{
    unsigned mask = 1u << type.Base() & 0x1e;
    __assume(mask <= 0x1e);
    return mask;
}
static __forceinline unsigned Alignment(Tuple *t) { return (unsigned)(1ui64 << (unsigned char)(t->align - 1)); }

// MapOpcode, inline.
static __forceinline unsigned long MapOpcodeInline(unsigned long opcode)
{
    if (State()->module->vex && opcode - 1 <= 0x4f3)
        return Vex_Opcodes[opcode];
    return opcode;
}

// @ 0x10146d30 forced 0,1,2,3,4,5,6,7,8,9,13,14,16,15~/17,26,18,19,20,21,22,23,24,25,12,10,11; counts entry=1000 fill; speed off; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; swap 60; swap 63
Tuple *LoAssign(Tuple *t)
{
    Tuple *dst = t->dst;
    Tuple *src = t->src;
    if (IsMemory(dst) && IsMemory(src) && IsInteger(t->type)) {
        unsigned srcAlign = Alignment(src);
        unsigned dstAlign = Alignment(dst);
        unsigned size = t->type.Size();
        if (dstAlign == srcAlign && size == dstAlign || !(State()->module->flags_394 & 0x10000000)) {
            t->opcode = MapOpcode(LoMOVorLEA(src));
            return t;
        }
        unsigned piece = srcAlign < dstAlign ? srcAlign : dstAlign;
        Tuple *dstAddr = LoMapAddr(dst);
        Tuple *srcAddr = LoMapAddr(src);
        Tuple *dstReg = LoMakeTmpVarReg(g_103fa7bc);
        Tuple *srcReg = LoMakeTmpVarReg(g_103fa7bc);
        Tuple::MakeUnary(LoMOVorLEA(dstAddr), g_103fa7bc, dstReg, dstAddr, Tuple::InsertBefore, t);
        Tuple::MakeUnary(LoMOVorLEA(srcAddr), g_103fa7bc, srcReg, srcAddr, Tuple::InsertBefore, t);
        unsigned srcPas = src->pas;
        unsigned dstPas = dst->pas;
        Tuple *value = LoMakeTmpVarReg(g_103fa7bc);
        Tuple *last;
        unsigned offset = 0;
        for (; piece >= 1; piece >>= 1) {
            if (offset + piece <= size) {
                do {
                    TupleType type;
                    type = TupleType(TY_UINT, piece);
                    Tuple *reg = Tuple::MakeReg(0x4fb, type, SymMakeEquiv(value->sym, type, piece, 0), 0);
                    Tuple *from = Tuple::MakeIndir(0x4fe, type, 0, offset, srcReg, 0, srcPas, (unsigned char)log2(piece) + 1);
                    Tuple *to = Tuple::MakeIndir(0x4fe, type, 0, offset, dstReg, 0, dstPas, (unsigned char)log2(piece) + 1);
                    Tuple::MakeUnary(0x13b, type, reg, from, Tuple::InsertBefore, t);
                    last = Tuple::MakeUnary(0x13b, type, to, reg, Tuple::InsertBefore, t);
                    offset += piece;
                } while (offset + piece <= size);
            }
        }
        Tuple::Remove(t, 0);
        return last;
    }
    unsigned long op = LoMOVorLEA(src);
    if (op != 0x114 && op != LoMOVorLEA(dst))
        op = LoUnalignedMoveOpcode(t->type);
    t->opcode = MapOpcodeInline(op);
    return t;
}
