// build: /O2
// Tuple::MakeBranch (tuple.obj): a branch to a label, with its source operands, its entry in the label's list of
// branches and the instruction that sets its condition. MapOpcode, AddToBranchList, MakeLabelRef and
// MakeCondSetterList are inlined.
#include <string.h>
#include <new>
#pragma intrinsic(memset)

enum tagMEMPOOL { MP_HEAP = 0 };

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x3f];
    int branchCount;                            // 3f
};
#pragma pack(pop)

struct tagMOD {
    char field_0[0x364];
    unsigned char vex;                          // 364
};

class Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    typedef void (__fastcall *Insert)(Tuple *, Tuple *);
    Tuple *next;                                // 04
    unsigned long opcode;                       // 08
    unsigned char kind, flags, allocationFlags; // 0c
    unsigned char condition;
    Tuple(unsigned char k) : kind(k) {}
    static Tuple *MakeBranch(unsigned long opcode, unsigned char condition, Tuple *label, Tuple *src, Tuple *setter,
                             Insert insert, Tuple *where);
    static Tuple *UseLeaf(Tuple *);
    static void AppendSrcMemRefRegs(Tuple *, Tuple *);
};
class TypedTuple : public Tuple {
public:
    unsigned type, field_14;                    // 10
    Tuple *prev;
    unsigned operandFlags;                      // 1c
    unsigned short line, field_22;              // 20
    TypedTuple(unsigned char k) : Tuple(k) {}
};
class CodeAddrTuple : public TypedTuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    tagSYMBOL *symbol;                          // 24
    unsigned field_28;
    CodeAddrTuple() : TypedTuple(4) {}
};
class BranchListTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    Tuple *branch;                              // 10
    BranchListTuple *tail;                      // 14
    unsigned field_18;
    BranchListTuple() : Tuple(0x1c) {}
};
class CondSetterListTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    Tuple *setter;                              // 10
    CondSetterListTuple() : Tuple(0x1e) {}
};
class LabelTuple : public TypedTuple {
public:
    unsigned field_24, field_28;
    tagSYMBOL *symbol;                          // 2c
    BranchListTuple *branches;                  // 30
};
class BranchTuple : public TypedTuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    unsigned field_24, field_28, field_2c;
    Tuple *src, *dst;                           // 30
    unsigned field_38;
    CondSetterListTuple *setters;               // 3c
    unsigned field_40, field_44;
    BranchTuple() : TypedTuple(0x11) {}
};

extern __declspec(thread) Tuple *tls_6fc[];     // freed tuples by size
extern __declspec(thread) tagMOD *tls_850;
extern __declspec(thread) unsigned short tls_dcbc;
extern const int Vex_Opcodes[];
char *getmem(unsigned, unsigned);

template<class T> static __forceinline T *MakeTuple()
{
    Tuple *t = tls_6fc[sizeof(T)];
    if (t) {
        tls_6fc[sizeof(T)] = t->next;
        memset(t, 0, sizeof(T));
    } else {
        t = (Tuple *)getmem(MP_HEAP, sizeof(T));
    }
    __assume(t != 0);
    t->allocationFlags |= 1;
    return ::new (t) T;
}

static __forceinline unsigned char IsVex(tagMOD *module)
{
    unsigned char vex = module->vex;
    __assume(module != 0);
    return vex;
}

static __forceinline unsigned long MapOpcode(unsigned long opcode)
{
    if (IsVex(tls_850) && opcode - 1 <= 0x4f3)
        return Vex_Opcodes[opcode];
    return opcode;
}

static __forceinline tagSYMBOL *SymbolOf(LabelTuple *label)
{
    tagSYMBOL *target = label->symbol;
    __assume(label != 0);
    return target;
}

static __forceinline void AddToBranchList(LabelTuple *label, Tuple *branch)
{
    BranchListTuple *node = MakeTuple<BranchListTuple>();
    node->branch = branch;
    if (label->branches)
        label->branches->tail->next = node;
    else
        label->branches = node;
    label->branches->tail = node;
    ++SymbolOf(label)->branchCount;
}

static __forceinline tagSYMBOL *Read(tagSYMBOL **symbol)
{
    tagSYMBOL *v = *symbol;
    __assume(symbol != 0);
    return v;
}

static __forceinline Tuple *MakeLabelRef(LabelTuple *label, int count)
{
    CodeAddrTuple *t = MakeTuple<CodeAddrTuple>();
    t->opcode = 0x506;
    tagSYMBOL **symbol = &label->symbol;
    t->symbol = Read(symbol);
    volatile int &branches = Read(symbol)->branchCount;
    branches += count;
    return t;
}

static __forceinline void MakeCondSetterList(BranchTuple *branch, Tuple *setter)
{
    CondSetterListTuple *node = MakeTuple<CondSetterListTuple>();
    node->setter = setter;
    node->next = branch->setters;
    branch->setters = node;
}

static __forceinline void SetConditionBits(unsigned char &bits, unsigned char condition)
{
    int old = bits;
    __assume(&bits != 0);
    bits ^= (old ^ condition) & 0x1f;
}

static __forceinline int IsMemRef(Tuple *leaf)
{
    int mask = (1 << leaf->kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline void AppendMemRefRegs(Tuple *instr, Tuple *leaf)
{
    for (; leaf; leaf = leaf->next)
        if (IsMemRef(leaf) && !(((TypedTuple *)leaf)->operandFlags & 0x8000))
            Tuple::AppendSrcMemRefRegs(instr, leaf);
}

// @ 0x10111740 forced 0,2,3,6,7,8,10,11,13,14,16,17,18,19,21,22,23,27,28,31,32,37,38,39,15,12,1,9,20,24,26,29,30,25/4,5,33,34,35,36; reg s433 eax; reg s431 eax; reg t956 cl; reg _old$1 eax; reg _target$1 ecx
Tuple *Tuple::MakeBranch(unsigned long opcode, unsigned char condition, Tuple *label, Tuple *src, Tuple *setter,
                         Insert insert, Tuple *where)
{
    BranchTuple *branch = MakeTuple<BranchTuple>();
    branch->flags |= 1;
    branch->opcode = MapOpcode(opcode);
    SetConditionBits(branch->condition, condition);
    if (label->kind == 0x1a) {
        AddToBranchList((LabelTuple *)label, branch);
        label = MakeLabelRef((LabelTuple *)label, 0);
    }
    branch->src = UseLeaf(label);
    if (src) {
        branch->src->next = UseLeaf(src);
        MakeCondSetterList(branch, setter);
    }
    if (opcode >= 0x548 && (opcode <= 0x54f || opcode == 0x6ae))
        branch->flags |= 8;
    AppendMemRefRegs(branch, branch->src);
    AppendMemRefRegs(branch, branch->dst);
    if (insert)
        insert(where, branch);
    branch->line = tls_dcbc;
    return branch;
}
