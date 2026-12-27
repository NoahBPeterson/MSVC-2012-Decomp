// build: /Zc:wchar_t-
// The MMX/SSE/AVX intrinsics whose instruction needs more than its operands in place: fixed registers, narrower operand
// types, another opcode.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

class Tuple;
struct tagSYMBOL;
enum tagMEMPOOL { MEMPOOL_0 = 0, MEMPOOL_1 = 1 };
enum TyBaseType { TYBT_UNKNOWN = 0, TYBT_XMM0 = 0xc, TYBT_XMM1 = 0xd, TYBT_XMM2 = 0xe };
enum TyFEAlign { TYFEA_DEFAULT = 0 };

class TupleType {
public:
    unsigned bits;                                  // bits 0..11: the size, bits 12..16: the base type
    __forceinline TupleType() {}                    // __forceinline: with a profile's counts c2 calls these otherwise
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned Size() const { return bits & 0xfff; }
private:
    void Init(TyBaseType, unsigned short, TyFEAlign);
};

struct tagSYM {
    char field_0[0x18];
    Tuple *def;
    char field_1c[0x48];
};

struct tagBV {
    int words;
    char pool;
};

typedef void (*Insertion)(Tuple *, Tuple *);

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned long opcode;
    unsigned char kind;                             // 1: a register; 7: a constant; 0xb: a symbol set
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    unsigned memFlags;
    int line;
    tagSYM *sym;
    union { tagSYM *reg; int value; };
    int field_2c;
    Tuple *src;
    Tuple *dst;
    int field_38;
    unsigned char field_3c;

    static void InsertBefore(Tuple *where, Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
    static Tuple *AppendSrc(Tuple *t, Tuple *leaf);
    static Tuple *AppendDst(Tuple *t, Tuple *leaf);
    static Tuple *PrependDst(Tuple *t, Tuple *leaf);
    static Tuple *UnlinkSrc(Tuple *t, Tuple *leaf);
    static Tuple *UnlinkDst(Tuple *t, Tuple *leaf);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *leaf);
    static Tuple *ChangeLeafType(Tuple *leaf, TupleType);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *Volatilize(Tuple *, int);
    static Tuple *MakeExcept(unsigned long, TupleType);
    static Tuple *MakePhysReg(unsigned long, TupleType);
    static Tuple *MakeReg(unsigned long, TupleType, tagSYM *, tagSYM *);
    static Tuple *MakeRegSet(tagBV *);
    static Tuple *MakeTmpReg(TupleType);
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *dst, Tuple *, Insertion, Tuple *where);
};

struct tagMOD {
    char field_0[0x364];
    unsigned char hasAvx;
};
// The state of the thread, reached through a pointer to its offset 8.
struct ThreadState {
    char field_0[0x848];
    tagMOD *module;
    char field_84c[0x113ec - 0x84c];
    tagSYM *registers;
};
extern __declspec(thread) char tls_8[];
extern __declspec(thread) tagSYM *tls_113f4;        // ThreadState::registers

extern TupleType g_103fa5bc, g_103fa5c4, g_103fa5d4, g_103fa5e4, g_103fa5e8, g_103fa5ec, g_103fa5f0, g_103fa600,
    g_103fa608, g_103fa60c;
extern const int Vex_Opcodes[];

__declspec(noreturn) void assert(const unsigned short *file, int line);
tagBV *BvAllocPbv(tagMEMPOOL);
void SbvSetBit(tagBV *, unsigned long);
Tuple *CgiLoadPrecolored(unsigned long, TupleType, Tuple *, Tuple *where);
unsigned long LoMOVorLEA(Tuple *);
unsigned long LoMoveOpcode(TupleType);
Tuple *LoMakeTmpVarReg(TupleType);
unsigned long MapOpcode(unsigned long);
tagSYM *RegGetSubReg(tagSYM *, int bits, int offset);
Tuple *SzoRetypeLeaf(Tuple *, TupleType, int);

// Reads the kind into a register before the compare, and what is read after it again.
static __forceinline unsigned char Read_kind(Tuple *t)
{
    unsigned char kind = t->kind;
    _ReadWriteBarrier();
    return kind;
}

// Loads the next leaf again, also right after a test of it.
static __forceinline Tuple *NextAgain(Tuple *t)
{
    return *(Tuple *volatile *)&t->next;
}

static __forceinline unsigned char HasAvx()
{
    ThreadState *state = (ThreadState *)tls_8;
    __assume(state != 0);
    unsigned char has = state->module->hasAvx;
    __assume(state->module != 0);
    return has;
}

static __forceinline int IsXmmType(Tuple *t)
{
    return (t->type.BaseType() == TYBT_XMM0 && ((unsigned short)t->type.bits & 0xfff) <= 0x10)
        || (t->type.BaseType() == TYBT_XMM1 && ((unsigned short)t->type.bits & 0xfff) <= 0x10)
        || (t->type.BaseType() == TYBT_XMM2 && ((unsigned short)t->type.bits & 0xfff) <= 0x10);
}

static __forceinline tagSYM *Registers()
{
    _ReadWriteBarrier();
    return tls_113f4;
}

// @ 0x101b02e0 forced 0,1,2,3,4,29,30,31,32,33,8,34,18,19,20,5,6,7,44,45,46,47,21,48,49,50,51,52,53,54,55,56,57,10,11,42,43,9,22,23,24,25,26,35,58,59,60,61,62,71,69/63,64,80,65,81,66,90,70,36,37,38,39,40,41~,119,99,100,94,101,102,120,121,67,68,103,107,108,113,109,116,117,110,111,114,118,115,87,88,112,93,72,82,83,84,91,92,85,28,76,77,73,74,75,86,89,12,13,14,15,16,17~,95,96,97,98,104,105,106,27,78,79; speed off; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; counts entry=653034 v@1=1:3000,2:10000,3:3000,4:1,5:3000,6:50000,7:3000,8:40000,9:3000,10:6000,12:6000,13:3000,14:30000,15:3000,16:30000,17:3000,18:30000,20:20000,21:3000,22:10000,23:3000,24:10000,26:200000,28:1,30:10000,31:3000,32:1,33:3000,34:1,36:10000,37:3000,38:1,39:3000,40:1,42:1,43:3000,44:1,45:3000,46:1,47:3000,48:1,50:10000,51:3000,52:1,53:3000,54:1,55:3000,56:1,57:3000,58:1,59:3000,60:1,62:1,64:1,66:1,68:1,70:1,72:1,74:1,76:1,78:1,80:1,82:1,84:1,86:1,87:3000,88:1,89:3000,90:1,91:3000,92:1,94:1,95:3000,96:1,98:1,99:3000,100:10000,102:10000,104:10000,106:10000,107:3000,108:10000,110:10000,111:3000,112:10000,113:3000,114:6000,116:6000,118:6000,119:3000 fill; reg s1952 eax; reg s1981 edx; reg s1955 eax; cse L117#2 off; reg t1616 ecx; order 22 7 < 4
void CgiMMIntrinExtraWorkNeeded(int intrin, Tuple *instr, Tuple *, int, Tuple **const args)
{
    Tuple *leaf;
    switch (intrin) {
    case 0x2a7: case 0x205: case 0x30a: case 0x5d7: case 0x804: case 0x806: case 0x80a: case 0x817:
        instr->src->field_3c = 1;
        break;
    case 0x20a: case 0x2b4: case 0x31b: case 0x805: case 0x807: case 0x80b:
        instr->dst->field_3c = 1;
        break;
    case 0x30b: case 0x31e:
        leaf = instr->src;
        Tuple::ChangeLeafType(leaf, g_103fa60c);
        break;
    case 0x31c:
        leaf = instr->dst;
        Tuple::ChangeLeafType(leaf, g_103fa60c);
        break;
    case 0x180:
        instr->type = g_103fa5c4;
        break;
    case 0x314:
        instr->opcode = MapOpcode(0x151);
        break;
    case 0x74f: case 0x756:
        instr->opcode = MapOpcode(((unsigned short)instr->type.bits & 0xfff) == 4 ? 0x13d : 0x13c);
        break;
    case 0x5da:
        Tuple::ChangeLeafType(instr->src, TupleType((TyBaseType)instr->type.BaseType(), 8, TYFEA_DEFAULT));
        break;
    case 0x5d9:
        SzoRetypeLeaf(instr->src, TupleType((TyBaseType)instr->type.BaseType(), 8, TYFEA_DEFAULT), 0);
        break;
    case 0x543: case 0x75b: {
        Tuple *leaf = instr->src;
        Tuple::UnlinkSrc(instr, leaf);
        Tuple *tmp = LoMakeTmpVarReg(leaf->type);
        Tuple *load = Tuple::MakeUnary(0x142, leaf->type, tmp, leaf, Tuple::InsertBefore, instr);
        tmp = LoMakeTmpVarReg(g_103fa5bc);
        load = Tuple::MakeUnary(0x151, g_103fa5bc, tmp, load->dst, Tuple::InsertBefore, instr);
        Tuple::AppendSrc(instr, load->dst);
        instr->type = g_103fa5bc;
        break;
    }
    case 0x542: case 0x75a: {
        Tuple *leaf = instr->src;
        Tuple::UnlinkSrc(instr, leaf);
        Tuple *tmp = LoMakeTmpVarReg(leaf->type);
        Tuple::MakeUnary(0x13b, leaf->type, tmp, leaf, Tuple::InsertBefore, instr);
        Tuple *tmp2 = LoMakeTmpVarReg(g_103fa5d4);
        Tuple *load = Tuple::MakeUnary(0x13e, tmp->type, tmp2, tmp, Tuple::InsertBefore, instr);
        Tuple::AppendSrc(instr, load->dst);
        instr->type = g_103fa5d4;
        break;
    }
    case 0x3f8: {
        instr->opcode = MapOpcode(0x13e);
        Tuple *leaf = instr->src;
        Tuple::UnlinkSrc(instr, leaf);
        Tuple *tmp = Tuple::MakeTmpVar(g_103fa600);
        tmp->memFlags |= 0x100;
        Tuple::Volatilize(Tuple::MakeUnary(0x13e, g_103fa600, tmp, leaf, Tuple::InsertBefore, instr), 1);
        Tuple::AppendSrc(instr, tmp);
        break;
    }
    case 0x1fb: case 0x31d: {
        Tuple *leaf = instr->src->next->next;
        Tuple::UnlinkSrc(instr, leaf);
        Tuple *tmp = LoMakeTmpVarReg(g_103fa5e8);
        ThreadState *state = (ThreadState *)tls_8;
        __assume(state != 0);
        tmp->reg = &state->registers[8];
        Tuple::MakeUnary(LoMOVorLEA(leaf), g_103fa5e8, tmp, leaf, Tuple::InsertBefore, instr);
        Tuple::AppendSrc(instr, tmp);
        break;
    }
    case 0x214: case 0x215: {
        int dstOffset, srcOffset;
        if (intrin == 0x215) {
            dstOffset = 0;
            srcOffset = 8;
        } else {
            srcOffset = 0;
            dstOffset = 8;
        }
        TupleType type = instr->type;
        TupleType half((TyBaseType)type.BaseType(), 8, TYFEA_DEFAULT);
        if (HasAvx()) {
            Tuple *tmp = LoMakeTmpVarReg(type);
            Tuple::MakeUnary(LoMoveOpcode(type), type, tmp, instr->src, Tuple::InsertBefore, instr);
            Tuple::ReplaceSrc(instr, instr->src, tmp);
            tmp = LoMakeTmpVarReg(type);
            Tuple::MakeUnary(LoMoveOpcode(type), type, tmp, instr->src->next, Tuple::InsertBefore, instr);
            Tuple::ReplaceSrc(instr, instr->src->next, tmp);
            TupleType narrow = half;
            SzoRetypeLeaf(instr->src, narrow, srcOffset);
            SzoRetypeLeaf(instr->src->next, narrow, srcOffset);
        } else {
            Tuple *tmp = Tuple::Copy(instr->dst, MEMPOOL_0);
            Tuple::MakeUnary(LoMoveOpcode(type), type, tmp, instr->src, Tuple::InsertBefore, instr);
            Tuple::UnlinkSrc(instr, instr->src);
            tmp = LoMakeTmpVarReg(type);
            Tuple::MakeUnary(LoMoveOpcode(type), type, tmp, instr->src, Tuple::InsertBefore, instr);
            Tuple::ReplaceSrc(instr, instr->src, tmp);
            TupleType narrow = half;
            instr->type = narrow;
            SzoRetypeLeaf(instr->dst, narrow, dstOffset);
            SzoRetypeLeaf(instr->src, narrow, srcOffset);
        }
        break;
    }
    case 0x776: {
        Tuple *source = instr->src;
        if (Read_kind(source->next) == 1)
            break;
        if (!IsXmmType(source->next))
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\cgintrin.c", 0x690);
        Tuple *second = source->next;
        if (Read_kind(second->next) != 7)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\cgintrin.c", 0x691);
        SzoRetypeLeaf(instr->src->next, g_103fa600, (second->next->value >> 6) * 4);
        instr->src->next->next->value &= 0x3f;
        break;
    }
    case 0x75f: case 0x762: case 0x764:
        Tuple::ReplaceSrc(instr, instr->src->next->next, CgiLoadPrecolored(0x90, instr->type, args[2], instr));
        break;
    case 0x792: case 0x793: case 0x799: case 0x79a: {
        Tuple *tmp = Tuple::MakeTmpReg(g_103fa608);
        tmp->reg = &tls_113f4[0x161];
        tmp->sym->def = instr;
        Tuple::AppendDst(instr, tmp);
        Tuple *except = Tuple::MakeExcept(0x577, g_103fa5ec);
        Tuple::AppendSrc(except, tmp);
        Tuple::InsertAfter(instr, except);
        break;
    }
    case 0x794: case 0x795: case 0x796: case 0x797: case 0x798:
    case 0x79b: case 0x79c: case 0x79d: case 0x79e: case 0x79f: {
        Tuple *tmp = LoMakeTmpVarReg(g_103fa5e4);
        tmp->reg = RegGetSubReg(&tls_113f4[2], ((unsigned short)tmp->type.bits & 0xfff) * 8, 0);
        Tuple::PrependDst(instr, tmp);
        break;
    }
    case 0x911: case 0x912: case 0x913: {
        Tuple *result = instr->dst;
        if (result->next == 0 || Read_kind(NextAgain(result)) == 0xb) {
            Tuple *flags = Tuple::MakePhysReg(0x161, g_103fa608);
            Tuple::UnlinkDst(instr, result);
            Tuple::PrependDst(instr, flags);
            Tuple::PrependDst(instr, result);
        }
        break;
    }
    case 0x7da: case 0x7dc: case 0x7de: case 0x7df: {
        Tuple *leaf = instr->src->next;
        if (Read_kind(leaf->next) != 7)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\cgintrin.c", 0x7f8);
        if (leaf->next->value > 7)
            instr->opcode = MapOpcode(Vex_Opcodes[instr->opcode]);
        break;
    }
    case 0x7ec: {
        tagBV *regs = BvAllocPbv(MEMPOOL_1);
        regs->pool = 1;
        for (unsigned i = 0x80; i <= 0x8f; i++)
            Tuple::AppendDst(instr, Tuple::MakeReg(0x4fb, g_103fa5f0, &Registers()[i], &Registers()[i]));
        for (unsigned i = 0x70; i <= 0x7f; i++)
            SbvSetBit(regs, i);
        Tuple::AppendSrc(instr, Tuple::MakeRegSet(regs));
        break;
    }
    case 0x7eb: {
        tagBV *regs = BvAllocPbv(MEMPOOL_1);
        regs->pool = 1;
        for (unsigned i = 0x70; i <= 0x7f; i++)
            SbvSetBit(regs, i);
        Tuple::AppendDst(instr, Tuple::MakeRegSet(regs));
        break;
    }
    }
}
