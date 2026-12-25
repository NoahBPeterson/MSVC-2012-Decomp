// build: ltcg
// PpSsaSignZeroExtendProp (ssapeeps.obj): joins a sign or zero extension with the move or extension that made its source.
struct TupleType {
    unsigned bits;                  // 0..11 the size in bytes, 12..16 the base type
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;             // 0x08
    char field_9[3];
    tagSYM *base;                   // 0x0c
    char field_10[0x10];
    unsigned number;                // 0x20
    char field_24[0x40];            // an entry of the register table is 0x64 bytes
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    unsigned char field_d[3];
    TupleType type;                 // 0x10
    int field_14;                   // 0x14
    Tuple *def;                     // 0x18: the definition of a use
    char field_1c[0xc];
    tagSYM *reg;                    // 0x28
    int field_2c;                   // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};

extern const unsigned long RegAttrib[];
struct ThreadState {
    char field_0[0x113f4];
    tagSYM *registers;              // 0x113f4
};
__declspec(thread) ThreadState tls_0;

unsigned long __fastcall MapOpcode(unsigned long op);
tagSYM *__fastcall RegGetSubReg(tagSYM *reg, int bits, int part);

// The real body (ssapeepscommon/definitions.cpp): the caller then knows that the address of its local does not escape.
__declspec(noinline) Tuple *__fastcall PpSsaFindDef(Tuple *use, Tuple **definition)
{
    Tuple *def = use->def;
    *definition = def;
    if (def) {
        int tag = def->field_14 & 3;
        __assume(tag <= 3);
        if ((unsigned char)tag == 2)
            return def->def;
    }
    return 0;
}

// The accessors check their operand after the read; c2 then keeps each read as a value of its own, as in the original.
static __forceinline unsigned char Kind(Tuple *t) { unsigned char kind = t->kind; __assume(t != 0); return kind; }
static __forceinline tagSYM *Reg(Tuple *t) { tagSYM *reg = t->reg; __assume(t != 0); return reg; }
static __forceinline Tuple *Def(Tuple *t) { return t->def; }
static __forceinline unsigned Op(Tuple *t) { unsigned op = t->opcode; __assume(t != 0); return op; }
static __forceinline unsigned short Size(Tuple *t) { const TupleType &type = t->type; return type.Size(); }
static __forceinline unsigned Bytes(Tuple *t) { return (unsigned short)t->type.bits & 0xfff; }

// Whether bit n is in the set. Two returns keep the mask as a value.
static __forceinline int MaskOf(unsigned n, int set)
{
    int mask = (1 << n) & set;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool IsPhysReg(Tuple *t)
{
    return Kind(t) == 1 && Reg(t) && Reg(t)->kind == 1;
}

// Whether the SSA form knows the definition of an operand.
static __forceinline bool HasDefinition(Tuple *t)
{
    if (!MaskOf(Kind(t), 6) && !MaskOf(Kind(t), 0x60))
        return false;
    if (IsPhysReg(t) && (RegAttrib[Reg(t)->number] & 4))
        return false;
    if (!Def(t))
        return false;
    return true;
}

// The three sign extensions: from a byte, from a word, any other. 0x160, 0x162 and 0x161 are the zero extensions.
static __forceinline int IsSignExtend(unsigned op)
{
    return op == 0x15b || op == 0x15d || op == 0x15c;
}

// The part of an operand's register that has the size of another operand.
static __forceinline tagSYM *SubRegister(Tuple *t, Tuple *like)
{
    return RegGetSubReg(&tls_0.registers[t->reg->base->number], Bytes(like) * 8, 0);
}

// @ 0x100816e0 forced 0,3,4,50,51,52,53,54,1,2,55,64,65,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,26,27,28,29,30,31,32,33,34,35,36,37,49,39,40,41,42,43,44,45,59,60,46,47,48,61,62,63,25~,66,56,57,58,5,38/67,68,69,70,71,72,73,74,75; shrinkwrap off; speed off; counts entry=2000 L7#1=100/1900 L10#1=900/1000 L11#2=4/991 L11#4=2/189 L11#6=40/147 L17#1=10/1740 L20#2=795/35 L21#1=10/925 L23#2=0/0 L25#2=0/0 L25#3=0/0 L27#2=205/10 L30#1=10/1690 L38#2=291/679 L39#1=347/565 L42#1=174/173 L44#1=26/42 L47#1=13/13 L57#2=10/1660 L57#3=10/1650 L64#1=30/1650; prio __tls_index$1 44; prio _changed$1 48; lines docs/forced/100816e0.txt
int __fastcall PpSsaSignZeroExtendProp(Tuple *t, Tuple **out)
{
    int changed = 0;
    Tuple *defSrc;                  // PpSsaFindDef's second result is not needed; the original has one slot for both
    Tuple *src = t->src;
    Tuple *def = PpSsaFindDef(src, &defSrc);

    if (!def)
        return 0;
    unsigned op = def->opcode;
    if (op != 0x13b) {              // not a move: an extension of the same sort as t
        if (op != 0x15b && op != 0x15d && op != 0x15c && op != 0x160 && op != 0x162 && op != 0x161)
            return 0;
        if (IsSignExtend(op) != IsSignExtend(Op(t)))
            return 0;
    }
    Tuple *defDst = def->dst;
    if (!IsPhysReg(defDst) || !HasDefinition(defDst))
        return 0;
    defSrc = def->src;
    if (op == 0x13b || op == 0x161) {
        if (defSrc->kind == 7 || defSrc->kind == 4)
            return 0;
        if (defSrc->kind == 3 && defSrc->opcode != 0x4fc)
            return 0;
        if (defSrc->kind == 5 && (Op(defSrc) == 0x502 || Op(defSrc) == 0x503))
            return 0;
        if (defSrc->kind == 6 && defSrc->opcode == 0x504)
            return 0;
    }
    if (!IsPhysReg(src) || !HasDefinition(src))
        return 0;
    Tuple *dst = t->dst;

    // The definition extends straight to the wider size.
    if (Size(dst) > Size(defDst)) {
        unsigned wider;
        int size = Size(defSrc);
        if (t->opcode == 0x15b || t->opcode == 0x15d || t->opcode == 0x15c) {
            if (size == 1)
                wider = 0x15b;
            else
                wider = size == 2 ? 0x15d : 0x15c;
        } else {
            if (size == 1)
                wider = 0x160;
            else
                wider = size == 2 ? 0x162 : 0x161;
        }
        def->opcode = MapOpcode(wider);
        defDst->type = dst->type;
        def->type = dst->type;
        defDst->reg = SubRegister(defDst, dst);
        changed = 1;
    }

    // The second extension adds nothing: a move.
    if (def->opcode != 0x13b && Size(defSrc) <= Size(src) && defDst->type.Size() >= dst->type.Size()) {
        t->opcode = MapOpcode(0x13b);
        src->type = dst->type;
        t->type = dst->type;
        src->reg = SubRegister(src, dst);
        changed = 1;
    }
    if (changed)
        *out = t;
    return changed;
}
