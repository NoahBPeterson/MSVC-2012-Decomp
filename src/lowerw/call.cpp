// Lowering for managed code (lowerw.obj): a call becomes the loads of its arguments and one IL call.
// build: /Zc:wchar_t-
#include "managed.h"

class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
    T value;
public:
    __forceinline operator T() const { return value; }
};
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> WvmIndirCallSymbol;

struct tagCALLSIGNATURE {
    char field_0[0xc];
    TupleType returnType;
};

tagSYM *SymMakeUserVar(tagSYMBOL *);

static __forceinline tagCALLDESCR *NewCallDescr(tagCALLSIGNATURE *signature, tagSYMBOL *callee)
{
    tagCALLDESCR *descr = (tagCALLDESCR *)getmem(FunctionPool, sizeof(tagCALLDESCR));
    descr->field_0 = 0;
    descr->signature = signature;
    descr->callee = callee;
    return descr;
}

static __forceinline bool IsVoid(const TupleType &type)
{
    return (type.bits & 0x1ffff) == g_103f99c4.bits;
}

// @ 0x100eb2a0 forced 0,1,2,3,4,6,9,17,18,19,20,21,22,23,24,25,28,29,30,32,34,36,39,33,37,38,10,11,13,14,15,16,7,5,8,12,31/26,27,35; reg s315 ecx
void WvmLoCall(tagFUNC *func, Tuple *t)
{
    TupleType type = t->type;
    Tuple *address = t->src;
    int isDirect;
    unsigned char isManaged;
    unsigned long opcode;
    if (address->kind == 4) {
        FuncInfo *function = (FuncInfo *)address->symbol->field_54;
        isDirect = 1;
        if (function && function->state >= 0 && function->state <= 5) {
            isManaged = 1;
            if (t->callFlags_u8 &8)
                opcode = 0x68e;
            else
                opcode = t->callFlags_u8 &4 ? 0x61d : 0x61b;
        } else {
            isManaged = 0;
            opcode = 0x61b;
        }
    } else {
        isDirect = 0;
        isManaged = 0;
        opcode = 0x61c;
        address = Tuple::MakeIndir(0x4fe, g_103fa120, SymMakeUserVar(WvmIndirCallSymbol), 0, 0, 0, 6, 0xff);
    }

    tagCALLSIGNATURE *signature = Tuple::GetCallSignature(t);
    tagCALLDESCR *descr;
    if (!isManaged) {
        tagSYMBOL *symbol = (unsigned char)isDirect ? t->src->symbol : 0;
        tagSYMBOL *callee = t->callSite;
        if (symbol && !callee)
            callee = symbol;
        descr = NewCallDescr(signature, callee);
    } else {
        descr = NewCallDescr(signature, t->callSite ? t->callSite : address->symbol);
    }

    Tuple *next;
    for (Tuple *arg = t->src->next; arg; arg = next) {
        next = arg->next;
        // The last argument of a variadic call may be the list of the others.
        if (!next && LeafKindMask(arg) && Read_definition(arg->sym)) {
            Tuple *def = Read_definition(arg->sym);
            if (def->opcode_u32 == 0x553 && Read_intrinNum(def) == 0xbb5)
                opcode = 0x61d;
        }
        WvmLoOperand(func, arg);
    }
    if (!(unsigned char)isDirect)
        WvmLoOperand(func, t->src);

    TupleType returnType = g_103f99c4;
    if (!t->dst) {
        type = g_103f99c4;
        returnType = signature->returnType;
    }
    if (func->endsInTailCall)
        WvmMakeInstr(0x61e, g_103f99c4);
    unsigned char convention = t->convention;
    __assume(t != 0);
    WvmMakeCall(opcode, type, address, convention, descr);
    if (IsVoid(type) && !IsVoid(returnType))
        WvmMakeInstr(0x671, g_103f99c4);
}
