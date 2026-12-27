// Combines the arguments of _mm_set_* and _mm256_set_*: each goes into a register, and unpacks join them two by two.
enum tagMEMPOOL { MEMPOOL_0 = 0 };
enum TyBaseType { FloatType = 5, XmmFloatType = 0xc, XmmDoubleType = 0xd, XmmIntType = 0xe };
enum TyFEAlign { DefaultAlign = 0 };

class TupleType {
    __declspec(noalias) void Init(TyBaseType, unsigned short size, TyFEAlign);
public:
    union {
        unsigned bits;                              // bits 0..11: the size, bits 12..16: the base type
        unsigned short lowBits;
    };
    TupleType(TyBaseType base, unsigned short size) { Init(base, size, DefaultAlign); }
    TupleType(unsigned all) : bits(all) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    TyBaseType BaseType() const { return (TyBaseType)((bits >> 12) & 0x1f); }
    unsigned short Size() const { return lowBits & 0xfff; }
    // noalias: c2 knew that this comparison writes nothing, and keeps values in registers over the call.
    static __declspec(noalias) bool EquivType(const TupleType &, const TupleType &);
};

class Tuple;
typedef void (*Insertion)(Tuple *, Tuple *);

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned long opcode;                           // 0x8
    unsigned field_c;
    TupleType type;                                 // 0x10
    char field_14[0x1c];
    Tuple *src;                                     // 0x30
    Tuple *dst;
    char field_38[0x10];
    unsigned short intrinNum;                       // 0x48

    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *ChangeLeafType(Tuple *, TupleType);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *MakeBinary(unsigned long, TupleType, Tuple *dst, Tuple *, Tuple *, Insertion, Tuple *where);
    static Tuple *MakeInstrNoSrc(unsigned long, TupleType, Tuple *dst, Insertion, Tuple *where);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *dst, Tuple *, Insertion, Tuple *where);
    static Tuple *PrependDst(Tuple *, Tuple *);
    static Tuple *UseLeaf(Tuple *);
};

struct tagINTRINOPCODEMAP {
    unsigned opcode;
    unsigned flags;                 // 0x400: the operands change places; 0x2c800: info is a type
    unsigned info;                  // a TupleType or, for a comparison, its condition
};
extern tagINTRINOPCODEMAP IntrinOpcodeMap[];
extern const int Vex_Opcodes[];           // the VEX form of each opcode
// The types of the XMM registers' contents, of the YMM registers' contents, and of an immediate byte.
extern TupleType g_103fa5f4, g_103fa5f8, g_103fa5fc, g_103fa5c4;
extern const TupleType g_103e818c;
extern const TupleType g_103e8188;
extern const TupleType g_103e8184;

// The pairs to join, in order; the last pair is joined by the instruction itself.
extern const signed char g_1001b2d0[];              // 2 values
extern const signed char g_1001b2d4[];              // 4
extern const signed char g_1003ee54[];              // 8
extern const signed char g_1003ee64[];              // 16
extern const signed char g_1003ee4c[];              // 4 in a YMM register
extern const signed char g_1003ee3c[];              // 8 in a YMM register

Tuple *CgiGetConstArg(Tuple *, Tuple *);
int CgiHasAnyConstantArg(Tuple *, int count, Tuple **const args);
void CgiMMCombineConstantArgs(Tuple *, int count, Tuple **const args, int);
void CgiReverseArgs(Tuple **const args, int count);
unsigned long LoMoveOpcode(TupleType);
Tuple *LoMakeTmpVarReg(TupleType);
unsigned long MapOpcode(unsigned long);

// Whether a type is one of the integers; the mask stays in a local, as c2 keeps the `and`.
static __forceinline int IsInteger(const TupleType &type)
{
    int mask = (1 << type.BaseType()) & 0x1e;
    return mask;
}

// A float, or an XMM register of them. The bits are read once.
static __forceinline int IsFloatOrXmm(const TupleType &type)
{
    unsigned all = type.bits;
    TyBaseType base = (TyBaseType)((all >> 12) & 0x1f);
    return base == FloatType || TupleType::EquivType(type, g_103fa5f4) || base == XmmFloatType && (unsigned short)(all & 0xfff) <= 16 ||
           TupleType::EquivType(type, g_103fa5f8) || base == XmmDoubleType && (unsigned short)(all & 0xfff) <= 16;
}

extern const void *g_typeSeen;                      // see its use: nothing is ever stored there

// @ 0x1014cba0 forced 0,1,2,3,5,6,7,8,9,12,13,14,15,30,32,33,34,43,44,45,46,48,49,51,52,53,55,56,58,60,64,65,66,67,68,73,74,76,77,78,79,81,61,63,75,16,17,47,69,70,72,35,36,37,38,39,40,41,42/4,10,11,29,18,19,26,20,21,22,23,24,25,27,28,31,50,54,57,59,62,71,80; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; frame align pad; reg _base$1 edi; reg _instr$1#1 ecx; reg t1016 eax; order 38 5 < 3
void CgiMMCombineArgsUsingUnpack(Tuple *instr, Tuple *call, int, Tuple **const args)
{
    Tuple *values[32];
    Tuple *constants[32];
    int number = call->intrinNum;
    TupleType type = instr->type;
    unsigned bits = type.bits;                      // read again after the calls that could change `type`
    int wide;
    if (sizeof(int) == 2)
        g_typeSeen = &type;                         // never true: `type` counts as visible to the calls, as in the original
    if (TupleType::EquivType(type, g_103fa5f4) || TupleType::EquivType(type, g_103fa5f8) ||
        TupleType::EquivType(type, g_103fa5fc)) {
        wide = 1;
        type = TupleType((TyBaseType)((bits >> 12) & 0x1f), 16);
        bits = type.bits;
    } else
        wide = 0;

    unsigned long opcode;
    const signed char *pairs;
    int count;
    switch (number) {
    case 0x1fe: case 0x1ff:
        opcode = 0x2ab;
        pairs = g_1001b2d4;
        count = 4;
        break;
    case 0x2ad: case 0x2ae:
        opcode = 0x2aa;
        pairs = g_1001b2d0;
        count = 2;
        break;
    case 0x30d: case 0x316:
        opcode = 0x1fa;
        pairs = g_1001b2d4;
        count = 4;
        break;
    case 0x30e: case 0x317:
        opcode = 0x1fc;
        pairs = g_1003ee54;
        count = 8;
        break;
    case 0x30f: case 0x318:
        opcode = 0x1f9;
        pairs = g_1003ee64;
        count = 16;
        break;
    case 0x546:
        opcode = 0x1fb;
        pairs = g_1001b2d0;
        count = 2;
        break;
    case 0x839: case 0x83f:
        opcode = 0x3e6;
        pairs = g_1003ee4c;
        count = 4;
        break;
    case 0x83a: case 0x840:
        opcode = 0x3e7;
        pairs = g_1003ee3c;
        count = 8;
        break;
    default:
        __assume(0);
    }
    if (IntrinOpcodeMap[number].flags & 0x400) {
        CgiReverseArgs(args, count);
        bits = type.bits;
    }

    // Two constants that make a pair are joined here and now.
    int hasConstants;
    if (count == 4 && CgiHasAnyConstantArg(instr, count, args)) {
        hasConstants = 1;
        for (int i = 0; i < 4; i++)
            constants[i] = CgiGetConstArg(instr, args[i]);
        const signed char *pair = pairs;
        for (int i = 0; i < 2; i++) {
            if (!constants[pair[0]] || !constants[pair[1]]) {
                constants[pair[0]] = 0;
                constants[pair[1]] = 0;
            }
            pair += 2;
        }
    } else
        hasConstants = 0;

    for (int i = 0; i < count; i++) {
        if (hasConstants && constants[i])
            continue;
        Tuple *arg = args[i];
        int size = arg->type.Size();
        if (IsInteger(arg->type) && size < 4) {
            unsigned long extend = size == 2 ? 0x162 : 0x160;
            TupleType wider(arg->type.BaseType(), 4);
            Tuple *extended = LoMakeTmpVarReg(wider);
            Tuple::MakeUnary(extend, wider, extended, arg, Tuple::InsertBefore, instr);
            arg = extended;
            size = 4;
        }
        TupleType argType = arg->type;
        Tuple *value;
        if (IsFloatOrXmm(argType)) {
            TupleType moved(FloatType, size);
            unsigned long move = LoMoveOpcode(moved);
            if (wide)
                move = Vex_Opcodes[move];
            value = LoMakeTmpVarReg(moved);
            Tuple::MakeUnary(move, moved, value, arg, Tuple::InsertBefore, instr);
            value = Tuple::Copy(value, MEMPOOL_0);
            Tuple::ChangeLeafType(value, type);
        } else {
            unsigned long move = LoMoveOpcode(TupleType(XmmIntType, size));
            if (wide)
                move = Vex_Opcodes[move];
            value = LoMakeTmpVarReg(type);
            Tuple::MakeUnary(move, type, value, arg, Tuple::InsertBefore, instr);
        }
        values[i] = value;
        bits = type.bits;
    }

    int left = count - 2;
    if (left > 0) {
        for (;;) {
            if (hasConstants && constants[pairs[1]]) {
                Tuple *joined = LoMakeTmpVarReg(bits);
                Tuple *move = Tuple::MakeInstrNoSrc(0x13b, type, joined, Tuple::InsertBefore, instr);
                Tuple *both[2];
                both[0] = constants[pairs[1]];
                both[1] = constants[pairs[0]];
                CgiMMCombineConstantArgs(move, 2, both, 0);
                if (wide)
                    move->opcode = MapOpcode(Vex_Opcodes[move->opcode]);
                values[pairs[0]] = joined;
            } else {
                Tuple::MakeBinary(opcode, bits, values[pairs[0]], values[pairs[0]], values[pairs[1]], Tuple::InsertBefore,
                                  instr);
            }
            pairs += 2;
            if (--left <= 0)
                break;
            bits = type.bits;
        }
    }

    const TupleType &result = instr->type;
    if (TupleType::EquivType(result, g_103e8184) || TupleType::EquivType(result, g_103e8188) ||
        TupleType::EquivType(result, g_103e818c)) {
        // The halves of a YMM register: insert the second above the first.
        Tuple::AppendSrc(instr, Tuple::UseLeaf(values[pairs[0]]));
        Tuple::ChangeLeafType(instr->src, result);
        Tuple::AppendSrc(instr, values[pairs[1]]);
        Tuple::AppendSrc(instr, Tuple::MakeIntConst(g_103fa5c4, 1));
    } else {
        Tuple::AppendSrc(instr, values[pairs[0]]);
        Tuple::AppendSrc(instr, values[pairs[1]]);
    }
    Tuple::PrependDst(instr, call->dst);
}
