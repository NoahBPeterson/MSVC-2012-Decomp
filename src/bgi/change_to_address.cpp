// build: ltcg
// ChangeToAddress (bgi.obj): turn an operand into the address of what it stands for. The whole-program link knows that
// IsVolatileAddr and Tuple::ChangeToAddress leave ecx (the operand) alone, so it is not saved over the two calls.
// InsertWriteCheck relies on the same of ChangeToAddress.
// Below are the real bodies of all it calls: IsVolatileAddr (bgi/extra.cpp, 0x101c88b0), Tuple::ChangeToAddress
// (tuple/operands.cpp, 0x1015a940) and Tuple::SetKind (0x10148220).
inline void *__cdecl operator new(unsigned, void *p) { return p; }

#include "accessors.h"
CHECKED_READ(line)
CHECKED_READ(module)

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short Size() const { return bits & 0xfff; }
};

class Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    Tuple *next;
    int opcode;
    unsigned char kind;                             // 0x0c
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                                 // 0x10
    int field_14;
    Tuple *prev;
    unsigned operandFlags;                          // 0x1c
    unsigned short line;                            // 0x20
    int field_24[3];
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34

    Tuple(unsigned char k) : kind(k) {}
    static void SetKind(Tuple *t, unsigned char kind);
    static void ChangeToAddress(Tuple *t);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *UseLeaf(Tuple *);
    static void Free(Tuple *);
};

enum { OPERAND_IS_USED = 0x40, OPERAND_IS_VOLATILE = 0x100 };

#define TUPLE_CLASS(NAME, KIND) \
    class NAME : public Tuple { \
        virtual int virtual_function_to_aid_debuggability(); \
    public: \
        NAME() : Tuple(KIND) {} \
    };
TUPLE_CLASS(RegTuple, 1)
TUPLE_CLASS(SymTuple, 2)
TUPLE_CLASS(DataAddrTuple, 3)
TUPLE_CLASS(CodeAddrTuple, 4)
TUPLE_CLASS(EaTuple, 5)
TUPLE_CLASS(IndirTuple, 6)
TUPLE_CLASS(IntConstTuple, 7)
TUPLE_CLASS(FloatConstTuple, 8)
TUPLE_CLASS(TextConstTuple, 9)
TUPLE_CLASS(RegSetTuple, 10)
TUPLE_CLASS(SymSetTuple, 11)
TUPLE_CLASS(OpTuple, 12)
TUPLE_CLASS(MbOpTuple, 13)
TUPLE_CLASS(CallTuple, 14)
TUPLE_CLASS(ReturnTuple, 15)
TUPLE_CLASS(QuestionTuple, 16)
TUPLE_CLASS(BranchTuple, 17)
TUPLE_CLASS(IntrinsicTuple, 18)
TUPLE_CLASS(SwitchTuple, 19)
TUPLE_CLASS(ExceptTuple, 20)
TUPLE_CLASS(TupListTuple, 21)
TUPLE_CLASS(PragmaTuple, 22)
TUPLE_CLASS(EntryTuple, 23)
TUPLE_CLASS(ExitTuple, 24)
TUPLE_CLASS(BlockTuple, 25)
TUPLE_CLASS(LabelTuple, 26)
TUPLE_CLASS(SplitPointTuple, 27)
TUPLE_CLASS(BranchListTuple, 28)
TUPLE_CLASS(CaseListTuple, 29)
TUPLE_CLASS(CondSetterListTuple, 30)
TUPLE_CLASS(DoLoopTuple, 31)

// A tuple of another kind in the same memory: the constructors set the kind and the virtual table, nothing else.
__declspec(noinline) void Tuple::SetKind(Tuple *t, unsigned char kind)
{
    switch (kind) {
    case 1: new (t) RegTuple; break;
    case 2: new (t) SymTuple; break;
    case 3: new (t) DataAddrTuple; break;
    case 4: new (t) CodeAddrTuple; break;
    case 5: new (t) EaTuple; break;
    case 6: new (t) IndirTuple; break;
    case 7: new (t) IntConstTuple; break;
    case 8: new (t) FloatConstTuple; break;
    case 9: new (t) TextConstTuple; break;
    case 10: new (t) RegSetTuple; break;
    case 11: new (t) SymSetTuple; break;
    case 12: new (t) OpTuple; break;
    case 13: new (t) MbOpTuple; break;
    case 14: new (t) CallTuple; break;
    case 15: new (t) ReturnTuple; break;
    case 16: new (t) QuestionTuple; break;
    case 17: new (t) BranchTuple; break;
    case 18: new (t) IntrinsicTuple; break;
    case 19: new (t) SwitchTuple; break;
    case 20: new (t) ExceptTuple; break;
    case 21: new (t) TupListTuple; break;
    case 22: new (t) PragmaTuple; break;
    case 23: new (t) EntryTuple; break;
    case 24: new (t) ExitTuple; break;
    case 25: new (t) BlockTuple; break;
    case 26: new (t) LabelTuple; break;
    case 27: new (t) SplitPointTuple; break;
    case 28: new (t) BranchListTuple; break;
    case 29: new (t) CaseListTuple; break;
    case 30: new (t) CondSetterListTuple; break;
    case 31: new (t) DoLoopTuple; break;
    }
}

__declspec(noinline) void Tuple::ChangeToAddress(Tuple *t)
{
    SetKind(t, t->kind == 2 ? 3 : 5);
}

__declspec(noinline) int IsVolatileAddr(Tuple *t)
{
    if (t->kind == 6 && t->src && (t->src->operandFlags & OPERAND_IS_VOLATILE))
        return 1;
    if (t->kind == 6 && t->dst && (t->dst->operandFlags & OPERAND_IS_VOLATILE))
        return 1;
    return 0;
}

extern TupleType g_103e79a4;                        // the type of an address

// @ 0x101c5cf0 exact
__declspec(noinline) void ChangeToAddress(Tuple *t)
{
    unsigned flags = t->operandFlags;
    if ((flags & OPERAND_IS_VOLATILE) && !IsVolatileAddr(t))
        t->operandFlags = flags & ~OPERAND_IS_VOLATILE;
    Tuple::ChangeToAddress(t);
    t->type = g_103e79a4;
}

struct tagFUNC { char field_0[0x48]; int baseLine; };
struct tagMOD { char field_0[0x398]; unsigned flags; };
// The thread's state from 0x90 on, where the whole-program link puts this file's variables.
struct ThreadState {
    char field_90[0x850 - 0x90];
    tagMOD *module;                                 // 0x850
    char field_854[0xdcb0 - 0x854];
    int absoluteLine;                               // 0xdcb0
    int field_dcb4[2];
    int line;                                       // 0xdcbc
};
extern __declspec(thread) ThreadState tls_90;
extern TupleType g_103e79ac;
int CanInsertRangeCheck(tagFUNC *fn, Tuple *t, Tuple *dst, __int64 size);
Tuple *BreakSDSU(Tuple *t);
void InsertWriteCheck(tagFUNC *fn, Tuple *t, Tuple *address, Tuple *size);

// Which kind of checks the module gets, in the bits 27 to 30 of its flags.
static __forceinline unsigned CheckMode() { return Read_module(&tls_90)->flags & 0x78000000; }

// Check a write through `dst` before the instruction, unless a range check of the index does.
// @ 0x101c7d80 forced conv ?CanInsertRangeCheck@@YIHPAUtagFUNC@@PAVTuple@@1_J@Z dead=0; reg _dst$1 edi; reg _t$1 ebx; reg _at$1 ebx
void InsertWriteCheck(tagFUNC *fn, Tuple *t, Tuple *dst)
{
    if ((CheckMode() == 0x8000000 || CheckMode() == 0x18000000 || CheckMode() == 0x28000000) &&
        CanInsertRangeCheck(fn, t, dst, dst->type.Size()))
        return;
    Tuple *at = BreakSDSU(t);
    tls_90.line = Read_line(at);
    if (Read_line(at))
        tls_90.absoluteLine = Read_line(at) + fn->baseLine;
    Tuple *size = Tuple::MakeIntConst(g_103e79ac, dst->type.Size());
    Tuple *address = Tuple::UseLeaf(dst);
    address->operandFlags &= ~OPERAND_IS_USED;
    ChangeToAddress(address);
    InsertWriteCheck(fn, at, address, size);
    if (!(size->operandFlags & OPERAND_IS_USED))
        Tuple::Free(size);
}
