class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &t) : bits(t.bits) {}
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned long opcode;
    unsigned field_c;
    TupleType type;
    char field_14[0x20];
    Tuple *dst;
    char field_38[0x10];
    unsigned short intrinNum;
    static Tuple *PrependDst(Tuple *, Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
};
struct tagINTRINOPCODEMAP {
    unsigned opcode;
    unsigned flags;                 // 0x400: the operands change places; 0x2c800: info is a type
    unsigned info;                  // a TupleType or, for a comparison, its condition
};
extern tagINTRINOPCODEMAP IntrinOpcodeMap[];
Tuple *CgiGetConstArg(Tuple *, Tuple *);
Tuple *MscMakeRepConstTuple(Tuple *, TupleType, TupleType);
unsigned long LoMoveOpcode(TupleType);
unsigned long MapOpcode(unsigned long);
int CgiHasConstantArgSet(Tuple *, int, Tuple **const);
int CgiRequireScalarStoresForPacking(int);
int CgiInsertInstrAvailableForPacking(int);
void CgiMMCombineConstantArgs(Tuple *, int, Tuple **const, int);
void CgiMMCombineArgsUsingScalarStore(Tuple *, Tuple *, int, Tuple **const);
void CgiMMCombineArgsUsingInsert(Tuple *, Tuple *, int, Tuple **const);
void CgiMMCombineArgsUsingUnpack(Tuple *, Tuple *, int, Tuple **const);

// @ 0x101afac0 forced 0,1,3,2; frame align pad; reg call ebx; reg constant edx; reg t170 eax; reg t172 eax; speed off
int CgiMMReplicateConstantArg(Tuple *instr, Tuple *call, TupleType type, Tuple *arg)
{
    Tuple *constant = CgiGetConstArg(instr, arg);
    if (constant) {
        Tuple *replicated = MscMakeRepConstTuple(constant, type, arg->type);
        instr->opcode = MapOpcode(LoMoveOpcode(type));
        Tuple::PrependDst(instr, call->dst);
        Tuple::AppendSrc(instr, replicated);
        return 1;
    }
    return 0;
}

// @ 0x10150ac0 forced 0,1,7,2,4,6/3,5; conv ?CgiMMCombineArgsUsingUnpack@@YIXPAVTuple@@0HQAPAV1@@Z dead=2; reg call edi; frame align pad
void CgiMMCombineArgs(Tuple *instr, Tuple *call, int count, Tuple **const args)
{
    if (CgiHasConstantArgSet(instr, count, args)) {
        CgiMMCombineConstantArgs(instr, count, args, IntrinOpcodeMap[call->intrinNum].flags & 0x400);
        Tuple::PrependDst(instr, call->dst);
    } else if (CgiRequireScalarStoresForPacking(call->intrinNum)) {
        CgiMMCombineArgsUsingScalarStore(instr, call, count, args);
    } else if (CgiInsertInstrAvailableForPacking(call->intrinNum)) {
        CgiMMCombineArgsUsingInsert(instr, call, count, args);
    } else {
        CgiMMCombineArgsUsingUnpack(instr, call, count, args);
    }
}
