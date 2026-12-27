// build: ltcg
// Tuple::SetKind turns a tuple into one of another kind in place: it builds the class of that kind over it, which sets the
// kind and the vftable and leaves everything else as it is.
#include <new>

struct tagSYM;
unsigned long MapOpcode(unsigned long);

class Tuple {
public:
    static void SetKind(Tuple *t, unsigned char kind);
    static void ChangeToExtract(Tuple *t);
    static Tuple *ChangeToReg(Tuple *t, tagSYM *reg);
private:
    virtual int virtual_function_to_aid_debuggability();
public:
    int field_4;
    unsigned long opcode;
    unsigned char kind;
    char field_d[0x28 - 0xd];
    tagSYM *reg;
protected:
    __forceinline Tuple(unsigned char k) { kind = k; }
};

// One class for each kind: each constructor stores the vftable of its class.
class RegTuple : public Tuple { public: __forceinline RegTuple() : Tuple(0x1) {} private: virtual int virtual_function_to_aid_debuggability(); };
class SymTuple : public Tuple { public: __forceinline SymTuple() : Tuple(0x2) {} private: virtual int virtual_function_to_aid_debuggability(); };
class DataAddrTuple : public Tuple { public: __forceinline DataAddrTuple() : Tuple(0x3) {} private: virtual int virtual_function_to_aid_debuggability(); };
class CodeAddrTuple : public Tuple { public: __forceinline CodeAddrTuple() : Tuple(0x4) {} private: virtual int virtual_function_to_aid_debuggability(); };
class EaTuple : public Tuple { public: __forceinline EaTuple() : Tuple(0x5) {} private: virtual int virtual_function_to_aid_debuggability(); };
class IndirTuple : public Tuple { public: __forceinline IndirTuple() : Tuple(0x6) {} private: virtual int virtual_function_to_aid_debuggability(); };
class IntConstTuple : public Tuple { public: __forceinline IntConstTuple() : Tuple(0x7) {} private: virtual int virtual_function_to_aid_debuggability(); };
class FloatConstTuple : public Tuple { public: __forceinline FloatConstTuple() : Tuple(0x8) {} private: virtual int virtual_function_to_aid_debuggability(); };
class TextConstTuple : public Tuple { public: __forceinline TextConstTuple() : Tuple(0x9) {} private: virtual int virtual_function_to_aid_debuggability(); };
class RegSetTuple : public Tuple { public: __forceinline RegSetTuple() : Tuple(0xa) {} private: virtual int virtual_function_to_aid_debuggability(); };
class SymSetTuple : public Tuple { public: __forceinline SymSetTuple() : Tuple(0xb) {} private: virtual int virtual_function_to_aid_debuggability(); };
class OpTuple : public Tuple { public: __forceinline OpTuple() : Tuple(0xc) {} private: virtual int virtual_function_to_aid_debuggability(); };
class MbOpTuple : public Tuple { public: __forceinline MbOpTuple() : Tuple(0xd) {} private: virtual int virtual_function_to_aid_debuggability(); };
class CallTuple : public Tuple { public: __forceinline CallTuple() : Tuple(0xe) {} private: virtual int virtual_function_to_aid_debuggability(); };
class ReturnTuple : public Tuple { public: __forceinline ReturnTuple() : Tuple(0xf) {} private: virtual int virtual_function_to_aid_debuggability(); };
class QuestionTuple : public Tuple { public: __forceinline QuestionTuple() : Tuple(0x10) {} private: virtual int virtual_function_to_aid_debuggability(); };
class BranchTuple : public Tuple { public: __forceinline BranchTuple() : Tuple(0x11) {} private: virtual int virtual_function_to_aid_debuggability(); };
class IntrinsicTuple : public Tuple { public: __forceinline IntrinsicTuple() : Tuple(0x12) {} private: virtual int virtual_function_to_aid_debuggability(); };
class SwitchTuple : public Tuple { public: __forceinline SwitchTuple() : Tuple(0x13) {} private: virtual int virtual_function_to_aid_debuggability(); };
class ExceptTuple : public Tuple { public: __forceinline ExceptTuple() : Tuple(0x14) {} private: virtual int virtual_function_to_aid_debuggability(); };
class TupListTuple : public Tuple { public: __forceinline TupListTuple() : Tuple(0x15) {} private: virtual int virtual_function_to_aid_debuggability(); };
class PragmaTuple : public Tuple { public: __forceinline PragmaTuple() : Tuple(0x16) {} private: virtual int virtual_function_to_aid_debuggability(); };
class EntryTuple : public Tuple { public: __forceinline EntryTuple() : Tuple(0x17) {} private: virtual int virtual_function_to_aid_debuggability(); };
class ExitTuple : public Tuple { public: __forceinline ExitTuple() : Tuple(0x18) {} private: virtual int virtual_function_to_aid_debuggability(); };
class BlockTuple : public Tuple { public: __forceinline BlockTuple() : Tuple(0x19) {} private: virtual int virtual_function_to_aid_debuggability(); };
class LabelTuple : public Tuple { public: __forceinline LabelTuple() : Tuple(0x1a) {} private: virtual int virtual_function_to_aid_debuggability(); };
class SplitPointTuple : public Tuple { public: __forceinline SplitPointTuple() : Tuple(0x1b) {} private: virtual int virtual_function_to_aid_debuggability(); };
class BranchListTuple : public Tuple { public: __forceinline BranchListTuple() : Tuple(0x1c) {} private: virtual int virtual_function_to_aid_debuggability(); };
class CaseListTuple : public Tuple { public: __forceinline CaseListTuple() : Tuple(0x1d) {} private: virtual int virtual_function_to_aid_debuggability(); };
class CondSetterListTuple : public Tuple { public: __forceinline CondSetterListTuple() : Tuple(0x1e) {} private: virtual int virtual_function_to_aid_debuggability(); };
class DoLoopTuple : public Tuple { public: __forceinline DoLoopTuple() : Tuple(0x1f) {} private: virtual int virtual_function_to_aid_debuggability(); };

// @ 0x10148220 forced 0,1,4,5,64,2,3,24,25,10,11,12,13,26,27,28,29,36,37,6,7/8,9,14,15,16,17,18,19,20,21,22,23,30,31,32,33,34,35,38,39,40,41,42,43,62,63,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61
__declspec(noinline) void Tuple::SetKind(Tuple *t, unsigned char kind)
{
    switch (kind) {
    case 0x1: new (t) RegTuple; break;
    case 0x2: new (t) SymTuple; break;
    case 0x3: new (t) DataAddrTuple; break;
    case 0x4: new (t) CodeAddrTuple; break;
    case 0x5: new (t) EaTuple; break;
    case 0x6: new (t) IndirTuple; break;
    case 0x7: new (t) IntConstTuple; break;
    case 0x8: new (t) FloatConstTuple; break;
    case 0x9: new (t) TextConstTuple; break;
    case 0xa: new (t) RegSetTuple; break;
    case 0xb: new (t) SymSetTuple; break;
    case 0xc: new (t) OpTuple; break;
    case 0xd: new (t) MbOpTuple; break;
    case 0xe: new (t) CallTuple; break;
    case 0xf: new (t) ReturnTuple; break;
    case 0x10: new (t) QuestionTuple; break;
    case 0x11: new (t) BranchTuple; break;
    case 0x12: new (t) IntrinsicTuple; break;
    case 0x13: new (t) SwitchTuple; break;
    case 0x14: new (t) ExceptTuple; break;
    case 0x15: new (t) TupListTuple; break;
    case 0x16: new (t) PragmaTuple; break;
    case 0x17: new (t) EntryTuple; break;
    case 0x18: new (t) ExitTuple; break;
    case 0x19: new (t) BlockTuple; break;
    case 0x1a: new (t) LabelTuple; break;
    case 0x1b: new (t) SplitPointTuple; break;
    case 0x1c: new (t) BranchListTuple; break;
    case 0x1d: new (t) CaseListTuple; break;
    case 0x1e: new (t) CondSetterListTuple; break;
    case 0x1f: new (t) DoLoopTuple; break;
    }
}

// A second caller (src/tuple/operands.cpp), so that the link does not take SetKind's kind for a constant.
void Tuple::ChangeToExtract(Tuple *t)
{
    SetKind(t, t->kind == 3 ? 2 : 6);
}

// Turns an operand into a register operand. The whole-program link knows that SetKind leaves edx alone, and orders the
// start of the function by that.
// @ 0x10197300 exact
Tuple *Tuple::ChangeToReg(Tuple *t, tagSYM *reg)
{
    SetKind(t, 1);
    t->opcode = MapOpcode(0x4fb);
    t->reg = reg;
    return t;
}
