// Expands a memcmp into a loop over its elements.
// The original's TupleType constructor is out of line, and its Init is noalias.
#define TUPLETYPE_MAKE
#define TUPLETYPE_INIT __declspec(noalias)
#include "expand_b210.h"

extern const unsigned char TupCCUnsigned[];
unsigned char CCPTupCondcode(Tuple *);
void CCPChangeCC(Tuple *, unsigned char);

static __forceinline Tuple *ScaledElement(TupleType type, long offset, Tuple *base, Tuple *index, unsigned pas, int scale)
{
    Tuple *element = Tuple::MakeIndir(0x4ff, type, 0, offset, base, index, pas, 0xff);
    element->scale = scale;
    return element;
}

// @ 0x1014f900 forced 0,3,4,5,6,7,8,9,10,12,16,17,18,19,20,25,26,28,30,31,32,35,37,38,11,27,34,33,24,36/1,2,13,14,15,21,22,23,29; conv ?MakePhysRegTmpReg@Tuple@@SIPAV1@KVTupleType@@@Z dead=0; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; frame align on
// The mode says who wants the result: 1 the difference, 2 a comparison with 0, 3 and 4 a branch, any other an int.
Tuple *CgiMemcmpLoop(Tuple *instr, Tuple **args, int size, int count, int mode, Tuple *user, Tuple *branch)
{
    int scale = 0;
    for (unsigned bits = (unsigned)size >> 1; bits; bits >>= 1)
        ++scale;
    TupleType type = instr->type;
    int i = 0;
    for (Tuple *leaf = instr->src; leaf; leaf = leaf->next) {
        if (HasSymbol(leaf) && Read_def(leaf->sym)) {
            args[i] = CgiEnsureAlignedArg(Read_def(leaf->sym), args[i]);
            ++i;
        }
    }
    if (mode != 4)
        Tuple::MakeLabel(newlabel());
    TupleType elementType(TyInteger, (unsigned short)size);
    Tuple *result = LoMakeTmpVarReg(type);
    Tuple *index = LoMakeTmpVarReg(g_103fa5bc);
    Tuple::MakeUnary(0x13b, g_103fa5bc, index, Tuple::MakeIntConst(g_103fa5bc, 0), Tuple::InsertBefore, instr);
    Tuple *left = LoMakeTmpVarReg(g_103fa5bc);
    Tuple::MakeUnary(0x13b, g_103fa5bc, left, args[0], Tuple::InsertBefore, instr);
    Tuple *right = LoMakeTmpVarReg(g_103fa5bc);
    Tuple::MakeUnary(0x13b, g_103fa5bc, right, args[1], Tuple::InsertBefore, instr);
    Tuple *length = LoMakeTmpVarReg(g_103fa5bc);
    Tuple::MakeUnary(0x13b, g_103fa5bc, length, args[2], Tuple::InsertBefore, instr);
    // A length that is not a constant can be 0.
    Tuple *empty;
    if (!IsKind(args[2], 7)) {
        if (mode == 1)
            Tuple::MakeUnary(0x13b, type, result, Tuple::MakeIntConst(type, 0), Tuple::InsertBefore, instr);
        Tuple *flags = Tuple::MakePhysRegTmpReg(0x161, g_103fa608);
        Tuple *t = Tuple::MakeBinary(0x32, g_103fa5bc, flags, length, Tuple::MakeIntConst(g_103fa5bc, 0),
                                     Tuple::InsertBefore, instr);
        flags->sym->def = t;
        empty = Tuple::MakeLabel(newlabel());
        Tuple::MakeBranch(0xff, 1, empty, flags, t, Tuple::InsertBefore, instr);
    }
    Tuple *top = Tuple::MakeLabel(newlabel());
    top->label->flags_47 |= 4;
    Tuple::InsertBefore(instr, top);
    unsigned leftPas = 0, rightPas = 0;
    if (IsWvm() && !FWvmSafe.value) {
        leftPas = MscGetSrcPasIndex(instr);
        rightPas = MscGetSrcNPasIndex(instr, 2);
    }
    Tuple *step = Tuple::MakeBinary(3, g_103fa5bc, index, index, Tuple::MakeIntConst(g_103fa5bc, 1), Tuple::InsertBefore,
                                    instr);
    Tuple *a = ScaledElement(elementType, 0, left, index, leftPas, scale);
    Tuple *b = ScaledElement(elementType, -size, right, index, rightPas, scale);
    Tuple *flags = Tuple::MakePhysRegTmpReg(0x161, g_103fa608);
    Tuple *t;
    if (mode == 1) {
        Tuple *value = LoMakeTmpVarReg(type);
        unsigned long opcode = size == 1 ? 0x160 : 0x162;
        Tuple::MakeUnary(opcode, type, result, a, Tuple::InsertBefore, step);
        Tuple::MakeUnary(opcode, type, value, b, Tuple::InsertBefore, instr);
        t = Tuple::MakeBinary(0x29e, type, result, result, value, Tuple::InsertBefore, instr);
        Tuple::AppendDst(t, flags);
        flags->sym->def = t;
        Tuple *differ = Tuple::MakeLabel(newlabel());
        Tuple::MakeBranch(0xff, 2, differ, flags, t, Tuple::InsertBefore, instr);
        flags = Tuple::MakePhysRegTmpReg(0x161, g_103fa608);
        t = Tuple::MakeBinary(0x32, g_103fa5bc, flags, index, length, Tuple::InsertBefore, instr);
        flags->sym->def = t;
        Tuple::MakeBranch(0xff, 2, top, flags, t, Tuple::InsertBefore, instr);
        if (!IsKind(args[2], 7))
            Tuple::InsertBefore(instr, empty);
        Tuple::InsertBefore(instr, differ);
        return Tuple::MakeUnary(0x13b, type, instr->dst, result, Tuple::InsertBefore, instr);
    }
    Tuple *value = LoMakeTmpVarReg(elementType);
    Tuple::MakeUnary(0x13b, elementType, value, a, Tuple::InsertBefore, step);
    t = Tuple::MakeBinary(0x32, elementType, flags, value, b, Tuple::InsertBefore, instr);
    flags->sym->def = t;
    Tuple *differ = mode == 4 ? branch->src->symbol_24->label : Tuple::MakeLabel(newlabel());
    Tuple::MakeBranch(0xff, 2, differ, flags, t, Tuple::InsertBefore, instr);
    flags = Tuple::MakePhysRegTmpReg(0x161, g_103fa608);
    Tuple *last = Tuple::MakeBinary(0x32, g_103fa5bc, flags, index, length, Tuple::InsertBefore, instr);
    flags->sym->def = last;
    Tuple::MakeBranch(0xff, 2, top, flags, last, Tuple::InsertBefore, instr);
    if (!IsKind(args[2], 7))
        Tuple::InsertBefore(instr, empty);
    switch (mode) {
    default: {
        Tuple::MakeUnary(0x13b, type, result, Tuple::MakeIntConst(type, 0), Tuple::InsertBefore, instr);
        Tuple *done = Tuple::MakeLabel(newlabel());
        Tuple::MakeBranch(0x103, 0, done, 0, 0, Tuple::InsertBefore, instr);
        Tuple::InsertBefore(instr, differ);
        Tuple::MakeUnary(0x10a, type, result, Tuple::MakePhysReg(0x161, g_103fa608), Tuple::InsertBefore, instr);
        Tuple::MakeBinary(0x16d, type, result, result, Tuple::MakeIntConst(type, 1), Tuple::InsertBefore, instr);
        Tuple::InsertBefore(instr, done);
        last = Tuple::MakeUnary(0x13b, type, instr->dst, result, Tuple::InsertBefore, instr);
        break;
    }
    case 2: {
        // Compares the elements where the loop stopped once more, for the order.
        Tuple::MakeBinary(0x29e, g_103fa5bc, left, left, Tuple::MakeIntConst(g_103fa5bc, size), Tuple::InsertBefore,
                          instr);
        Tuple::InsertBefore(instr, differ);
        flags = Tuple::MakePhysRegTmpReg(0x161, g_103fa608);
        last = Tuple::MakeBinary(0x32, elementType, flags, value, b, Tuple::InsertBefore, instr);
        flags->sym->def = last;
        Tuple *old = Tuple::FindSrcSym(branch, Read_sym(Read_dst(user)));
        Tuple::ReplaceSrc(branch, old, flags);
        user->opcode = MapOpcode(0x4f6);
        CCPChangeCC(branch, TupCCUnsigned[CCPTupCondcode(branch)]);
        break;
    }
    case 3:
        Tuple::MakeBranch(0x103, 0, branch->src->symbol_24->label, 0, 0, Tuple::InsertBefore, instr);
        Tuple::InsertBefore(instr, differ);
        // fall through
    case 4:
        user->opcode = MapOpcode(0x4f6);
        Tuple::RemoveBranch(branch);
        break;
    }
    return last;
}
