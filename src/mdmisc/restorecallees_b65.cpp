// build: ltcg
// Restoring the callee-saved registers before a return.

// A symbol; the first ones, in the thread's register table, are the physical registers.
struct tagSYM {
    char field_0[9];
    unsigned char flags;        // 0x10: the function uses the register
    char field_a[0x20 - 0xa];
    unsigned long field_20;     // register number
    char field_24[0x2c - 0x24];
    int encoding;
    char field_30[0x64 - 0x30];
};

struct tagFUNC {
    char field_0[0x58];
    int field_58;               // the frame register
    char field_5c[0x70 - 0x5c];
    int field_70;
    tagSYM *field_74;
    tagSYM *field_78;
    tagSYM *field_7c;
    tagSYM *field_80;
    char field_84[0x98 - 0x84];
    int field_98;
    char field_9c[1];
    unsigned char field_9d;
    unsigned char field_9e[0xac - 0x9e];
    unsigned field_ac;          // the registers that are saved with a move, one bit each
    char field_b0[0xe4 - 0xb0];
    unsigned field_e4;
    unsigned field_e8;
};

struct ThreadState {
    char field_8[0x113ec];
    tagSYM *regTable;           // 0x113f4
};
struct ThreadBlock {
    int field_0[2];
    ThreadState state;          // 0x8
};
__declspec(thread) ThreadBlock tls_0;

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    unsigned long opcode;       // 0x8
    char field_c[0xc];
    Tuple *prev;                // 0x18
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src,
                            void (*insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakePhysReg(unsigned long reg, TupleType type);
    static void InsertAfter(Tuple *where, Tuple *t);
    static Tuple *AppendDst(Tuple *t, Tuple *dst);
};

extern const unsigned long RegAttrib[];
extern TupleType g_103fa808, g_103fa804;

Tuple *MdmMakePopReg(int reg, Tuple *where);
Tuple *LoMakePopReg(int reg, Tuple *where);
unsigned long MapOpcode(unsigned long opcode);
tagSYM *MscGetCorrespondingXMMRegister(tagSYM *sym, int which);
Tuple *MdmRestoreIntReg(tagFUNC *func, unsigned long reg, Tuple *where, int off);
Tuple *MdmRestoreFloatReg(tagFUNC *func, unsigned long reg, Tuple *where, int off);

// As in frame.cpp: the caller relies on it leaving func and reg alone.
__declspec(noinline) int MdmIsOneOfFrameRegs(tagFUNC *func, unsigned long reg)
{
    return reg == func->field_58 || reg == func->field_74->field_20 || reg == func->field_7c->field_20 ||
           ((func->field_e8 & 0x4000000) && reg == 6);
}


static __forceinline tagSYM *RegTable()
{
    return *(tagSYM *volatile *)&tls_0.state.regTable;
}

static __forceinline unsigned SavedBitAt(unsigned reg)
{
    return 1u << (RegTable()[reg].encoding + (reg > 0x10 ? 0x10 : 0));
}

static __forceinline unsigned SavedBit(unsigned reg)
{
    return 1u << (tls_0.state.regTable[reg].encoding + (reg > 0x10 ? 0x10 : 0));
}

// Pops the registers that no move restores.
static __forceinline Tuple *PopRegisters(tagFUNC *func, Tuple *last, int pops, int moves, int count)
{
    if (moves > count) {
        if (moves - count >= pops)
            return last;
        pops += count - moves;
    }
    if (pops == 0)
        return last;
    for (unsigned popped = 0x10; popped >= 1; --popped) {
        if ((RegAttrib[popped] & 3) == 1 && (RegTable()[popped].flags & 0x10) &&
            !(func->field_ac & SavedBitAt(popped)) && !MdmIsOneOfFrameRegs(func, popped) && pops > 0) {
            --pops;
            last = LoMakePopReg(popped, last);
            last->opcode = MapOpcode(0x80);
        }
    }
    return last;
}

// @ 0x1006bdc0 forced 0,1,2,3,4,5,6,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,7,8,9,61,28,29,32,30,31,33,34,65,66,67,64,68,69,46,47,48,49,50,51,52,53,54,55,26,27,10,56,62,35,36,37,38,39,40,41,42,43,44,45,70,63,60,57,58,59/71,72,73,74,75,76,77; counts entry=1000 fill L4#1=990/10 L8#1=10/0 L13#1=1000/16000 L14#1=5000/11000 L14#2=9000/2000 L14#3=100/1900 L15#1=1800/100 L23#1=900/100 L23#2=100/0 L25#1=1000/0 L30#1=900/100 L32#1=900/100 L34#1=1000/0 L42#1=900/100 L43#1=100/1600 L45#1=500/1100 L45#2=100/1000 L45#3=900/100 L46#1=10/80 L57#1=900/100 L58#1=100/1600 L60#1=500/1100 L60#2=1000/100 L60#4=10/80 L70#1=900/100 L72#1=1000/16000 L73#1=6000/10000 L75#1=9900/100; speed off; reg _where$1 ebx; slot tv1081 -20; slot tv1080 -20; slot _where$1 -24; order 0 7 < 5; swap 144
Tuple *__fastcall RestoreCallees(tagFUNC *func, Tuple *where, int moves)
{
    Tuple *result = where;

    if (func->field_e4 & 0x80000) {
        ThreadState *state = &tls_0.state;
        __assume(state != 0);
        unsigned long reg = func->field_80->field_20;
        if (!(state->regTable[reg].flags & 0x10))
            result = MdmMakePopReg(reg, result);
    }
    int pops = 0;
    int count = 0;              // registers restored with a move
    for (unsigned counted = 0x10; counted >= 1; --counted) {
        if ((RegAttrib[counted] & 3) == 1 && (RegTable()[counted].flags & 0x10) && !MdmIsOneOfFrameRegs(func, counted)) {
            if (func->field_ac & SavedBitAt(counted))
                ++count;
            else
                ++pops;
        }
    }
    result = PopRegisters(func, result, pops, moves, count);

    if (func->field_74->field_20 != 5 && func->field_74 != func->field_78)
        result = MdmMakePopReg(func->field_74->field_20, result);
    if (func->field_e8 & 0x10000000) {
        result = Tuple::MakeUnary(0x1d4, g_103fa804, Tuple::MakePhysReg(2, g_103fa808), Tuple::MakePhysReg(5, g_103fa808),
                                  Tuple::InsertAfter, result);
        Tuple::AppendDst(result, Tuple::MakePhysReg(5, g_103fa808));
    }
    if (func->field_78->field_20 != 5)
        result = MdmMakePopReg(func->field_78->field_20, result);
    if (func->field_58)
        result = MdmMakePopReg(func->field_58, result);
    if (func->field_e8 & 0x4000000) {
        tagSYM *esi = &tls_0.state.regTable[6];
        if (func->field_7c != esi && func->field_74 != esi && func->field_78 != esi)
            result = MdmMakePopReg(6, result);
    }

    Tuple *tail = where->prev;
    int offset = func->field_70;
    if (count) {
        for (unsigned moved = 1; moved <= 0x10; ++moved) {
            if ((RegAttrib[moved] & 3) == 1 && (tls_0.state.regTable[moved].flags & 0x10) &&
                (func->field_ac & SavedBit(moved)) && !MdmIsOneOfFrameRegs(func, moved)) {
                if (moves) {
                    tail = MdmRestoreIntReg(func, moved, tail,
                        offset + (func->field_9e[func->field_9d - moves] + 1 + func->field_98) * 8);
                    --moves;
                } else {
                    offset -= 8;
                    tail = MdmRestoreIntReg(func, moved, tail, offset);
                }
            }
        }
    }
    if (moves) {
        for (unsigned restored = 1; restored <= 0x10; ++restored) {
            if ((RegAttrib[restored] & 3) == 1 && (tls_0.state.regTable[restored].flags & 0x10) &&
                !(func->field_ac & SavedBit(restored)) && !MdmIsOneOfFrameRegs(func, restored) && moves) {
                int slot = func->field_9e[func->field_9d - moves];
                tail = MdmRestoreIntReg(func, restored, tail, offset + (func->field_98 + 1 + slot) * 8);
                --moves;
            }
        }
    }

    int unit = 0x10;
    int excess = offset % unit;
    if (excess)
        offset -= excess;
    for (unsigned xmm = 0x140; xmm <= 0x14f; ++xmm) {
        if ((RegAttrib[xmm] & 3) == 1) {
            tagSYM *table = tls_0.state.regTable;
            if (table[MscGetCorrespondingXMMRegister(&table[xmm], 1)->field_20].flags & 0x10) {
                offset -= 0x10;
                tail = MdmRestoreFloatReg(func, xmm, tail, offset);
            }
        }
    }
    return result;
}
