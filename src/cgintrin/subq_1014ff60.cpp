// Expands a comparison of two strings (strcmp, wcscmp).
#include "expand_b210.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
CHECKED_READ(next)

extern TupleType g_103fa5c8, g_103fa5cc;            // the types of a wide and a narrow character
extern __declspec(thread) int tls_dcf4;             // compiling for WVM
struct RegisterTable {
    char field_0[0x89e4];
    tagSYM zeroFlag;
};
extern __declspec(thread) RegisterTable *tls_113f4;

static __forceinline bool IsWide(int wide)
{
    if (wide)
        return true;
    return false;
}
static __forceinline unsigned long ExtendOpcode(int wide)
{
    if (wide)
        return 0x162;
    return 0x160;
}
bool GetStringConst(Tuple *t, bool wide, const unsigned char **bytes, unsigned *length);
int CgiAllUsesCompareWithZero(Tuple *instr, Tuple **user, Tuple **branch);
Tuple *CgiMemcmp(Tuple *instr, Tuple **args, int wide, int isString, int *expanded);

// @ 0x1014ff60 open 86%
Tuple *CgiStringCompare(Tuple *instr, Tuple **const args, int *expanded)
{
    int wide = 0;
    TupleType elementType;
    int size;
    if (Read_intrinNum(instr) == 0xa5) {
        elementType = g_103fa5cc;
        size = 1;
    } else {
        elementType = g_103fa5c8;
        ++wide;
        size = 2;
    }
    // With a constant string the length is known: a memcmp.
    if (tls_dcf4 && !FWvmSafe.value) {
        for (int i = 0; i < 2; ++i) {
            const unsigned char *bytes;
            unsigned length;
            if (GetStringConst(args[i], IsWide(wide), &bytes, &length)) {
                if (wide)
                    args[2] = Tuple::MakeIntConst(g_103fa5e8, length >> 1);
                else
                    args[2] = Tuple::MakeIntConst(g_103fa5e8, length);
                Tuple *t = Tuple::MakeTmpUnary(0x50d, g_103fa5e8, args[2], Tuple::InsertBefore, instr);
                Tuple *lengthLeaf = t->dst;
                instr->intrinNum = 0xaa;
                Tuple::InsertAfterLeaf(instr, instr->src->next, lengthLeaf);
                return CgiMemcmp(instr, args, wide, 1, expanded);
            }
        }
    }
    int needsOrder = 0;
    if (tls_dcf4 && !FWvmSafe.value) {
        Tuple *dst = instr->dst;
        if (HasSymbol(dst) && dst->sym->storage == 3) {
            Tuple *leaf;
            Tuple *user = Tuple::FindUse(instr, &leaf);
            if (user->opcode == 0x32) {
                Tuple *first = user->src;
                unsigned char kind = first->next->kind;
                _ReadWriteBarrier();
                if (kind == 7 && first->next->valueLow == 0 && first->next->valueHigh == 0)
                    needsOrder = CgiAllUsesCompareWithZero(instr, 0, 0);
            }
        }
    }
    Tuple *left = LoMakeTmpVarReg(g_103fa5bc);
    Tuple *distance = LoMakeTmpVarReg(g_103fa5bc);
    Tuple::MakeUnary(0x13b, g_103fa5bc, left, args[0], Tuple::InsertBefore, instr);
    Tuple::MakeBinary(0x29e, g_103fa5bc, distance, args[1], left, Tuple::InsertBefore, instr);
    Tuple *top = Tuple::MakeLabel(newlabel());
    top->label->flags_47 |= 4;
    Tuple::InsertBefore(instr, top);
    Tuple *done = Tuple::MakeLabel(newlabel());
    unsigned leftPas, rightPas;
    if (tls_dcf4 && !FWvmSafe.value) {
        leftPas = MscGetSrcPasIndex(instr);
        rightPas = MscGetSrcNPasIndex(instr, 2);
    } else {
        leftPas = 0;
        rightPas = 0;
    }
    TupleType type = instr->type;
    Tuple *result = LoMakeTmpVarReg(type);
    Tuple *a = Tuple::MakeIndir(0x4fe, elementType, 0, 0, left, 0, leftPas, 0xff);
    Tuple *b = Tuple::MakeIndir(0x4ff, elementType, 0, 0, left, distance, rightPas, 0xff);
    Tuple *flags = Tuple::MakePhysRegTmpReg(0x161, g_103fa608);
    if (needsOrder) {
        Tuple *value = LoMakeTmpVarReg(type);
        unsigned long opcode = ExtendOpcode(wide);
        Tuple::MakeUnary(opcode, type, result, a, Tuple::InsertBefore, instr);
        opcode = ExtendOpcode(wide);
        Tuple::MakeUnary(opcode, type, value, b, Tuple::InsertBefore, instr);
        Tuple *t = Tuple::MakeBinary(0x29e, type, result, result, value, Tuple::InsertBefore, instr);
        Tuple::AppendDst(t, flags);
        flags->sym->def = t;
        Tuple::MakeBranch(0xff, 2, done, flags, t, Tuple::InsertBefore, instr);
        Tuple::MakeBinary(3, g_103fa5bc, left, left, Tuple::MakeIntConst(g_103fa5bc, size), Tuple::InsertBefore, instr);
        Tuple *zero = Tuple::MakeTmpReg(g_103fa608);
        zero->reg = &tls_113f4->zeroFlag;
        t = Tuple::MakeBinary(0x2a4, type, zero, value, value, Tuple::InsertBefore, instr);
        zero->sym->def = t;
        Tuple::MakeBranch(0xff, 2, top, zero, t, Tuple::InsertBefore, instr);
    } else {
        Tuple *differ = Tuple::MakeLabel(newlabel());
        Tuple *value = LoMakeTmpVarReg(elementType);
        Tuple::MakeUnary(0x13b, elementType, value, a, Tuple::InsertBefore, instr);
        Tuple *t = Tuple::MakeBinary(0x32, elementType, flags, value, b, Tuple::InsertBefore, instr);
        flags->sym->def = t;
        Tuple::MakeBranch(0xff, 2, differ, flags, t, Tuple::InsertBefore, instr);
        Tuple::MakeBinary(3, g_103fa5bc, left, left, Tuple::MakeIntConst(g_103fa5bc, size), Tuple::InsertBefore, instr);
        Tuple *zero = Tuple::MakeTmpReg(g_103fa608);
        zero->reg = &tls_113f4->zeroFlag;
        t = Tuple::MakeBinary(0x2a4, elementType, zero, value, value, Tuple::InsertBefore, instr);
        zero->sym->def = t;
        Tuple::MakeBranch(0xff, 2, top, zero, t, Tuple::InsertBefore, instr);
        Tuple::MakeUnary(0x13b, type, result, Tuple::MakeIntConst(type, 0), Tuple::InsertBefore, instr);
        Tuple::MakeBranch(0x103, 0, done, 0, 0, Tuple::InsertBefore, instr);
        Tuple::InsertBefore(instr, differ);
        Tuple::MakeUnary(0x10a, type, result, Tuple::MakePhysReg(0x161, g_103fa608), Tuple::InsertBefore, instr);
        Tuple::MakeBinary(0x16d, type, result, result, Tuple::MakeIntConst(type, 1), Tuple::InsertBefore, instr);
    }
    Tuple::InsertBefore(instr, done);
    return Tuple::MakeUnary(0x13b, type, instr->dst, result, Tuple::InsertBefore, instr);
}
