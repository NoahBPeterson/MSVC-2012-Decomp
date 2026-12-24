// Removing a tuple or replacing it with an xor of its XMM halves.
struct tagBV;
struct tagSYM {
    char pad_0[0xc];
    tagSYM *fullReg;                                   // +0xc
    char pad_10[0x10];
    unsigned regNumber;                                // +0x20
};
struct tagBLOCK;

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &o) : bits(o.bits) {}
    static bool __fastcall EquivType(const TupleType &, const TupleType &);
};

class Tuple {
public:
    void *vtable;                                      // 0x00
    Tuple *next;                                       // 0x04
    int opcode;                                        // 0x08
    unsigned char kind, flags, field_e, condition;     // 0x0c
    TupleType type;                                    // 0x10
    int field_14;                                      // 0x14
    Tuple *prev;                                       // 0x18
    tagBLOCK *block;                                   // 0x1c
    unsigned short line, field_22;                     // 0x20
    int field_24;                                      // 0x24
    tagSYM *reg;                                       // 0x28
    int field_2c;                                      // 0x2c
    Tuple *src;                                        // 0x30
    Tuple *dst;                               // 0x34

    static Tuple *__fastcall MakeBinary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *,
                                        void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *__fastcall MakePhysReg(unsigned long, TupleType);
    static void __fastcall InsertBefore(Tuple *, Tuple *);
    static void __fastcall Remove(Tuple *, int);
};

extern const TupleType g_103e8184, g_103e8188, g_103e818c;    // the types a register is not cleared for
extern TupleType g_103fa2b8;                                  // the type of a whole XMM register

tagSYM *__fastcall MscGetCorrespondingXMMRegister(tagSYM *, int);
void __fastcall FbvSetBit(tagBV *, unsigned long);
unsigned char __fastcall FbvTestBit(tagBV *, unsigned long);

struct RegBaseInner {
    char pad_0[0x20];
    unsigned baseReg;                                  // +0x20
};
struct RegBaseOuter {
    char pad_0[0x384c];
    RegBaseInner *inner;                               // +0x384c
};
struct TableAt113ec {
    char pad_0[0x113ec];
    RegBaseOuter *outer;                               // +0x113ec
};
extern __declspec(thread) TableAt113ec tls_8;

// @ 0x101a7180 forced 0,1,2,3,4,8,9,10,5,6,7; reg _bit$1 eax; reg t250 ecx; reg t249 ecx; reg t246 edx; reg t247 ecx; reg _t$1 ebx; prio _t$1 first; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1
void __fastcall LgoRemoveOrConvertToXor(Tuple *t, tagBV *zero, tagBV *written)
{
    Tuple *dst = t->dst;
    if (TupleType::EquivType(t->type, g_103e8184) ||
        TupleType::EquivType(t->type, g_103e8188) ||
        TupleType::EquivType(t->type, g_103e818c) ||
        dst->next != 0)
        return;

    unsigned number = MscGetCorrespondingXMMRegister(dst->reg, 0)->fullReg->regNumber;
    TableAt113ec *state = &tls_8;
    __assume(state != 0);
    unsigned bit = (number - state->outer->inner->baseReg) * 4;

    FbvSetBit(written, bit + 3);
    FbvSetBit(written, bit + 2);
    FbvSetBit(written, bit + 1);
    FbvSetBit(written, bit);

    // Nothing to do where the register is known to be zero already: the instruction goes either way.
    if (!FbvTestBit(zero, bit + 3) || !FbvTestBit(zero, bit + 2) || !FbvTestBit(zero, bit + 1)
            || !FbvTestBit(zero, bit)) {
        Tuple *reg = Tuple::MakePhysReg(MscGetCorrespondingXMMRegister(dst->reg, 0)->regNumber, g_103fa2b8);
        Tuple::MakeBinary(0x2b7, g_103fa2b8, reg, reg, reg, Tuple::InsertBefore, t);
    }
    Tuple::Remove(t, 0);
}
