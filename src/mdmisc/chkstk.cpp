// Growing the stack by an amount that may need its pages touched (mdmisc.obj).
#include "tuple.h"
#include "context.h"
extern TupleType g_103fa808;        // the type of an address
extern TupleType g_103fa810;        // the type of the condition codes

struct tagSYMBOL;
struct tagSYM {
    unsigned char field_0[0x64];
};


tagSYMBOL *libentry(const char *name, int, unsigned long);
Tuple *LoMakeTmpVarReg(TupleType type);

Tuple *LoMakeCall(unsigned long opcode, TupleType type, Tuple *dst, Tuple *address, unsigned char convention,
                  void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
int MdmNeedChkstk(unsigned __int64 size);

enum { REG_AX = 1, REG_SP = 5, REG_R10 = 0xb, REG_R11 = 0xc, REG_FLAGS = 0x161 };

// Subtracts size from the stack pointer in front of `where`; a call of __chkstk goes first unless size is a constant
// that needs none. Returns the subtraction.
// @ 0x100e8a90 forced conv ?LoMakeCall@@YIPAVTuple@@KVTupleType@@PAV1@1EP6IX11@Z1@Z dead=0,4,5; conv ?MakeCodeAddr@Tuple@@SIPAV1@KPAUtagSYMBOL@@@Z align; frame align on
Tuple *MdmGenChkstk(Tuple *size, Tuple *where)
{
    Tuple *amount = LoMakeTmpVarReg(g_103fa808);
    CContext *state = &tlsContext;
    __assume(state != 0);
    amount->reg = &state->registers[REG_AX];
    Tuple *last = Tuple::MakeUnary(0x13b, g_103fa808, amount, size, Tuple::InsertBefore, where);
    // volatile, and the assumption: the original reads the kind into a register before it compares it.
    unsigned char kind = *(volatile unsigned char *)&size->kind;
    __assume(kind <= 0x1f);
    if (kind != 7 || MdmNeedChkstk(*(unsigned __int64 *)&size->value)) {
        tagSYMBOL *chkstk = libentry("__chkstk", 0, 0);
        last = LoMakeCall(0, g_103fa808, Tuple::MakePhysReg(REG_FLAGS, g_103fa810),
                          Tuple::MakeCodeAddr(0x505, chkstk), 0, Tuple::InsertBefore, where);
        Tuple::AppendSrc(last, amount);
        Tuple::AppendDst(last, Tuple::MakePhysReg(REG_R10, g_103fa808));
        Tuple::AppendDst(last, Tuple::MakePhysReg(REG_R11, g_103fa808));
    }
    Tuple *grow = Tuple::MakeBinary(0x29e, g_103fa808, Tuple::MakePhysReg(REG_SP, g_103fa808),
                                    Tuple::MakePhysReg(REG_SP, g_103fa808), amount, Tuple::InsertAfter, last);
    Tuple::AppendDst(grow, Tuple::MakePhysReg(REG_FLAGS, g_103fa810));
    return grow;
}
