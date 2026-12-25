// Lowering: the extra register masks passed to calls with packed float operands.
// Tuple is declared here and not taken from tuple.h: LoUseYMMXHRegsInCall needs its private operator new.
enum tagMEMPOOL { MP_HEAP = 0 };
struct tagSYM { char field_0[0x64]; };      // a register's symbol: those stand in a table
struct tagBV;

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    static bool EquivType(const TupleType &a, const TupleType &b);
};

class Tuple {
    static void *operator new(unsigned, tagMEMPOOL);
    virtual int virtual_function_to_aid_debuggability();
public:
    Tuple *next;                            // 0x04
    unsigned long opcode;                   // 0x08
    unsigned char kind, flags, field_e, condition;
    TupleType type;                         // 0x10
    int field_14;
    Tuple *prev;                            // 0x18
    unsigned operandFlags;                  // 0x1c
    unsigned short line, field_22;
    union { tagSYM *sym; tagBV *regs; };    // 0x24: `regs` in a tuple of kind KIND_REGSET

    __forceinline Tuple(unsigned char k) : kind(k) {}
    static Tuple *MakePhysRegInline(unsigned long op, unsigned long number, TupleType type);
    static Tuple *MakeRegSet(tagBV *bv);
    static Tuple *AppendDst(Tuple *t, Tuple *dst);
    static Tuple *FindDstRegInterf(Tuple *t, tagSYM *sym);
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
enum { KIND_REGSET = 0xa };                 // Tuple::kind: a set of registers

extern const unsigned long RegAttrib[];
extern const unsigned __int64 BIT_masks[];
extern TupleType g_103fa7e4;
unsigned long MapOpcode(unsigned long op);

// 64 bits of a sparse bit vector, from bit `base` on.
#pragma pack(push, 4)
struct tagSBV {
    unsigned long base;
    unsigned __int64 bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    tagSBV *ranges;
    unsigned char field_4;                  // the memory pool of its ranges
};
struct tagSBVNEXTPOS { char data[12]; };

extern __declspec(thread) void *tls_113f4;       // the physical registers, 0x64 bytes each
// The thread's state from offset 8 on, with the same table.
struct ThreadState {
    char field_8[0x113f4 - 8];
    tagSYM *registers;
};
extern __declspec(thread) ThreadState tls_8;

tagBV *BvAllocPbv(tagMEMPOOL pool);
tagSBV *SbvAlloc(tagBV *bv);
void SbvFree(tagBV *bv);
void SbvSetBit(tagBV *bv, unsigned long bit);
unsigned long SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
void SbvAnd(tagBV *dst, tagBV *src);
void SbvMinus(tagBV *dst, tagBV *src);

// @ 0x1019bcb0 forced 0,1,4,5,6,8,2,3,7
void __fastcall LoAddCallXMMXHRegs(Tuple *t)
{
    tagBV *bv = BvAllocPbv((tagMEMPOOL)1);
    bv->field_4 = 1;
    for (unsigned i = 0xc0; i <= 0xcf; ++i) {
        if ((RegAttrib[i] & 3) != 1) {
            if (!Tuple::FindDstRegInterf(t, (tagSYM *)((char *)tls_113f4 + i * 0x64)))
                SbvSetBit(bv, i);
        }
    }
    if (!bv->ranges) {
        SbvFree(bv);
        return;
    }
    Tuple::AppendDst(t, Tuple::MakeRegSet(bv));
}

// SbvGetOrAddNode and SbvSetBit, inlined (src/bitvect/insert.cpp), with the allocation as a call.
static __forceinline tagSBV *GetOrAddRange(tagBV *bv, unsigned long bit)
{
    unsigned long base = bit & ~63UL;
    tagSBV **link = &bv->ranges;
    tagSBV *range = *link;
    while (range) {
        if (range->base >= base) {
            if (range->base == base)
                return range;
            break;
        }
        link = &range->next;
        range = *link;
    }
    tagSBV *added = SbvAlloc(bv);
    added->base = base;
    added->next = *link;
    *link = added;
    return added;
}
static __forceinline void SetBit(tagBV *bv, unsigned long bit)
{
    tagSBV *range = GetOrAddRange(bv, bit);
    range->bits |= BIT_masks[bit & 63];
}

// Tuple::MakePhysReg, inlined. The original stores the type to the stack once more and never reads it. c2 keeps such a
// store when the address of one of the two copies goes to a function, also from a branch it later folds away. The check
// here is a guess that does this; for the constant opcode it leaves no code.
__forceinline Tuple *Tuple::MakePhysRegInline(unsigned long op, unsigned long number, TupleType type)
{
    TupleType saved = type;
    if (op == 0 && TupleType::EquivType(type, g_103fa7e4))
        return 0;
    ThreadState *state = &tls_8;
    __assume(state != 0);
    tagSYM *reg = &state->registers[number];
    RegTuple *leaf = new(MP_HEAP) RegTuple;
    leaf->opcode = MapOpcode(op);
    leaf->type = saved;
    leaf->sym = reg;
    leaf->reg = reg;
    return leaf;
}

// A call that is said to change all of ymm6 to ymm15 (0x76 to 0x7f) changes only the registers 0x86 to 0x8f: the former go
// out of its register sets, the latter become operands of their own. Those are the upper halves, as the function's name
// and the calling convention suggest (the called function keeps xmm6 to xmm15).
// @ 0x10142750 forced 0,1,4,5,2,6,8,9,12,15,16,17,18,20,21,22,23,24,26,27,28,7,19,11,13,14,25/3,10; frame align pad; prio _used$1 last
void LoUseYMMXHRegsInCall(Tuple *t)
{
    tagBV *available = BvAllocPbv((tagMEMPOOL)8);
    available->field_4 = 8;
    tagBV *used = BvAllocPbv((tagMEMPOOL)8);
    used->field_4 = 8;
    for (unsigned i = 0x76; i <= 0x7f; ++i) {
        SetBit(available, i);
        SetBit(used, i);
    }

    for (Tuple *dst = static_cast<OpTuple *>(t)->dst; dst; dst = dst->next) {
        if (dst->kind == KIND_REGSET) {
            SbvAnd(available, dst->regs);
            SbvMinus(dst->regs, used);
        }
    }

    tagSBVNEXTPOS pos;
    for (unsigned long bit = SbvNextEx(available, &pos); bit != ~0UL; bit = SbvNextEx(0, &pos))
        Tuple::AppendDst(t, Tuple::MakePhysRegInline(0x4fb, bit + 0x10, g_103fa7e4));
    SbvFree(available);
    SbvFree(used);
}
