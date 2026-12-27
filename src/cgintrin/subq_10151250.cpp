// build: ltcg /Ob1
// Expands one MMX, SSE or AVX intrinsic into its instruction and whatever the instruction needs around it.
#include "expand_b210.h"

static __forceinline unsigned short SizeOf(Tuple *t)
{
    __assume(t != 0);
    return (unsigned short)t->type.bits & 0xfff;
}

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

class rwlock;
extern rwlock *global_symtab_lock;
template <class T, rwlock *&Lock, class Init> class SingletonPtr {
    T value;
public:
    operator T();
};
class InitSSEConstantNegFloatMask;
class InitSSEConstantNegDoubleMask;
class InitSSEConstantNegFloatMask256;
class InitSSEConstantNegDoubleMask256;
class InitSSEConstantAllOnesMask;
class InitSSEConstantAllOnesMask256;
class InitSSEConstantAbsFloatMask;
class InitSSEConstantAbsDoubleMask;
class InitSSEConstantAbsFloatMask256;
class InitSSEConstantAbsDoubleMask256;
#define MASK(prefix, name) extern SingletonPtr<tagSYMBOL *, global_symtab_lock, InitSSEConstant##name> prefix##name;
MASK(MscSSE, NegFloatMask)
MASK(MscSSE, NegDoubleMask)
MASK(MscSSE, NegFloatMask256)
MASK(MscSSE, NegDoubleMask256)
MASK(SSE, AllOnesMask)
MASK(SSE, AllOnesMask256)
MASK(SSE, AbsFloatMask)
MASK(SSE, AbsDoubleMask)
MASK(SSE, AbsFloatMask256)
MASK(SSE, AbsDoubleMask256)

// What an intrinsic becomes, and in flags what else it needs.
struct tagINTRINOPCODEMAP {
    unsigned long opcode;
    unsigned flags;
    union { unsigned long setOpcode; unsigned immediateType; };     // 0x08: flag 8: setcc; flag 0x10: a type
};
extern tagINTRINOPCODEMAP IntrinOpcodeMap[];
extern const unsigned short g_1001b240[];                           // the name of the original's source file

struct RegisterTable {
    char field_0[0x89e4];
    tagSYM flags;
};
struct MmThreadState {
    char field_0[0xdcec];
    int wvm;
    char field_dcf0[0x113ec - 0xdcf0];
    RegisterTable *registers;
};

__declspec(noreturn) void assert(const unsigned short *file, int line);
int iltype(TupleType);
tagSYMBOL *newname_mustalign(unsigned, long size, unsigned short, tagMEMPOOL, int, unsigned long, unsigned char alignment);
tagSYM *SymMakeUserVar(tagSYMBOL *);
void SymSetSyDef(tagSYM *, Tuple *);
Tuple *SzoRetypeLeaf(Tuple *, TupleType, int offset);
Tuple *CgiLoadPrecolored(unsigned long, TupleType, Tuple *, Tuple *where);
void CgiAddMask(Tuple *t, tagSYMBOL *mask, Tuple **args);
void CgiMMCombineArgs(Tuple *t, Tuple *instr, int count, Tuple **const args);
TupleType CgiMMPickBaseType(Tuple *instr, int count, Tuple **const args);
void CgiMMIntrinShuffle(int intrinsic, Tuple *t, int after);
void CgiMMIntrinHandleIndirs(int intrinsic, int flags, Tuple *t, Tuple *instr, int count, Tuple **const args);
void CgiMMIntrinExtraWorkNeeded(int intrinsic, Tuple *t, Tuple *instr, int count, Tuple **const args);
void CgiMMIntrinFMA3Reorder(Tuple *t);
void CgiMMReplicateArg(Tuple *t, Tuple *instr, TupleType, Tuple *arg);
void CgiUpdateScalarTuple(Tuple *t, int);

// This file is linked by itself. Defined here, the state is at the offset 8 that it has in the original.
struct ThreadBlock {
    char field_0[8];
    MmThreadState state;
};
__declspec(thread) ThreadBlock tls_0;
static __forceinline MmThreadState *State()
{
    MmThreadState *state = (MmThreadState *)(&tls_0.state);
    __assume(state != 0);
    return state;
}

// Leaves ecx alone: the link knows it.
__declspec(noinline) Tuple *Tuple::InsertSrc2(Tuple *instr, Tuple *leaf)
{
    leaf->next = instr->src->next;
    instr->src->next = leaf;
    return leaf;
}

static __forceinline TupleType Vector(TupleType type)
{
    return TupleType(type.BaseType(), 0x10);
}

static __forceinline unsigned char Log2(unsigned size)
{
    int log = 0;
    while (size >>= 1)
        ++log;
    return (unsigned char)log;
}

static __forceinline tagSYMBOL *NewAligned(const TupleType &type, unsigned size, unsigned char alignment)
{
    return newname_mustalign(iltype(type), (int)(unsigned short)size, 0, MEMPOOL_0, 1, size, alignment);
}

// @ 0x10151250 forced 0,1,2,3,6,7,112,8,10,18,19,20,21,22,23,24,29,30,31,32,33,48,49,50,53,60,68,74,79,89,94,98,110,4,5,9,75,76,78,61,69,70,71,73,77,11,12,34,35,62,64,65,67,63/13,14,15,16,17,25,26,27,28,36,37,38,39,40,41,42,43,44,45,46,47,51,52,54,55,56,57,58,59,66,72,80,81,83,84,87,82,85,86,88,90,91,92,93,95,96,97,99,100,101,103,104,105,102,106,107,108,109,111; lines docs/forced/10151250.txt
Tuple *CgiExpandMMIntrin(Tuple *instr, int count, Tuple **const args)
{
    int intrinsic = Read_intrinNum(instr);
    Tuple *dst = instr->dst;
    if (dst && dst->kind != 0xb && (dst->kind != 1 || dst->reg) && dst->type.bits != g_103fa608.bits) {
        Tuple *value = LoMakeTmpVarReg(dst->type);
        Tuple::MakeUnary(LoMoveOpcode(dst->type), dst->type, dst, value, Tuple::InsertAfter, instr);
        Tuple::ReplaceDst(instr, dst, value);
    }
    TupleType type;
    type = CgiMMPickBaseType(instr, count, args);
    Tuple *t;
    t = Tuple::MakeInstr(IntrinOpcodeMap[intrinsic].opcode, type, Tuple::InsertBefore, instr);
    unsigned flags = IntrinOpcodeMap[intrinsic].flags;
    if (flags & 0x200) {
        CgiMMCombineArgs(t, instr, count, args);
        return t;
    }
    if (flags & 0x80000) {
        CgiMMReplicateArg(t, instr, type, args[0]);
        return t;
    }
    switch (intrinsic) {
    case 0x799: case 0x79a: case 0x79b: case 0x79c: case 0x79d: case 0x79e: case 0x79f: {
        // Two of the operands go into fixed registers; the others move up.
        Tuple *first = CgiLoadPrecolored(1, g_103fa5e4, args[1], t);
        Tuple *second = CgiLoadPrecolored(3, g_103fa5e4, args[3], t);
        args[1] = args[2];
        Tuple *last = args[4];
        args[3] = first;
        args[2] = last;
        args[4] = second;
        break;
    }
    case 0xad1: {
        // The operand goes through memory.
        tagSYM *var = SymMakeUserVar(NewAligned(args[0]->type, SizeOf(args[0]), Log2(SizeOf(args[0])) + 1));
        Tuple *address = Tuple::MakeDataAddr(0x4fc, var);
        Tuple::MakeUnary(LoMoveOpcode(args[0]->type), args[0]->type, Tuple::MakeSym(0x4fc, args[0]->type, var), args[0],
                         Tuple::InsertBefore, t);
        args[0] = Tuple::MakeTmpUnary(0x13b, g_103fa5bc, address, Tuple::InsertBefore, t)->dst;
        break;
    }
    }
    for (Tuple *leaf = instr->dst; leaf; leaf = leaf->next)
        Tuple::AppendDst(t, leaf);
    if (count > 0) {
        if (flags & 0x2000) {
            for (int i = 0; i < count; ++i)
                Tuple::PrependSrc(t, args[i]);
        } else {
            for (int i = count - 1; i >= 0; --i)
                Tuple::PrependSrc(t, args[i]);
        }
    }
    switch (intrinsic) {
    case 0xbf4: case 0xbf5: case 0xbf6: case 0xbf7: {
        // Puts a zero in front of the operand.
        TupleType whole = t->type;
        Tuple *clear = Tuple::MakeTmpInstrNoSrc(0x112, TupleType((TyBaseType)0xd, whole.bits & 0xfff), Tuple::InsertBefore, t);
        Tuple *zero = Tuple::ChangeLeafType(Tuple::Copy(clear->dst, MEMPOOL_0), whole);
        Tuple::PrependSrc(t, zero);
        args[1] = args[0];
        args[0] = zero;
        break;
    }
    case 0xbf8: CgiAddMask(t, MscSSENegFloatMask, args); break;
    case 0xbf9: CgiAddMask(t, MscSSENegDoubleMask, args); break;
    case 0xbfa: CgiAddMask(t, MscSSENegFloatMask256, args); break;
    case 0xbfb: CgiAddMask(t, MscSSENegDoubleMask256, args); break;
    case 0xbfc: CgiAddMask(t, SSEAllOnesMask, args); break;
    case 0xbfd: CgiAddMask(t, SSEAllOnesMask256, args); break;
    case 0xbff: CgiAddMask(t, SSEAbsFloatMask, args); break;
    case 0xc00: CgiAddMask(t, SSEAbsDoubleMask, args); break;
    case 0xc01: CgiAddMask(t, SSEAbsFloatMask256, args); break;
    case 0xc02: CgiAddMask(t, SSEAbsDoubleMask256, args); break;
    }
    // Compares a register with itself: all zeros or all ones.
    if ((t->opcode == 0x2b7 || t->opcode == 0x2b6) && !Tuple::CmpLeafs(args[0], args[1])) {
        t->opcode = MapOpcode(t->opcode == 0x2b7 ? 0x113 : 0x112);
        t->src = 0;
    }
    CgiMMIntrinShuffle(intrinsic, t, 0);
    CgiMMIntrinHandleIndirs(intrinsic, flags, t, instr, count, args);
    if (flags & 0x4000) {
        // The destination is an operand too.
        Tuple *result = t->dst;
        int isSecond = flags & 0x2000;
        Tuple *merged;
        if (isSecond)
            merged = t->src->next;
        else
            merged = t->src;
        TupleType whole = Vector(type);
        Tuple::MakeUnary(LoMoveOpcode(whole), whole, Tuple::ChangeLeafType(result, whole),
                         Tuple::ChangeLeafType(merged, whole), Tuple::InsertBefore, t);
        Tuple::UnlinkSrc(t, merged);
        if (isSecond) {
            Tuple::InsertSrc2(t, Tuple::UseLeaf(result));
            Tuple *value = LoMakeTmpVarReg(type);
            CgiUpdateScalarTuple(Tuple::MakeUnary(LoMoveOpcode(type), type, result, value, Tuple::InsertAfter, t), 0);
            Tuple::ReplaceDst(t, result, value);
        } else {
            Tuple::PrependSrc(t, result);
        }
        CgiUpdateScalarTuple(t, 1);
    }
    int isScalar = flags & 0x800;
    if (isScalar && !(flags & 0x8000)) {
        TupleType whole = Vector(type);
        Tuple *result = t->dst;
        Tuple *merged = t->src;
        Tuple::MakeUnary(LoMoveOpcode(whole), whole, result, merged, Tuple::InsertBefore, t);
        Tuple::UnlinkSrc(t, merged);
        if (!t->src)
            Tuple::AppendSrc(t, t->dst);
        if (intrinsic == 0x257 || intrinsic == 0x2b0) {
            Tuple *value = LoMakeTmpVarReg(whole);
            Tuple::MakeUnary(LoMoveOpcode(whole), whole, value, t->src, Tuple::InsertBefore, t);
            Tuple::ReplaceSrc(t, t->src, value);
        }
        CgiUpdateScalarTuple(t, 0);
    }
    if ((flags & 0x8000) && isScalar) {
        TupleType whole = Vector(type);
        Tuple *result = t->dst;
        if (flags & 0x80) {
            Tuple::ChangeLeafType(result, whole);
            t->type = whole;
        } else {
            Tuple::MakeBinary(0x2b7, whole, result, result, result, Tuple::InsertBefore, t);
            Tuple::ChangeLeafType(result, type);
        }
    }
    if (flags & 0x20000) {
        TupleType whole = Vector(type);
        Tuple *value = LoMakeTmpVarReg(whole);
        int offset = 0;
        Tuple::MakeUnary(LoMoveOpcode(whole), whole, value, t->src, Tuple::InsertBefore, t);
        Tuple::ReplaceSrc(t, t->src, value);
        if (intrinsic == 0x2b6 || intrinsic == 0x1ee)
            offset = 8;
        SzoRetypeLeaf(t->src, type, offset);
    }
    CgiMMIntrinExtraWorkNeeded(intrinsic, t, instr, count, args);
    if (flags & 8) {
        // The result is a flag: 0 or 1 in a register.
        Tuple *result = t->dst;
        unsigned flagsType = g_103fa608.bits;
        if (result->next) {
            if (result->type.bits == flagsType)
                assert(g_1001b240, 0xb7e);
            _ReadWriteBarrier();                    // the original loads it again
            result = result->next;
        }
        if (result->type.bits == flagsType) {
            if (result->sym->storage == 3)
                SymSetSyDef(result->sym, t);
        } else {
            Tuple *one = LoMakeTmpVarReg(g_103fa5c4);
            Tuple *zero = LoMakeTmpVarReg(g_103fa5c4);
            Tuple *last = Tuple::MakeUnary(0x13b, g_103fa5c4, one, Tuple::MakeIntConst(g_103fa5c4, 1), Tuple::InsertAfter, t);
            last = Tuple::MakeUnary(0x13b, g_103fa5c4, zero, Tuple::MakeIntConst(g_103fa5c4, 0), Tuple::InsertAfter, last);
            Tuple *condition = Tuple::MakeTmpReg(g_103fa608);
            tagSYM *registers = &State()->registers->flags;
            condition->reg = registers;
            condition->sym->def = t;
            Tuple *use = Tuple::UseLeaf(result);
            Tuple::ReplaceDst(t, result, condition);
            last = Tuple::MakeUnary(0x13b, g_103fa5c4, use, zero, Tuple::InsertAfter, last);
            last = Tuple::MakeUnary(IntrinOpcodeMap[intrinsic].setOpcode, g_103fa5c4, use, one, Tuple::InsertAfter, last);
            Tuple::AppendSrc(last, condition);
            Tuple::AppendSrc(last, use);
        }
    }
    if (flags & 0x10) {
        // An immediate that does not fit in a byte goes into a register.
        Tuple *immediate = t->src->next;
        if (immediate->kind != 7 || immediate->value != (signed char)immediate->value) {
            TupleType immediateType;
            immediateType.bits = IntrinOpcodeMap[intrinsic].immediateType;
            Tuple *value = LoMakeTmpVarReg(immediateType);
            Tuple::MakeUnary(0x13e, immediateType, value, immediate, Tuple::InsertBefore, t);
            Tuple::ReplaceSrc(t, immediate, value);
        }
    }
    if ((flags & 0x100000) && State()->wvm && !FWvmSafe.value)
        CgiMMIntrinFMA3Reorder(t);
    if (flags & 0x400000) {
        if (flags & 0x200000) {
            TupleType whole = t->type;
            Tuple *merged = LoMakeTmpVarReg(whole);
            Tuple::MakeInstrNoSrc(0x10f, whole, merged, Tuple::InsertBefore, t);
            Tuple::InsertSrc2(t, Tuple::UseLeaf(merged));
            Tuple::InsertAfterLeaf(t, t->dst, merged);
            Tuple *first = LoMakeTmpVarReg(whole);
            // Not a switch: c2 would test a difference, the original compares with each number.
            if (intrinsic > 0xaa4 && intrinsic == 0xaa5)
                Tuple::MakeInstrNoSrc(0x111, whole, first, Tuple::InsertBefore, t);
            else if (intrinsic > 0xaa4 && intrinsic != 0xaa6 && intrinsic == 0xaa7)
                Tuple::MakeInstrNoSrc(0x113, whole, first, Tuple::InsertBefore, t);
            else {
                Tuple *undefined = Tuple::MakeExcept(0x577, whole);
                Tuple::AppendDst(undefined, first);
                Tuple::InsertBefore(t, undefined);
            }
            Tuple::InsertSrc1(t, Tuple::UseLeaf(first));
        } else {
            Tuple::InsertAfterLeaf(t, t->dst, t->src->next->next);
        }
    }
    CgiMMIntrinShuffle(intrinsic, t, 1);
    if (!t->dst) {
        Tuple *unused = LoMakeTmpVarReg(t->type);
        Tuple::AppendDst(t, unused);
        Tuple *use = Tuple::MakeExcept(0x577, unused->type);
        Tuple::AppendSrc(use, unused);
        Tuple::InsertAfter(t, use);
    }
    return t;
}
