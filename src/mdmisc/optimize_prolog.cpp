// Making a prolog shorter by addressing its saves from another register (mdmisc.obj).
class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};
extern TupleType g_103fa808;        // the type of an address

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct tagSYM {
    unsigned char field_0[8];
    unsigned char kind;             // 0x08: 1 a machine register
    unsigned char field_9;          // 0x09
    unsigned char field_a[0x20 - 0xa];
    unsigned long number;           // 0x20
    unsigned char field_24[0x64 - 0x24];
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned long opcode;           // 0x08
    unsigned char kind;             // 0x0c: 1 a register
    unsigned char field_d[0x20 - 0xd];
    unsigned short line;            // 0x20
    unsigned char field_22[6];
    union {
        tagSYM *reg;                // 0x28
        long value;                 // 0x28: of a constant, the lower half
    };
    unsigned char field_2c[4];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34

    static Tuple *MakePhysReg(unsigned long reg, TupleType type);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static void InsertBefore(Tuple *where, Tuple *t);
};

struct tagBLOCK {
    unsigned char field_0[0x1c];
    Tuple *first;                   // 0x1c
};

struct BlockList {
    tagBLOCK *head;
};

struct tagFUNC {
    unsigned char field_0[8];
    BlockList *blocks;              // 0x08
};

struct ThreadState {
    unsigned char field_0[0xdcec];
    int field_dcec;                 // 0x0dcec
    unsigned char field_dcf0[0xdd00 - 0xdcf0];
    int field_dd00;                 // 0x0dd00
    unsigned char field_dd04[0x10734 - 0xdd04];
    int field_10734;                // 0x10734
    unsigned char field_10738[0x113ec - 0x10738];
    tagSYM *registers;              // 0x113ec
};
extern __declspec(thread) ThreadState tls_8;

int MdmCountPrologSavings(tagFUNC *func, Tuple **instrs, int limit, int *count, Tuple **last, unsigned long reg);
int MdmSavePrologBytes(tagFUNC *func, Tuple *t, Tuple *leaf, Tuple *, unsigned long reg, long pushed, int isSource);

enum { REG_AX = 1, REG_SP = 5, REG_R11 = 0xc };

// The assertion after the read of dst's kind keeps the read apart until the registers are given out, and the barrier keeps
// the end of the test a block of its own: with both, every way out of the test reloads i, as in the original.
// Copies the stack pointer to rax or r11, whichever saves more bytes, and lets the prolog's saves go through it.
// @ 0x100487a0 forced 0,1,2,4,34,35,3,5,6,7,8,9,10,11,18,19,20,21,22,24,25,26,28,29,31,32,33,27,30,23,12,13,14,15,16,17; conv ?MdmCountPrologSavings@@YIHPAUtagFUNC@@PAPAVTuple@@HPAH1K@Z dead=2; conv ?MdmSavePrologBytes@@YIHPAUtagFUNC@@PAVTuple@@11KJH@Z dead=3; slot _count$1 -8; slot _best$1 -16; slot _reg$1 -12; reg _opcode$1 ecx; reg _count$1#2 edx
int MdmOptimizeProlog(tagFUNC *func)
{
    if (!tls_8.field_dcec || tls_8.field_10734 == 1)
        return 0;
    Tuple *instrs[128];
    Tuple *otherInstrs[128];
    Tuple **best;
    int count;
    unsigned long reg;
    Tuple *where;
    {
        Tuple *last;
        int savings;
        {
            int otherCount;
            int otherSavings;
            // The first count's slot is the count's own: its scope ends before the count is set.
            int first;
            {
                int firstCount;
                savings = MdmCountPrologSavings(func, instrs, 128, &firstCount, &last, REG_AX);
                otherSavings = MdmCountPrologSavings(func, otherInstrs, 128, &otherCount, &last, REG_R11);
                first = firstCount;
            }
            count = first;
            best = instrs;
            reg = REG_AX;
            if (otherSavings > savings) {
                savings = otherSavings;
                best = otherInstrs;
                count = otherCount;
                reg = REG_R11;
            }
        }
        if (savings < (tls_8.field_dd00 ? 4 : 1))
            return 0;
        for (where = func->blocks->head->first; where; where = where->next) {
            if (where == last || where == best[0])
                break;
        }
    }
    tls_8.registers[reg].field_9 |= 0x10;
    Tuple *base = Tuple::MakePhysReg(reg, g_103fa808);
    Tuple *copy = Tuple::MakeUnary(0x13b, g_103fa808, base, Tuple::MakePhysReg(REG_SP, g_103fa808),
                                   Tuple::InsertBefore, where);
    // The assumption makes c2 read the line number as an unsigned (movzx), as the original does.
    unsigned long line = where->line;
    __assume(line <= 0xffff);
    copy->line = (unsigned short)line;
    long pushed = 0;
    for (int i = 0; i < count; i++) {
        Tuple *t = best[i];
        unsigned long opcode = t->opcode;
        if (opcode == 0x29e) {
            Tuple *dst = t->dst;
            unsigned char kind = dst->kind;
            __assume(dst != 0);
            if (kind == 1 && dst->reg && dst->reg->kind == 1 && dst->reg->number == REG_SP) {
                pushed += t->src->next->value;
                continue;
            }
            _ReadWriteBarrier();
        }
        if (opcode == 0x81 || opcode == 0x1fd || opcode == 0x1fe) {
            pushed += 8;
        } else {
            Tuple *next;
            for (Tuple *leaf = t->src; leaf; leaf = next) {
                next = leaf->next;
                if (MdmSavePrologBytes(func, t, leaf, 0, reg, pushed, 1))
                    next = t->src;
            }
            for (Tuple *leaf = t->dst; leaf; leaf = next) {
                next = leaf->next;
                if (MdmSavePrologBytes(func, t, leaf, 0, reg, pushed, 0))
                    next = t->dst;
            }
        }
    }
    return 1;
}
