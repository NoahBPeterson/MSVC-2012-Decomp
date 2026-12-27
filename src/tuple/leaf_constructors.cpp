#include "context.h"
struct tagSYMBOL;
struct tagFUNC;
struct s_realt { unsigned words[3]; };
enum tagMEMPOOL { MP_HEAP = 0, MP_OP = 27 };

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
    static void *operator new(unsigned, tagMEMPOOL);
    virtual int virtual_function_to_aid_debuggability();
public:
    Tuple *next;
    unsigned long opcode;
    unsigned char kind, flags, field_e, condition;
    Tuple(unsigned char k) : kind(k) {}

    static Tuple *MakeCodeAddr(unsigned long, tagSYMBOL *);
    static Tuple *MakeLabelRef(Tuple *, int);
    static Tuple *MakeSymSet(unsigned);
    static Tuple *MakeFloatConst(TupleType, s_realt *);
    static Tuple *MakeEntry(tagFUNC *);
    static Tuple *MakeExit(tagFUNC *);
    static Tuple *MakePhi(TupleType);
    static Tuple *MakeRho(TupleType);
    static Tuple *MakeTupList(unsigned long, TupleType);
    static Tuple *MakeCaseListNext(Tuple *, Tuple *, long, long, Tuple *);
    static Tuple *AddToBranchList(Tuple *, Tuple *);
};

class TypedTuple : public Tuple {
public:
    TupleType type;
    unsigned field_14;
    Tuple *prev;
    unsigned field_1c;
    unsigned short line, field_22;
    TypedTuple(unsigned char k) : Tuple(k) {}
};
class CodeAddrTuple : public TypedTuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    tagSYMBOL *symbol;
    unsigned field_28;
    CodeAddrTuple() : TypedTuple(4) {}
};
class LabelTuple : public TypedTuple {
public:
    unsigned field_24, field_28;
    tagSYMBOL *symbol;
};
class SymSetTuple : public TypedTuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    unsigned index;
    SymSetTuple() : TypedTuple(11) {}
};
class FloatConstTuple : public TypedTuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    s_realt value;
    FloatConstTuple() : TypedTuple(8) {}
};
class EntryTuple : public TypedTuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    unsigned field_24;
    tagFUNC *func;
    unsigned field_2c, field_30;
    EntryTuple() : TypedTuple(23) {}
};
class ExitTuple : public TypedTuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    unsigned field_24;
    tagFUNC *func;
    ExitTuple() : TypedTuple(24) {}
};
class OpTuple : public TypedTuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    unsigned field_24, field_28, field_2c;
    Tuple *src, *dst;
    unsigned field_38, field_3c;
    OpTuple() : TypedTuple(12) {}
};
class TupListTuple : public TypedTuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    char field_24[0x20];
    TupListTuple() : TypedTuple(21) {}
};
class CaseListTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    long high, low;
    Tuple *target, *owner, *field_20;
    CaseListTuple() : Tuple(29) {}
};
class SwitchTuple : public OpTuple {
public:
    Tuple *cases;
};

unsigned long MapOpcode(unsigned long);
void ItfMakeSymSet(unsigned);
extern TupleType g_103f3874;

// @ 0x10047ce0 forced 0,1,3/2
Tuple *Tuple::MakeCodeAddr(unsigned long op, tagSYMBOL *symbol)
{
    CodeAddrTuple *t = new(MP_HEAP) CodeAddrTuple;
    t->opcode = MapOpcode(op);
    t->type.bits = tlsContext.pointerType;
    t->symbol = symbol;
    return t;
}

// @ 0x10048be0 forced 0,1,3/2; frame align pad
Tuple *Tuple::MakeLabelRef(Tuple *label, int)
{
    CodeAddrTuple *t = new(MP_HEAP) CodeAddrTuple;
    t->opcode = MapOpcode(0x506);
    t->symbol = static_cast<LabelTuple *>(label)->symbol;
    return t;
}

// @ 0x10047d60 forced 0,1,3/2; frame align pad
Tuple *Tuple::MakeSymSet(unsigned index)
{
    SymSetTuple *t = new(MP_HEAP) SymSetTuple;
    t->opcode = MapOpcode(0x50c);
    t->type = g_103f3874;
    t->index = index;
    ItfMakeSymSet(index);
    return t;
}

// @ 0x1012de70 forced 0,1,3/2
Tuple *Tuple::MakeFloatConst(TupleType type, s_realt *value)
{
    FloatConstTuple *t = new(MP_HEAP) FloatConstTuple;
    t->opcode = MapOpcode(0x4f9);
    t->type = type;
    t->value = *value;
    return t;
}

// @ 0x1014d0a0 forced 0,1,3/2; frame align pad
Tuple *Tuple::MakeEntry(tagFUNC *func)
{
    EntryTuple *t = new(MP_HEAP) EntryTuple;
    t->opcode = MapOpcode(0x592);
    t->func = func;
    t->line = ((unsigned short &)tlsContext.line);
    return t;
}

// @ 0x1014d100 forced 0,1,3/2; frame align pad
Tuple *Tuple::MakeExit(tagFUNC *func)
{
    ExitTuple *t = new(MP_HEAP) ExitTuple;
    t->opcode = MapOpcode(0x593);
    t->func = func;
    t->line = ((unsigned short &)tlsContext.line);
    return t;
}

// @ 0x101126b0 forced 0,1,3/2
Tuple *Tuple::MakePhi(TupleType type)
{
    OpTuple *t = new(MP_OP) OpTuple;
    t->flags |= 1;
    t->opcode = MapOpcode(0x529);
    t->type = type;
    t->src = t->dst = 0;
    return t;
}

// @ 0x1008f630 forced 0,1,3/2
Tuple *Tuple::MakeRho(TupleType type)
{
    OpTuple *t = new(MP_OP) OpTuple;
    t->flags |= 1;
    t->opcode = MapOpcode(0x52a);
    t->type = type;
    t->src = t->dst = 0;
    return t;
}

// @ 0x1019a2c0 forced 0,1,3/2; frame align pad
Tuple *Tuple::MakeTupList(unsigned long op, TupleType type)
{
    TupListTuple *t = new(MP_HEAP) TupListTuple;
    t->flags |= 1;
    t->opcode = MapOpcode(op);
    t->type = type;
    t->line = ((unsigned short &)tlsContext.line);
    return t;
}

// @ 0x10048190 forced 0,1,3/2
Tuple *Tuple::MakeCaseListNext(Tuple *owner, Tuple *target, long low, long high, Tuple *next)
{
    CaseListTuple *t = new(MP_HEAP) CaseListTuple;
    t->target = target;
    t->low = low;
    t->high = high;
    t->next = next;
    t->owner = owner;
    static_cast<SwitchTuple *>(owner)->cases = t;
    AddToBranchList(target, t);
    return t;
}
