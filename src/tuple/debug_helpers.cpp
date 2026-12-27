// The tuple subclasses each expose one virtual helper used by the debugger. The value identifies the tuple kind.
// These never ran while the compiler was profiled: plain /O1 code, `mov eax, id; ret`.

// The base class. No tuple is one, so the original has no table for it and this is not in it; our files name it in the table
// that the compiler makes for the base while it builds one of the others.
class Tuple {
    virtual int virtual_function_to_aid_debuggability();
};
int Tuple::virtual_function_to_aid_debuggability() { return 0; }

// The same for classes that stand between Tuple and the others in optimize/{pureexpr,subq_100aca70,rebuildtuples}.cpp and
// reader/{subq_10148f10,gettuples}.cpp.
struct TupleBase {
    virtual int virtual_function_to_aid_debuggability();
};
int TupleBase::virtual_function_to_aid_debuggability() { return 0; }
class TupleHead {
    virtual int virtual_function_to_aid_debuggability();
};
int TupleHead::virtual_function_to_aid_debuggability() { return 0; }
class ListTuple {
    virtual int virtual_function_to_aid_debuggability();
};
int ListTuple::virtual_function_to_aid_debuggability() { return 0; }

class BlockTuple {
    virtual int virtual_function_to_aid_debuggability();
};
// @ 0x101e7a10 exact
int BlockTuple::virtual_function_to_aid_debuggability() { return 0x1396; }

class BranchListTuple {
    virtual int virtual_function_to_aid_debuggability();
};
// @ 0x101e7a20 exact
int BranchListTuple::virtual_function_to_aid_debuggability() { return 0x1456; }

class BranchTuple {
    virtual int virtual_function_to_aid_debuggability();
};
// @ 0x101e7a30 exact
int BranchTuple::virtual_function_to_aid_debuggability() { return 0x1306; }

class CallTuple {
    virtual int virtual_function_to_aid_debuggability();
};
// @ 0x101e7a40 exact
int CallTuple::virtual_function_to_aid_debuggability() { return 0x123c; }

class CaseListTuple {
    virtual int virtual_function_to_aid_debuggability();
};
// @ 0x101e7a50 exact
int CaseListTuple::virtual_function_to_aid_debuggability() { return 0x1440; }

class CodeAddrTuple {
    virtual int virtual_function_to_aid_debuggability();
};
// @ 0x101e7a60 exact
int CodeAddrTuple::virtual_function_to_aid_debuggability() { return 0x104c; }

class CondSetterListTuple {
    virtual int virtual_function_to_aid_debuggability();
};
// @ 0x101e7a70 exact
int CondSetterListTuple::virtual_function_to_aid_debuggability() { return 0x146b; }

class DataAddrTuple {
    virtual int virtual_function_to_aid_debuggability();
};
// @ 0x101e7a80 exact
int DataAddrTuple::virtual_function_to_aid_debuggability() { return 0x103c; }

class DoLoopTuple {
    virtual int virtual_function_to_aid_debuggability();
};
// @ 0x101e7a90 exact
int DoLoopTuple::virtual_function_to_aid_debuggability() { return 0x1382; }

class EaTuple {
    virtual int virtual_function_to_aid_debuggability();
};
// @ 0x101e7aa0 exact
int EaTuple::virtual_function_to_aid_debuggability() { return 0x108f; }

class EntryTuple {
    virtual int virtual_function_to_aid_debuggability();
};
// @ 0x101e7ab0 exact
int EntryTuple::virtual_function_to_aid_debuggability() { return 0x13d3; }

class ExceptTuple {
    virtual int virtual_function_to_aid_debuggability();
};
// @ 0x101e7ac0 exact
int ExceptTuple::virtual_function_to_aid_debuggability() { return 0x133c; }

class ExitTuple {
    virtual int virtual_function_to_aid_debuggability();
};
// @ 0x101e7ad0 exact
int ExitTuple::virtual_function_to_aid_debuggability() { return 0x13e7; }

class FloatConstTuple {
    virtual int virtual_function_to_aid_debuggability();
};
// @ 0x101e7ae0 exact
int FloatConstTuple::virtual_function_to_aid_debuggability() { return 0x10fb; }

class IndirTuple {
    virtual int virtual_function_to_aid_debuggability();
};
// @ 0x101e7af0 exact
int IndirTuple::virtual_function_to_aid_debuggability() { return 0x10a0; }

class IntConstTuple {
    virtual int virtual_function_to_aid_debuggability();
};
// @ 0x101e7b00 exact
int IntConstTuple::virtual_function_to_aid_debuggability() { return 0x10cc; }

class IntrinsicTuple {
    virtual int virtual_function_to_aid_debuggability();
};
// @ 0x101e7b10 exact
int IntrinsicTuple::virtual_function_to_aid_debuggability() { return 0x12bd; }

class LabelTuple {
    virtual int virtual_function_to_aid_debuggability();
};
// @ 0x101e7b20 exact
int LabelTuple::virtual_function_to_aid_debuggability() { return 0x13b3; }

class MbOpTuple {
    virtual int virtual_function_to_aid_debuggability();
};
// @ 0x101e7b30 exact
int MbOpTuple::virtual_function_to_aid_debuggability() { return 0x1223; }

class OpTuple {
    virtual int virtual_function_to_aid_debuggability();
};
// @ 0x101e7b40 exact
int OpTuple::virtual_function_to_aid_debuggability() { return 0x120c; }

class PragmaTuple {
    virtual int virtual_function_to_aid_debuggability();
};
// @ 0x101e7b50 exact
int PragmaTuple::virtual_function_to_aid_debuggability() { return 0x13f7; }

class QuestionTuple {
    virtual int virtual_function_to_aid_debuggability();
};
// @ 0x101e7b60 exact
int QuestionTuple::virtual_function_to_aid_debuggability() { return 0x12f1; }

class RegSetTuple {
    virtual int virtual_function_to_aid_debuggability();
};
// @ 0x101e7b70 exact
int RegSetTuple::virtual_function_to_aid_debuggability() { return 0x1125; }

class RegTuple {
    virtual int virtual_function_to_aid_debuggability();
};
// @ 0x101e7b80 exact
int RegTuple::virtual_function_to_aid_debuggability() { return 0x1008; }

class ReturnTuple {
    virtual int virtual_function_to_aid_debuggability();
};
// @ 0x101e7b90 exact
int ReturnTuple::virtual_function_to_aid_debuggability() { return 0x129d; }

class SplitPointTuple {
    virtual int virtual_function_to_aid_debuggability();
};
// @ 0x101e7ba0 exact
int SplitPointTuple::virtual_function_to_aid_debuggability() { return 0x1419; }

class SwitchTuple {
    virtual int virtual_function_to_aid_debuggability();
};
// @ 0x101e7bb0 exact
int SwitchTuple::virtual_function_to_aid_debuggability() { return 0x131c; }

class SymSetTuple {
    virtual int virtual_function_to_aid_debuggability();
};
// @ 0x101e7bc0 exact
int SymSetTuple::virtual_function_to_aid_debuggability() { return 0x1135; }

class SymTuple {
    virtual int virtual_function_to_aid_debuggability();
};
// @ 0x101e7bd0 exact
int SymTuple::virtual_function_to_aid_debuggability() { return 0x1019; }

class TextConstTuple {
    virtual int virtual_function_to_aid_debuggability();
};
// @ 0x101e7be0 exact
int TextConstTuple::virtual_function_to_aid_debuggability() { return 0x1114; }

class TupListTuple {
    virtual int virtual_function_to_aid_debuggability();
};
// @ 0x101e7bf0 exact
int TupListTuple::virtual_function_to_aid_debuggability() { return 0x1362; }
