// cgintrin.obj intrinsics: each is lowered to a short sequence of tuples. The ones that only return dst are stubs.
// The original's TupleType has Init as noalias and its constructors as plain functions.
#define TUPLETYPE_INIT __declspec(noalias)
#define TUPLETYPE_MAKE
#include "expand_other.h"
#include "context.h"

// The alias set of a set tuple, or 1. Same as the header's PasOfSymSet, which reads the pas member at 0x24 under the name
// the shared Tuple gives that place.
static __forceinline unsigned PasOfSymSetHere(Tuple *set)
{
    return set ? set->pas_u32 : 1;
}

static __forceinline unsigned DestinationPasHere(Tuple *instr)
{
    return PasOfSymSetHere(FindSymSet(instr->dst));
}

// @ 0x1024dad0 forced conv ?MakeMultiSrc@Tuple@@SIPAV1@KVTupleType@@PAV1@1111P6IX11@Z1@Z dead=5,6,7
Tuple *CgiOutP(Tuple *instr, Tuple **args)
{
    Tuple *t;
    Tuple *dst = instr->dst;
    if (dst && dst->kind != 0xb) {
        TupleType type = instr->type;
        if (TupleType::EquivType(TupleType(type), g_103fa5ec))
            type = g_103fa5e0;
        Tuple *result = LoMakeTmpVarReg(type);
        CContext *state = &tlsContext;
        result->reg = RegGetSubReg(state->registers + 1, type.Bytes() * 8, 0);
        t = Tuple::MakeBinary(0x170, type, result, LoForceOprToType(args[0], g_103fa5e0, instr), args[1],
                              Tuple::InsertBefore, instr);
        if (!HasSymbol(dst))
            dst = LoMakeTmpVarReg(type);
        Tuple::MakeUnary(0x13b, type, dst, result, Tuple::InsertBefore, instr);
    } else {
        t = Tuple::MakeMultiSrc(0x170, args[1]->type, LoForceOprToType(args[0], g_103fa5e0, instr), args[1], 0, 0, 0,
                                Tuple::InsertBefore, instr);
    }
    if (tlsContext.optimizing && !FWvmSafe.value) {
        Tuple::AppendSrc(t, Tuple::MakeSymSet(MscGetSrcPasIndex(instr)));
        Tuple::AppendDst(t, Tuple::MakeSymSet(MscGetDstPasIndex(instr)));
    }
    return t;
}

// The machine registers. The reference and the __assume are invented: they leave empty places in the instruction list,
// and the value read before them is then far enough from the next constant argument to get ecx.
static __forceinline tagSYM *RegistersOf(CContext *state)
{
    tagSYM *&registers = state->registers;
    __assume(&registers != 0);
    return registers;
}

// @ 0x10249cc0 exact
Tuple *CgiExpandLWPINS(Tuple *instr, Tuple **args)
{
    Tuple *dst = instr->dst;
    Tuple *first = Tuple::MakeTmpUnary(0x13b, args[0]->type, args[0], Tuple::InsertBefore, instr);
    Tuple *second = Tuple::MakeTmpUnary(0x13b, g_103fa5e4, args[1], Tuple::InsertBefore, instr);
    Tuple *t = Tuple::MakeUnaryNoDst(0x46e, g_103fa5ec, Read_dst(first), Tuple::InsertBefore, instr);
    Tuple::AppendSrc(t, Read_dst(second));
    Tuple::AppendSrc(t, args[2]);
    Tuple::AppendSrc(t, Tuple::MakeSymSet(1));
    Tuple *flags = Tuple::MakeTmpReg(g_103fa608);
    Read_sym(flags)->def = t;
    CContext *state = &tlsContext;
    __assume(state != 0);
    flags->reg = RegistersOf(state) + 0x161;
    Tuple::AppendDst(t, flags);
    Tuple::AppendDst(t, Tuple::MakeSymSet(1));
    Tuple *result;
    if (dst && !IsKind(dst, 0xb)) {
        Tuple *low = Tuple::MakeReg(0x4fb, g_103fa5dc, SymMakeEquiv(Read_sym(Read_dst(instr)), g_103fa5dc, 4, 0), 0);
        result = Tuple::MakeUnary(0x278, g_103fa5dc, low, flags, Tuple::InsertBefore, instr);
    } else {
        result = Tuple::MakeExcept(0x577, instr->type);
        Tuple::AppendSrc(result, flags);
        Tuple::InsertAfter(t, result);
    }
    return result;
}

// @ 0x1024e660 forced frame align on
Tuple *CgiReadTSC(Tuple *instr)
{
    if (!Read_dst(instr))
        return instr->next;
    Tuple *low = LoMakeTmpVarReg(g_103fa5e8);
    Tuple *eax = Tuple::MakeReg(0x4fb, g_103fa5e4, SymMakeEquiv(low->sym, g_103fa5e4, 4, 0), 0);
    Tuple *high = LoMakeTmpVarReg(g_103fa5e8);
    Tuple *edx = Tuple::MakeReg(0x4fb, g_103fa5e4, SymMakeEquiv(high->sym, g_103fa5e4, 4, 0), 0);
    low->reg = tlsContext.registers + 1;
    eax->reg = tlsContext.registers + 17;
    high->reg = tlsContext.registers + 3;
    edx->reg = tlsContext.registers + 19;
    Tuple *t = Tuple::MakeInstrNoSrc(0x207, g_103fa5e4, eax, Tuple::InsertBefore, instr);
    Tuple::AppendDst(t, edx);
    Tuple::MakeBinary(0x288, g_103fa5e8, high, high, Tuple::MakeIntConst(g_103fa5dc, 0x20), Tuple::InsertBefore, instr);
    Tuple::MakeBinary(0x16d, g_103fa5e8, low, low, high, Tuple::InsertBefore, instr);
    Tuple::MakeUnary(0x13b, g_103fa5e8, instr->dst, low, Tuple::InsertBefore, instr);
    return t;
}

// @ 0x1024f950 forced conv ?MakePhysRegTmpReg@Tuple@@SIPAV1@KVTupleType@@@Z dead=0; reg t376 eax; reg t380 eax
Tuple *CgiVmInstrGenerateDst(Tuple *instr, Tuple *vm)
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    if (state->optimizing && !FWvmSafe.value) {
        Tuple::AppendSrc(vm, Tuple::MakeSymSet(1));
        Tuple::AppendDst(vm, Tuple::MakeSymSet(1));
    }
    if (instr->dst && HasSymbol(instr->dst)) {
        Tuple *flags = Tuple::MakePhysRegTmpReg(0x161, g_103fa608);
        Tuple::AppendDst(vm, flags);
        flags->sym->def = vm;
        Tuple *carry = LoMakeTmpVarReg(g_103fa5dc);
        Tuple *setCarry = Tuple::MakeUnary(0x27a, g_103fa5dc, carry, flags, Tuple::InsertAfter, vm);
        flags = Tuple::MakePhysRegTmpReg(0x161, g_103fa608);
        Tuple::AppendDst(setCarry, flags);
        flags->sym->def = setCarry;
        Tuple *zero = LoMakeTmpVarReg(g_103fa5dc);
        Tuple *setZero = Tuple::MakeUnary(0x278, g_103fa5dc, zero, flags, Tuple::InsertAfter, setCarry);
        flags = Tuple::MakePhysRegTmpReg(0x161, g_103fa608);
        Tuple::AppendDst(setZero, flags);
        flags->sym->def = setZero;
        Tuple *sum = Tuple::MakeBinary(2, g_103fa5dc, carry, carry, zero, Tuple::InsertAfter, setZero);
        Tuple::AppendSrc(sum, flags);
        Tuple::MakeUnary(0x13b, g_103fa5dc, Read_dst(instr), carry, Tuple::InsertAfter, sum);
        return vm;
    }
    Tuple::AppendDst(vm, Tuple::MakePhysReg(0x161, g_103fa608));
    return vm;
}

// @ 0x1024a6f0 forced frame align on
Tuple *CgiFixVPROTI(Tuple *instr, Tuple **args)
{
    if (IsKind(args[1], 7))
        return CgiExpandMMIntrin(instr, 2, args);
    Tuple *value = Tuple::MakeTmpUnary(0x142, g_103fa5d4, args[0], Tuple::InsertBefore, instr);
    Tuple *count = LoMakeTmpVarReg(g_103fa5e4);
    Tuple::MakeUnary(0x160, g_103fa5c4, count, LoForceOprToType(args[1], g_103fa5cc, instr), Tuple::InsertBefore, instr);
    unsigned long opcode;
    int repeat;   // spreads the count over all elements
    int shuffle;
    switch (instr->intrinNum) {
    case 0x8f5:
        opcode = 0x44c;
        repeat = 0x1010101;
        shuffle = 0;
        break;
    case 0x8f6:
        opcode = 0x44d;
        repeat = 0x10001;
        shuffle = 0;
        break;
    case 0x8f7:
        opcode = 0x44e;
        repeat = 0;
        shuffle = 0;
        break;
    default:
        opcode = 0x44f;
        repeat = 0;
        shuffle = 0x44;
        break;
    }
    Tuple *spread = LoMakeTmpVarReg(g_103fa5e4);
    if (repeat)
        Tuple::MakeBinary(0xf5, g_103fa5c4, spread, count, Tuple::MakeIntConst(g_103fa5e4, repeat), Tuple::InsertBefore,
                          instr);
    else
        spread = count;
    Tuple *vector = Tuple::MakeTmpUnary(0x13e, g_103fa5d4, spread, Tuple::InsertBefore, instr);
    Tuple *counts = Tuple::MakeTmpBinary(0x1de, g_103fa5d4, vector->dst, Tuple::MakeIntConst(g_103fa5dc, shuffle),
                                         Tuple::InsertBefore, instr);
    return Tuple::MakeBinary(opcode, g_103fa5d4, instr->dst, value->dst, counts->dst, Tuple::InsertBefore, instr);
}

// @ 0x1024f5e0 forced frame align on
Tuple *CgiVaArg(Tuple *instr, Tuple **args)
{
    Tuple *list;    // the va_list, or its address
    Tuple *current;
    TupleType type = g_103fa5bc;
    if (args[0]->kind == 3) {
        tagSYM *sym = SymMakeEquiv(Read_sym(args[0]), type, 8, 0);
        list = Tuple::MakeSym(SymExtractOpcode[sym->storage], g_103fa5bc, sym);
        current = list;
    } else {
        list = Read_dst(Tuple::MakeUnary(LoMOVorLEA(args[0]), g_103fa5bc, Tuple::MakeTmpVar(type), args[0],
                                         Tuple::InsertBefore, instr));
        Tuple *memory = Tuple::MakeIndir(0x4fe, g_103fa5bc, 0, 0, list, 0, 1, 0xff);
        current = Read_dst(Tuple::MakeUnary(0x13b, g_103fa5bc, Tuple::MakeTmpVar(g_103fa5bc), memory,
                                            Tuple::InsertBefore, instr));
    }
    int size = (int)args[1]->value;
    if (size > 8 || (size & (size - 1)))    // passed by address
        current = Read_dst(Tuple::MakeUnary(0x13b, g_103fa5bc, Tuple::MakeTmpVar(g_103fa5bc),
                                            Tuple::MakeIndir(0x4fe, g_103fa5bc, 0, 0, current, 0, 1, 0xff),
                                            Tuple::InsertBefore, instr));
    Tuple *dst = instr->dst;
    if (dst && dst->kind != 0xb)
        Tuple::MakeUnary(0x13b, g_103fa5bc, dst, current, Tuple::InsertBefore, instr);
    if (IsKind(args[0], 3))
        return Tuple::MakeBinary(3, g_103fa5bc, list, list, Tuple::MakeIntConst(g_103fa5bc, 8), Tuple::InsertBefore,
                                 instr);
    list = Tuple::MakeIndir(0x4fe, g_103fa5bc, 0, 0, list, 0, 1, 0xff);
    return Tuple::MakeBinary(3, g_103fa5bc, list, list, Tuple::MakeIntConst(g_103fa5bc, 8), Tuple::InsertBefore, instr);
}

// @ 0x1024c400 forced frame align pad; reg _low$1 ecx; reg _leaf$1 ecx
Tuple *CgiMULX(Tuple *instr, Tuple **args)
{
    TupleType type = instr->type;
    Tuple *low = instr->dst;
    Tuple *first = args[0];
    Tuple *second = args[1];
    Tuple *highResult = args[2];
    Tuple *t = Tuple::MakeUnaryNoDst(0x4e1, type, first, Tuple::InsertBefore, instr);
    if (low && low->kind == 0xb)
        low = 0;
    if (highResult->kind == 7 && !highResult->valueLow && !highResult->valueHigh && !low) {
        t->opcode = MapOpcode(0x4f6);
        return t;
    }
    unsigned long reg = type.bits == g_103fa5e4.bits ? 0x13 : 3;    // EDX or RDX
    Tuple *implicit = Tuple::MakePhysRegTmpVar(reg, type);
    Tuple::MakeUnary(0x13b, type, implicit, second, Tuple::InsertBefore, t);
    Tuple::AppendSrc(t, implicit);
    Tuple *high = Tuple::MakeReg(0x4fb, type, SymMakeTmpVar(type), 0);
    if (IsZero(highResult)) {
        Tuple *use = Tuple::MakeExcept(0x577, type);
        Tuple::AppendSrc(use, high);
        Tuple::InsertBefore(instr, use);
    } else {
        if (highResult->kind != 5 && highResult->kind != 3) {
            highResult = Tuple::MakeIndir(0x4fe, type, 0, 0, highResult, 0, DestinationPasHere(instr), 0xff);
        } else {
            Tuple::ChangeToExtract(highResult);
            highResult->type = type;
            if (highResult->kind == 2 && !((TupleType *)highResult->sym)->IsCompatibleWith(type))
                highResult->sym = SymMakeEquiv(highResult->sym, type, type.Bytes(), 0);
        }
        Tuple::MakeUnary(0x13b, type, highResult, high, Tuple::InsertBefore, instr);
    }
    Tuple::AppendDst(t, high);
    if (!low) {
        low = Tuple::MakeReg(0x4fb, type, SymMakeTmpVar(type), 0);
        Tuple *use = Tuple::MakeExcept(0x577, type);
        Tuple::AppendSrc(use, low);
        Tuple::InsertBefore(instr, use);
    }
    Tuple::AppendDst(t, low);
    return t;
}

// The next power of two of a size, plus one: how symbols store their alignment.
static __forceinline unsigned char AlignmentOf(const TupleType &type)
{
    int log = 0;
    for (unsigned size = type.ShortSize() >> 1; size; size >>= 1)
        ++log;
    return (unsigned char)(log + 1);
}

// @ 0x1024c160 forced reg _t$1#1 ecx
// Builds a vector from its elements in a stack slot: the constant ones at once, the others by a store each.
void CgiMMCombineArgsUsingScalarStore(Tuple *t, Tuple *instr, int count, Tuple **const args)
{
    TupleType type = t->type;
    int intrinsic = instr->intrinNum;
    int reversed = IntrinOpcodeMap[intrinsic].flags & 0x400;
    Tuple *slot = Tuple::MakeTmpVar(type);
    int elementSize = ((const TupleType &)IntrinOpcodeMap[intrinsic].info).Bytes();
    slot->sym->field_b |= 0x10;
    CContext *state = &tlsContext;
    state->func->flags_e8 |= 8;
    slot->sym->alignment = AlignmentOf(slot->type);

    int constantsStored = 0;
    int stores = 0;
    for (int i = 0; i < count; ++i) {
        if (CgiGetConstArg(t, args[i])) {
            int run = elementSize;
            while (run < 4) {
                ++i;
                if (i == count || !CgiGetConstArg(t, args[i]))
                    break;
                run += elementSize;
            }
            ++stores;
            switch (run - 3) {
            case 0:
                ++stores;
                break;
            }
            if (stores > 2) {
                constantsStored = 1;
                Tuple *constant = Tuple::MakeTmpInstrNoSrc(0x13b, type, Tuple::InsertBefore, t);
                CgiMMCombineConstantArgs(constant, count, args, reversed);
                Tuple::MakeUnary(LoMoveOpcode(type), type, slot, constant->dst, Tuple::InsertBefore, t);
                break;
            }
        }
    }
    for (int element = 0; element < count; ++element) {
        if (constantsStored && CgiGetConstArg(t, args[element]))
            continue;
        int offset = element * elementSize;
        if (!reversed)
            offset = type.Bytes() - offset - elementSize;
        Tuple *arg = args[element];
        TupleType argType = arg->type;
        __assume(TupleType::EquivType(argType, arg->type));     // its address is taken, so it stays in the frame
        Tuple::MakeUnary(LoMoveOpcode(argType), argType,
                         Tuple::MakeSym(0x4fc, argType, SymMakeEquiv(slot->sym, argType, elementSize, offset)), arg,
                         Tuple::InsertBefore, t);
    }
    t->opcode = MapOpcode(LoMoveOpcode(type));
    Tuple::PrependDst(t, instr->dst);
    Tuple::AppendSrc(t, slot);
}

// @ 0x1024a3c0 forced frame align on
Tuple *CgiExtractQuadImmediate(Tuple *instr, Tuple **args)
{
    if (IsKind(args[1], 7) && IsKind(args[2], 7))
        return CgiExpandMMIntrin(instr, 3, args);
    Tuple *dst = instr->dst;
    TupleType type = dst->type;
    Tuple *value = LoMakeTmpVarReg(g_103fa5d4);
    Tuple::MakeUnary(0x142, g_103fa5d4, value, args[0], Tuple::InsertBefore, instr);
    Tuple *field = LoMakeTmpVarReg(g_103fa5d4);
    Tuple *length = LoMakeTmpVarReg(g_103fa5e4);
    Tuple *index = LoMakeTmpVarReg(g_103fa5e4);
    Tuple *control = LoMakeTmpVarReg(g_103fa5e4);
    Tuple::MakeUnary(0x160, g_103fa5e4, length, LoForceOprToType(args[2], g_103fa5dc, instr), Tuple::InsertBefore, instr);
    Tuple::MakeBinary(0xa, g_103fa5e4, length, length, Tuple::MakeIntConst(g_103fa5e4, 0x3f), Tuple::InsertBefore, instr);
    Tuple::MakeBinary(0x288, g_103fa5e4, control, length, Tuple::MakeIntConst(g_103fa5dc, 8), Tuple::InsertBefore, instr);
    Tuple::MakeUnary(0x160, g_103fa5e4, index, LoForceOprToType(args[1], g_103fa5dc, instr), Tuple::InsertBefore, instr);
    Tuple::MakeBinary(0xa, g_103fa5e4, index, index, Tuple::MakeIntConst(g_103fa5e4, 0x3f), Tuple::InsertBefore, instr);
    Tuple::MakeBinary(0x16d, g_103fa5e4, control, control, index, Tuple::InsertBefore, instr);
    Tuple::MakeUnary(0x13e, g_103fa5d4, field, control, Tuple::InsertBefore, instr);
    Tuple::MakeBinary(0x2bd, g_103fa5d4, value, value, field, Tuple::InsertBefore, instr);
    return Tuple::MakeUnary(0x142, type, dst, value, Tuple::InsertBefore, instr);
}

// The size through a 16-bit local. With it each of CgiUMul128's three uses has a register of its own, as in the original;
// with `return type.Size();` they share one.
static __forceinline unsigned short ShortSizeOf(const TupleType &type)
{
    unsigned short size = type.Bytes();
    return size;
}

// @ 0x1024f2a0 forced frame align pad
Tuple *CgiUMul128(Tuple *instr, Tuple **const args)
{
    unsigned long opcode;
    switch (instr->intrinNum) {             // CgiLowerIntrin sends only these two here
    case 0x5f4:
        opcode = 0x163;
        break;
    case 0x612:
        opcode = 0xf4;
        break;
    default:
        __assume(0);
    }
    Tuple *dst;
    if (tlsContext.optimizing && !FWvmSafe.value) {
        dst = instr->dst;
        if (IsKind(dst, 0xb))
            dst = 0;
    } else {
        dst = instr->dst;
    }
    TupleType type = instr->type;
    Tuple *first = Tuple::MakeTmpUnary(0x13b, type, args[0], Tuple::InsertBefore, instr)->dst;
    Tuple *second = Tuple::MakeTmpUnary(0x13b, type, args[1], Tuple::InsertBefore, instr)->dst;
    Tuple *highResult = args[2];
    Tuple *low = LoMakeTmpVarReg(type);
    Tuple *high = LoMakeTmpVarReg(type);
    low->reg = tlsContext.registers + 1;
    high->reg = tlsContext.registers + 3;
    Tuple *t = Tuple::MakeInstr(opcode, type, Tuple::InsertBefore, instr);
    Tuple::AppendDst(t, low);
    Tuple::AppendDst(t, high);
    Tuple::AppendSrc(t, first);
    Tuple::AppendSrc(t, second);
    if (IsKind(highResult, 3)) {
        tagSYM *sym = highResult->sym;
        Tuple::MakeUnary(0x13b, type,
                         Tuple::MakeSym(SymExtractOpcode[sym->storage], type,
                                        SymMakeEquiv(sym->root, type, ShortSizeOf(type), sym->offset)),
                         Tuple::MakeReg(0x4fb, type, SymMakeEquiv(Read_sym(high), type, ShortSizeOf(type), 0),
                                        RegGetSubReg(high->reg, ShortSizeOf(type) * 8, 0)),
                         Tuple::InsertBefore, instr);
    } else {
        unsigned pas = tlsContext.optimizing && !FWvmSafe.value ? MscGetDstPasIndex(instr) : 1;
        Tuple *address = LoMakeTmpVarReg(type);
        Tuple::MakeUnary(0x13b, type, address, highResult, Tuple::InsertBefore, instr);
        Tuple::MakeUnary(0x13b, type, Tuple::MakeIndir(0x4fe, g_103fa5e8, 0, 0, address, 0, pas, 0xff), high,
                         Tuple::InsertBefore, instr);
    }
    if (dst)
        return LoAssignResult(instr->dst, low, instr);
    return instr->next;
}

union IntValue {
    __int64 value;
    struct { unsigned low, high; };
};
// The constant is copied to the stack, and the byte is read from the copy: volatile keeps the copy.
static __forceinline __int64 LowByte(Tuple *constant)
{
    volatile IntValue value;
    value.value = constant->value;
    return ((IntValue *)&value)->low & 0xff;
}

// HasSymbol with the kind read before the 1 is loaded.
static __forceinline int NamesSymbol(Tuple *t)
{
    unsigned char kind = t->kind;
    int mask = 1 << kind;
    mask &= 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x10248fb0 forced frame align on; reg _bits$1 edi; reg _bits$2 ecx; reg t638 edx
Tuple *CgiBEXTR(Tuple *instr, Tuple **args)
{
    Tuple *dst = instr->dst;
    Tuple *source = args[0];
    Tuple *start = args[1];
    Tuple *length = args[2];
    Tuple *control = Tuple::MakeReg(0x4fb, g_103fa5e4, SymMakeTmpVar(g_103fa5e4), 0);
    TupleType type = instr->type;
    if (!NamesSymbol(dst))
        assert((const wchar16 *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\cgintrin.c", 0x2f65);
    if (start->kind == 7) {
        if (length->kind == 7) {
            // Not LowByte: the low byte is read after the length's value.
            volatile IntValue low;
            low.value = start->value;
            __int64 bits = length->value << 8;
            Tuple *constant = Tuple::MakeIntConst(g_103fa5e4, (__int64)(((IntValue *)&low)->low & 0xff) | bits);
            Tuple::MakeUnary(0x13b, g_103fa5e4, control, constant, Tuple::InsertBefore, instr);
        } else {
            Tuple::MakeUnary(0x13b, g_103fa5e4, control, length, Tuple::InsertBefore, instr);
            Tuple::MakeBinary(0x288, g_103fa5e4, control, control, Tuple::MakeIntConst(g_103fa5e4, 8), Tuple::InsertBefore, instr);
            Tuple *startByte = Tuple::MakeIntConst(g_103fa5e4, LowByte(start));
            Tuple::MakeBinary(0x16d, g_103fa5e4, control, control,
                              startByte, Tuple::InsertBefore, instr);
        }
    } else {
        Tuple::MakeUnary(0x13b, g_103fa5e4, control, start, Tuple::InsertBefore, instr);
        Tuple *high = Tuple::MakeReg(0x4fb, g_103fa5e4, SymMakeTmpVar(g_103fa5e4), 0);
        Tuple::MakeUnary(0x13b, g_103fa5e4, high, length, Tuple::InsertBefore, instr);
        Tuple::MakeBinary(0x288, g_103fa5e4, control, control, Tuple::MakeIntConst(g_103fa5e4, 0x18), Tuple::InsertBefore, instr);
        Tuple *shift = Tuple::MakeBinary(0x28b, g_103fa5e4, control, control, high, Tuple::InsertBefore, instr);
        Tuple *count = Tuple::MakeIntConst(g_103fa5e4, 0x18);
        Tuple *amount = shift->src->next;
        amount->next = Tuple::UseLeaf(count);
    }
    if (type.bits == g_103fa5e8.bits) {
        control = Tuple::Copy(control, MEMPOOL_0);
        SzoRetypeLeaf(control, g_103fa5e8, 0);
    }
    Tuple *t = Tuple::MakeBinary(0x476, type, dst, source, control, Tuple::InsertBefore, instr);
    Tuple::AppendDst(t, Tuple::MakePhysReg(0x161, g_103fa608));
    return t;
}

// 0x1024c630 ?CgiMakeAlignedStringInstrConstCount@@YIPAVTuple@@KVTupleType@@PAV1@1_J1II@Z: old-style const
// mangling; not marked.
Tuple *__fastcall CgiMakeAlignedStringInstrConstCount(TupleType ty, Tuple *a, Tuple *b, __int64 n, Tuple *c, unsigned x, unsigned y)
{
    return a;
}

// 0x1024b9f0 ?CgiLockOp@@YIPAVTuple@@KKPAV1@PAPAV1@HH@Z: old-style const mangling; not marked.
Tuple *__fastcall CgiLockOp(unsigned a, unsigned b, Tuple *ctx, Tuple **args, int x, int y)
{
    return ctx->dst;
}

// @ 0x1024b630 exact
Tuple *CgiLockCmpXchg128(Tuple *instr, Tuple **args, int prefetch)
{
    unsigned dstPas, comparandPas;
    if (tlsContext.optimizing && !FWvmSafe.value) {
        dstPas = MscGetDstPasIndex(instr);
        comparandPas = MscGetSrcNPasIndex(instr, 4);
        if (!comparandPas)
            comparandPas = dstPas;
        if (!(tlsContext.module->field_398 & 0x20) && prefetch && !NoPrefetch.value)
            CgiAddPrefetchWForLockCmpXchg(instr, args);
    } else {
        comparandPas = 0;
        dstPas = 0;
    }
    Tuple *dst = instr->dst;
    int hasResult = dst && !IsKind(dst, 0xb) && dst->type.bits == g_103fa5dc.bits;
    Tuple *exchangeHigh = CgiLoadPrecolored(2, g_103fa5e8, args[1], instr);
    Tuple *exchangeLow = CgiLoadPrecolored(4, g_103fa5e8, args[2], instr);
    Tuple *target = args[0];
    Tuple *address = LoMakeTmpVarReg(target->type);
    Tuple::MakeUnary(0x13b, target->type, address, target, Tuple::InsertBefore, instr);
    Tuple *memory = Tuple::MakeIndir(0x4fe, g_103fa5e8, 0, 0, address, 0, dstPas, 0xff);
    memory->isVolatile = 1;
    Tuple *comparand = LoForceOprToType(args[3], g_103fa5e8, instr);
    Tuple *pointer = LoMakeTmpVarReg(g_103fa5e8);
    Tuple::MakeUnary(LoMOVorLEA(comparand), g_103fa5e8, pointer, comparand, Tuple::InsertBefore, instr);
    Tuple *lowMemory = Tuple::MakeIndir(0x4fe, g_103fa5e8, 0, 0, pointer, 0, comparandPas, 0xff);
    Tuple *low = CgiLoadPrecolored(1, g_103fa5e8, lowMemory, instr);
    Tuple *highMemory = Tuple::MakeIndir(0x4fe, g_103fa5e8, 0, 8, pointer, 0, comparandPas, 0xff);
    Tuple *high = CgiLoadPrecolored(3, g_103fa5e8, highMemory, instr);
    unsigned long opcode = tlsContext.module->field_398 & 0x20 ? 0x56 : 0x122;
    Tuple *t = Tuple::Volatilize(Tuple::MakeUnary(opcode, g_103fa5e8, memory,
                                                  Tuple::Copy(memory, MEMPOOL_0), Tuple::InsertBefore, instr), 0);
    Tuple::AppendDst(t, low);
    Tuple::AppendDst(t, high);
    Tuple::AppendSrc(t, low);
    Tuple::AppendSrc(t, high);
    Tuple::AppendSrc(t, exchangeLow);
    Tuple::AppendSrc(t, exchangeHigh);
    if (tlsContext.optimizing && !FWvmSafe.value) {
        Tuple::AppendDst(t, Tuple::MakeSymSet(dstPas));
        Tuple::AppendSrc(t, Tuple::MakeSymSet(dstPas));
    }
    Tuple *flags;
    if (hasResult) {
        flags = Tuple::MakeTmpReg(g_103fa608);
        flags->sym->def = t;
        flags->reg = tlsContext.registers + 0x161;
        Tuple::AppendDst(t, flags);
    } else {
        Tuple::AppendDst(t, Tuple::MakePhysReg(0x161, g_103fa608));
    }
    Tuple::MakeUnary(0x13b, g_103fa5e8, lowMemory, low, Tuple::InsertBefore, instr);
    Tuple *result = Tuple::MakeUnary(0x13b, g_103fa5e8, highMemory, high, Tuple::InsertBefore, instr);
    if (hasResult) {
        Tuple *low32 = Tuple::MakeReg(0x4fb, g_103fa5dc, SymMakeEquiv(Read_sym(instr->dst), g_103fa5dc, 4, 0), 0);
        result = Tuple::MakeUnary(0x27a, g_103fa5dc, low32, flags, Tuple::InsertBefore, instr);
    }
    return result;
}

// @ 0x1024bd80 forced conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; frame align pad; reg t589 edx; reg _t$1#1 ecx; reg t572 eax; order 0 26 < 24
// Builds a vector from its elements with one insert instruction each; the constant ones come from memory at once.
void CgiMMCombineArgsUsingInsert(Tuple *t, Tuple *instr, int count, Tuple **const args)
{
    int intrinsic = instr->intrinNum;
    int size = t->type.ShortSize();
    int isYmm = size == 0x20;
    TupleType xmmType((TyBaseType)t->type.Base(), 0x10);
    unsigned long insert = 0x316;
    int elementSize;
    switch (intrinsic) {
    case 0x30f: case 0x318:
        elementSize = 1; insert = 0x254; break;
    case 0x1fe: case 0x1ff:
        elementSize = 4; insert = 0x248; break;
    case 0x30d: case 0x316:
        elementSize = 4; insert = 0x255; break;
    case 0x546:
        elementSize = 8; insert = 0x256; break;
    case 0x30e: case 0x317:
        elementSize = 2; insert = 0x1c8; break;
    case 0x83a: case 0x840:
        elementSize = 4; break;
    case 0x83b: case 0x841:
        elementSize = 1; insert = 0x381; break;
    case 0x83c: case 0x842:
        elementSize = 2; insert = 0x384; break;
    case 0x83d: case 0x843:
        elementSize = 4; insert = 0x382; break;
    case 0x83e: case 0x844:
        elementSize = 8; insert = 0x383; break;
    default:
        __assume(0);
    }
    int perLane = size / elementSize;
    if (size == 0x20)
        perLane = count / 2;
    if (!(IntrinOpcodeMap[intrinsic].flags & 0x400))
        CgiReverseArgs(args, count);

    Tuple *low, *high, *lane;
    int hasConstants;
    for (int i = 0; i < count; ++i) {
        Tuple *arg = args[i];
        int index = i % perLane;
        if (index == 0) {
            if (i == 0)
                low = lane = LoMakeTmpVarReg(xmmType);
            else
                high = lane = LoMakeTmpVarReg(xmmType);
            if (CgiHasAnyConstantArg(t, perLane, &args[i])) {
                Tuple *constant = Tuple::MakeInstrNoSrc(LoMoveOpcode(xmmType), xmmType, lane, Tuple::InsertBefore, t);
                CgiMMCombineConstantArgs(constant, perLane, &args[i], 1);
                if (isYmm)
                    constant->opcode = MapOpcode(Vex_Opcodes[constant->opcode]);
                hasConstants = 1;
            } else {
                hasConstants = 0;
            }
        }
        if (!hasConstants && index == 0) {
            if (IsScalar(arg) && elementSize < 4) {
                Tuple *wide = LoMakeTmpVarReg(TupleType((TyBaseType)(arg->type.bits >> 12 & 0x1f), 4));
                unsigned long widen = elementSize == 2 ? 0x162 : 0x160;
                Tuple::MakeUnary(widen, wide->type, wide, arg, Tuple::InsertBefore, t);
                arg = wide;
            }
            unsigned long opcode = IsScalar(arg) ? (elementSize > 4 ? 0x151 : 0x13e) : 0x159;
            if (isYmm)
                opcode = Vex_Opcodes[opcode];
            Tuple::MakeUnary(opcode, xmmType, lane, arg, Tuple::InsertBefore, t);
            continue;
        }
        if (hasConstants && CgiGetConstArg(t, arg))
            continue;
        if (!IsScalar(arg))
            index <<= 4;
        Tuple::MakeTernary(insert, xmmType, lane, lane, arg, Tuple::MakeIntConst(g_103fa5c4, index), Tuple::InsertBefore,
                           t);
    }
    if (size == 0x20) {
        Tuple::AppendSrc(t, Tuple::UseLeaf(low));
        Tuple::ChangeLeafType(t->src, t->type);
        Tuple::AppendSrc(t, high);
        Tuple::AppendSrc(t, Tuple::MakeIntConst(g_103fa5c4, 1));
    } else {
        t->opcode = MapOpcode(LoMoveOpcode(t->type));
        Tuple::PrependSrc(t, lane);
    }
    Tuple::PrependDst(t, instr->dst);
}

// The two halves of a constant.
union Constant64 {
    struct { int low, high; };
    __int64 value;
};
static __forceinline __int64 Combine(int low, int high)
{
    Constant64 c;
    c.low = low;
    c.high = high;
    return c.value;
}

// @ 0x1024ca20 forced frame align on; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; prio _sign$1 first; reg _mask$1 ebx; reg t871 ecx; reg s1031 edx
// floor and ceil: converts to an integer and back, and corrects by one when that rounded the wrong way.
Tuple *CgiMathInlineFloorCeil(Tuple *instr, Tuple **const args)
{
    if (!Read_dst(instr))
        return instr->next;
    TupleType type = instr->type;
    TupleType integerType(TyInteger, instr->type.ShortSize());
    int isCeil;
    switch (instr->intrinNum) {
    case 0xc3:
    case 0xe7:
        isCeil = 1;
        break;
    case 0xc4:
    case 0xe8:
        isCeil = 0;
        break;
    default:
        __assume(0);
    }
    int minLow, minHigh;
    unsigned long toInt, toFloat, moveMask, unpack, compare, load, move;
    int needsClear;
    if (instr->type.ShortSize() == 4) {
        minLow = 0x80000000;
        minHigh = 0;
        toInt = 0x6f;
        toFloat = 0x67;
        moveMask = 0x14b;
        unpack = 0x2ab;
        compare = 0x2a6;
        load = 0x113;
        move = 0x159;
        needsClear = 0;
    } else {
        minLow = 0;
        minHigh = 0x80000000;
        toInt = 0x6e;
        toFloat = 0x66;
        unpack = 0x2aa;
        moveMask = 0x14a;
        compare = 0x2a5;
        load = 0x112;
        move = 0x154;
        needsClear = 1;
    }
    Tuple *integer = LoMakeTmpVarReg(integerType);
    Tuple *mask = LoMakeTmpVarReg(integerType);
    Tuple *value = LoMakeTmpVarReg(type);
    Tuple *rounded = LoMakeTmpVarReg(type);
    Tuple::MakeUnary(move, type, value, args[0], Tuple::InsertBefore, instr);
    Tuple *done = Tuple::MakeLabel(newlabel());
    Tuple::InsertAfter(instr, done);
    Tuple::MakeUnary(toInt, integerType, integer, value, Tuple::InsertBefore, instr);
    if (needsClear) {
        Tuple *clear = Tuple::MakeInstrNoSrc(load, type, rounded, Tuple::InsertBefore, instr);
        Tuple *use = Tuple::MakeExcept(0x577, type);
        Tuple::AppendSrc(use, clear->dst);
        Tuple::InsertAfter(clear, use);
    }
    // The integer that conversions give for numbers out of range.
    Tuple *flags = Tuple::MakeTmpReg(g_103fa608);
    flags->reg = tlsContext.registers + 0x161;
    Tuple *t = Tuple::MakeBinary(0x32, integerType, flags, integer,
                                 Tuple::MakeIntConst(integerType, Combine(minLow, minHigh)),
                                 Tuple::InsertBefore, instr);
    flags->sym->def = t;
    Tuple::MakeBranch(0xff, 1, done, flags, t, Tuple::InsertBefore, instr);
    Tuple::MakeUnary(toFloat, type, rounded, integer, Tuple::InsertBefore, instr);
    flags = Tuple::MakeTmpReg(g_103fa608);
    flags->reg = tlsContext.registers + 0x161;
    t = Tuple::MakeBinary(compare, type, flags, rounded, value, Tuple::InsertBefore, instr);
    flags->sym->def = t;
    Tuple::MakeBranch(0xff, 1, done, flags, t, Tuple::InsertBefore, instr);
    Tuple::MakeBinary(unpack, type, value, value, value, Tuple::InsertBefore, instr);
    Tuple::MakeUnary(moveMask, integerType, mask, value, Tuple::InsertBefore, instr);
    Tuple *sign = Tuple::MakeReg(0x4fb, g_103fa5e4, SymMakeEquiv(mask->sym, g_103fa5e4, 4, 0), 0);
    Tuple::MakeBinary(0xa, g_103fa5e4, sign, sign, Tuple::MakeIntConst(g_103fa5e4, 1), Tuple::InsertBefore, instr);
    if (isCeil) {
        Tuple::MakeBinary(0x2b5, g_103fa5e4, sign, sign, Tuple::MakeIntConst(g_103fa5e4, 1), Tuple::InsertBefore, instr);
        Tuple::MakeBinary(3, integerType, integer, integer, mask, Tuple::InsertBefore, instr);
    } else {
        Tuple::MakeBinary(0x29e, integerType, integer, integer, mask, Tuple::InsertBefore, instr);
    }
    Tuple::MakeUnary(toFloat, type, value, integer, Tuple::InsertBefore, instr);
    return Tuple::MakeUnary(move, type, instr->dst, value, Tuple::InsertAfter, done);
}

CHECKED_READ(def)
static __forceinline Tuple *ScaledElement(TupleType type, long offset, Tuple *base, Tuple *index, unsigned pas, int scale)
{
    Tuple *element = Tuple::MakeIndir(0x4ff, type, 0, offset, base, index, pas, 0xff);
    element->scale = scale;
    return element;
}

// @ 0x1024ce70 forced frame align on; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; conv ?MakePhysRegTmpReg@Tuple@@SIPAV1@KVTupleType@@@Z dead=0
// A loop over two elements a turn that ends when they differ. The mode says who wants the result: 1 the difference,
// 3 and 4 a branch, any other an int.
Tuple *CgiMemcmpLoopUnroll2(Tuple *instr, Tuple **args, int size, int count, int mode, Tuple *user, Tuple *branch)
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
    if (mode == 2)
        mode = 1;
    if (mode != 4)
        Tuple::MakeLabel(newlabel());
    TupleType integerType(TyInteger, (unsigned short)size);
    Tuple *result = LoMakeTmpVarReg(type);
    Tuple *left = LoMakeTmpVarReg(g_103fa5bc);
    Tuple::MakeUnary(0x13b, g_103fa5bc, left, args[0], Tuple::InsertBefore, instr);
    Tuple *right = LoMakeTmpVarReg(g_103fa5bc);
    Tuple::MakeUnary(0x13b, g_103fa5bc, right, args[1], Tuple::InsertBefore, instr);
    Tuple *length = LoMakeTmpVarReg(g_103fa5bc);
    Tuple::MakeUnary(0x13b, g_103fa5bc, length, args[2], Tuple::InsertBefore, instr);
    int isOdd = args[2]->valueLow & 1;
    Tuple *index = LoMakeTmpVarReg(g_103fa5bc);
    Tuple::MakeUnary(0x13b, g_103fa5bc, index, Tuple::MakeIntConst(g_103fa5bc, -isOdd), Tuple::InsertBefore, instr);
    Tuple *middle = 0;
    if (isOdd) {
        middle = Tuple::MakeLabel(newlabel());
        Tuple::MakeBranch(0x103, 0, middle, 0, 0, Tuple::InsertBefore, instr);
    }
    Tuple *top = Tuple::MakeLabel(newlabel());
    top->label->flags_47 |= 4;
    Tuple::InsertBefore(instr, top);
    Tuple *differ = mode == 4 ? branch->src->symbol_24->label : Tuple::MakeLabel(newlabel());
    unsigned leftPas = 0, rightPas = 0;
    CContext *state = &tlsContext;
    __assume(state != 0);
    if (state->optimizing && !FWvmSafe.value) {
        leftPas = MscGetSrcPasIndex(instr);
        rightPas = MscGetSrcNPasIndex(instr, 2);
    }
    Tuple *a = ScaledElement(integerType, 0, left, index, leftPas, scale);
    Tuple *b = ScaledElement(integerType, 0, right, index, rightPas, scale);
    Tuple *flags = Tuple::MakePhysRegTmpReg(0x161, g_103fa608);
    Tuple *t;
    if (mode == 1) {
        Tuple *value = LoMakeTmpVarReg(type);
        unsigned long opcode = size == 1 ? 0x160 : 0x162;
        Tuple::MakeUnary(opcode, type, result, a, Tuple::InsertBefore, instr);
        Tuple::MakeUnary(opcode, type, value, b, Tuple::InsertBefore, instr);
        t = Tuple::MakeBinary(0x29e, type, result, result, value, Tuple::InsertBefore, instr);
        Tuple::AppendDst(t, flags);
        flags->sym->def = t;
    } else {
        Tuple *value = LoMakeTmpVarReg(integerType);
        Tuple::MakeUnary(0x13b, integerType, value, a, Tuple::InsertBefore, instr);
        t = Tuple::MakeBinary(0x32, integerType, flags, value, b, Tuple::InsertBefore, instr);
        flags->sym->def = t;
    }
    Tuple::MakeBranch(0xff, 2, differ, flags, t, Tuple::InsertBefore, instr);
    if (middle)
        Tuple::InsertBefore(instr, middle);
    a = ScaledElement(integerType, size, left, index, leftPas, scale);
    b = ScaledElement(integerType, size, right, index, rightPas, scale);
    flags = Tuple::MakePhysRegTmpReg(0x161, g_103fa608);
    if (mode == 1) {
        Tuple *value = LoMakeTmpVarReg(type);
        unsigned long opcode = size == 1 ? 0x160 : 0x162;
        Tuple::MakeUnary(opcode, type, result, a, Tuple::InsertBefore, instr);
        Tuple::MakeUnary(opcode, type, value, b, Tuple::InsertBefore, instr);
        t = Tuple::MakeBinary(0x29e, type, result, result, value, Tuple::InsertBefore, instr);
        Tuple::AppendDst(t, flags);
        flags->sym->def = t;
    } else {
        Tuple *value = LoMakeTmpVarReg(integerType);
        Tuple::MakeUnary(0x13b, integerType, value, a, Tuple::InsertBefore, instr);
        t = Tuple::MakeBinary(0x32, integerType, flags, value, b, Tuple::InsertBefore, instr);
        flags->sym->def = t;
    }
    Tuple::MakeBranch(0xff, 2, differ, flags, t, Tuple::InsertBefore, instr);
    Tuple::MakeBinary(3, g_103fa5bc, index, index, Tuple::MakeIntConst(g_103fa5bc, 2), Tuple::InsertBefore, instr);
    flags = Tuple::MakePhysRegTmpReg(0x161, g_103fa608);
    t = Tuple::MakeBinary(0x32, g_103fa5bc, flags, index, length, Tuple::InsertBefore, instr);
    flags->sym->def = t;
    Tuple::MakeBranch(0xff, 2, top, flags, t, Tuple::InsertBefore, instr);
    switch (mode) {
    default: {
        Tuple::MakeUnary(0x13b, type, result, Tuple::MakeIntConst(type, 0), Tuple::InsertBefore, instr);
        Tuple *done = Tuple::MakeLabel(newlabel());
        Tuple::MakeBranch(0x103, 0, done, 0, 0, Tuple::InsertBefore, instr);
        Tuple::InsertBefore(instr, differ);
        Tuple::MakeUnary(0x10a, type, result, Tuple::MakePhysReg(0x161, g_103fa608), Tuple::InsertBefore, instr);
        Tuple::MakeBinary(0x16d, type, result, result, Tuple::MakeIntConst(type, 1), Tuple::InsertBefore, instr);
        Tuple::InsertBefore(instr, done);
        return Tuple::MakeUnary(0x13b, type, instr->dst, result, Tuple::InsertBefore, instr);
    }
    case 3:
        Tuple::MakeBranch(0x103, 0, branch->src->symbol_24->label, 0, 0, Tuple::InsertBefore, instr);
        Tuple::InsertBefore(instr, differ);
        // fall through
    case 4:
        user->opcode = MapOpcode(0x4f6);
        Tuple::RemoveBranch(branch);
        return t;
    case 1:
        Tuple::InsertBefore(instr, differ);
        return Tuple::MakeUnary(0x13b, type, instr->dst, result, Tuple::InsertBefore, instr);
    }
}

// @ 0x102501e0 forced frame align on; headmerge L72#2 off; headmerge L123#2 off; spill _address$1; reg _pas$1 ecx; reg _args$1#2 ecx; reg _args$1#6 ecx; reg _t$1 ebx; reg _t$2 ebx; reg _t$3 ebx; reg t1282 edx; reg t1283 ecx; reg t1284 ecx; reg t1286 ecx; reg t1288 ecx; reg t1290 ecx; reg t1293 eax; reg t1316 ecx; reg t1322 eax; reg t1324 ecx; reg t1326 ecx; reg t1378 ecx; reg s1623 ecx; reg s1625 ecx; reg s1631 ecx; reg s1635 ecx; reg s1640 edx; reg s1642 edx; reg s1645 ecx; reg s1647 ecx
// XSAVE, XRSTOR, FXSAVE and the like, XGETBV and XSETBV.
Tuple *CgiXIntrin(Tuple *instr, Tuple **const args)
{
    int intrinsic = instr->intrinNum;
    unsigned pas = 1;
    int isSave = 1;
    Tuple *rax = Tuple::MakeTmpReg(g_103fa5e8);
    rax->reg = tlsContext.registers + 1;
    Tuple *rdx = Tuple::MakeTmpReg(g_103fa5e8);
    rdx->reg = tlsContext.registers + 3;
    Tuple *eax = Tuple::MakeTmpReg(g_103fa5e4);
    eax->reg = tlsContext.registers + 17;
    Tuple *edx = Tuple::MakeTmpReg(g_103fa5e4);
    edx->reg = tlsContext.registers + 19;
    Tuple *ecx = Tuple::MakeTmpReg(g_103fa5e4);
    ecx->reg = tlsContext.registers + 18;
    Tuple *t;
    unsigned long opcode;
    switch (intrinsic) {
    case 0x7ae:
        intrinsic = 0x7ae;
        break;
    case 0x7ad:
        intrinsic = 0x7ad;
        break;
    case 0x7ac:
        opcode = 0x2c5;
        isSave = 0;
        intrinsic = 0x7aa;
        break;
    case 0x7ab:
        opcode = 0x2c7;
        intrinsic = 0x7aa;
        break;
    case 0x7aa:
        opcode = 0x2c6;
        intrinsic = 0x7aa;
        break;
    case 0x923:
        opcode = 0x2ca;
        intrinsic = 0x7aa;
        break;
    case 0x922:
        opcode = 0x2c9;
        intrinsic = 0x7aa;
        break;
    case 0x928:
        opcode = 0xe8;
        isSave = 0;
        intrinsic = 0x925;
        break;
    case 0x927:
        opcode = 0xe7;
        isSave = 0;
        intrinsic = 0x925;
        break;
    case 0x926:
        opcode = 0xea;
        intrinsic = 0x925;
        break;
    case 0x925:
        opcode = 0xe9;
        break;
    case 0x924:
        opcode = 0x2c8;
        isSave = 0;
        intrinsic = 0x7aa;
        break;
    default:
        __assume(0);
    }
    switch (intrinsic) {
    default: {
        if (tlsContext.optimizing && !FWvmSafe.value)
            pas = MscGetSrcPasIndex(instr);
        Tuple *address = LoMakeTmpVarReg(g_103fa5e8);
        Tuple::MakeUnary(0x13b, g_103fa5e8, address, args[0], Tuple::InsertBefore, instr);
        t = Tuple::MakeInstr(opcode, g_103fa5ec, Tuple::InsertBefore, instr);
        Tuple *memory = Tuple::MakeIndir(0x4fe, g_103fa5e8, 0, 0, address, 0, pas, 0xff);
        if (isSave)
            Tuple::AppendDst(t, memory);
        else
            Tuple::AppendSrc(t, memory);
        break;
    }
    case 0x7ae: {
        Tuple::MakeUnary(0x13b, g_103fa5e8, rdx, args[1], Tuple::InsertBefore, instr);
        Tuple::MakeUnary(0x13b, g_103fa5e8, rax, rdx, Tuple::InsertBefore, instr);
        Tuple::MakeBinary(0x28a, g_103fa5e8, rdx, rdx, Tuple::MakeIntConst(g_103fa5dc, 0x20), Tuple::InsertBefore, instr);
        Tuple *high = Tuple::MakeReg(0x4fb, g_103fa5e4, SymMakeEquiv(rdx->sym, g_103fa5e4, 4, 0), 0);
        high->reg = tlsContext.registers + 19;
        Tuple *low = Tuple::MakeReg(0x4fb, g_103fa5e4, SymMakeEquiv(rax->sym, g_103fa5e4, 4, 0), 0);
        low->reg = tlsContext.registers + 17;
        Tuple::MakeUnary(0x13b, g_103fa5e4, ecx, args[0], Tuple::InsertBefore, instr);
        t = Tuple::MakeInstr(0x2cc, g_103fa5ec, Tuple::InsertBefore, instr);
        Tuple::AppendSrc(t, ecx);
        Tuple::AppendSrc(t, high);
        Tuple::AppendSrc(t, low);
        return t;
    }
    case 0x7ad: {
        Tuple::MakeUnary(0x13b, g_103fa5e4, ecx, args[0], Tuple::InsertBefore, instr);
        t = Tuple::MakeInstr(0x2cb, g_103fa5e4, Tuple::InsertBefore, instr);
        Tuple::AppendDst(t, eax);
        Tuple::AppendDst(t, edx);
        Tuple::AppendSrc(t, ecx);
        Tuple *high = Tuple::MakeReg(0x4fb, g_103fa5e8, SymMakeEquiv(edx->sym, g_103fa5e8, 4, 0), 0);
        high->reg = tlsContext.registers + 3;
        t = Tuple::MakeBinary(0x288, g_103fa5e8, high, high, Tuple::MakeIntConst(g_103fa5c4, 0x20), Tuple::InsertBefore, instr);
        t->dst->reg = tlsContext.registers + 3;
        Tuple *low = Tuple::MakeReg(0x4fb, g_103fa5e8, SymMakeEquiv(eax->sym, g_103fa5e8, 4, 0), 0);
        low->reg = tlsContext.registers + 1;
        t = Tuple::MakeBinary(0x16d, g_103fa5e8, low, low, high, Tuple::InsertBefore, instr);
        Tuple::MakeUnary(0x13b, g_103fa5e8, instr->dst, t->dst, Tuple::InsertBefore, instr);
        return t;
    }
    case 0x7aa: {
        Tuple *mask = LoMakeTmpVarReg(g_103fa5e8);
        Tuple::MakeUnary(0x13b, g_103fa5e8, mask, args[1], Tuple::InsertBefore, instr);
        Tuple *shifted = LoMakeTmpVarReg(g_103fa5e8);
        Tuple::MakeUnary(0x13b, g_103fa5e8, shifted, mask, Tuple::InsertBefore, instr);
        Tuple::MakeBinary(0x28a, g_103fa5e8, shifted, shifted, Tuple::MakeIntConst(g_103fa5dc, 0x20), Tuple::InsertBefore, instr);
        Tuple *low = Tuple::MakeReg(0x4fb, g_103fa5e4, SymMakeEquiv(mask->sym, g_103fa5e4, 4, 0), 0);
        Tuple *high = Tuple::MakeReg(0x4fb, g_103fa5e4, SymMakeEquiv(shifted->sym, g_103fa5e4, 4, 0), 0);
        if (tlsContext.optimizing && !FWvmSafe.value)
            pas = MscGetSrcPasIndex(instr);
        Tuple *address = LoMakeTmpVarReg(g_103fa5e8);
        Tuple::MakeUnary(0x13b, g_103fa5e8, address, args[0], Tuple::InsertBefore, instr);
        t = Tuple::MakeInstr(opcode, g_103fa5ec, Tuple::InsertBefore, instr);
        Tuple *memory = Tuple::MakeIndir(0x4fe, g_103fa5e8, 0, 0, address, 0, pas, 0xff);
        if (isSave)
            Tuple::AppendDst(t, memory);
        else
            Tuple::AppendSrc(t, memory);
        Tuple::AppendSrc(t, low);
        Tuple::AppendSrc(t, high);
        break;
    }
    }
    if (tlsContext.optimizing && !FWvmSafe.value) {
        Tuple::AppendSrc(t, Tuple::MakeSymSet(MscGetSrcPasIndex(instr)));
        Tuple::AppendDst(t, Tuple::MakeSymSet(MscGetDstPasIndex(instr)));
    }
    return t;
}

// @ 0x1024e450 forced frame align on
Tuple *CgiReadInternalReg(Tuple *instr, unsigned long opcode, Tuple **args)
{
    if (!Read_dst(instr))
        return instr->next;
    Tuple *number = LoMakeTmpVarReg(g_103fa5e4);
    number->reg = tlsContext.registers + 18;
    Tuple::MakeUnary(0x13b, g_103fa5e4, number, LoForceOprToType(args[0], g_103fa5e4, instr), Tuple::InsertBefore, instr);
    Tuple *low = LoMakeTmpVarReg(g_103fa5e8);
    Tuple *eax = Tuple::MakeReg(0x4fb, g_103fa5e4, SymMakeEquiv(low->sym, g_103fa5e4, 4, 0), 0);
    Tuple *high = LoMakeTmpVarReg(g_103fa5e8);
    Tuple *edx = Tuple::MakeReg(0x4fb, g_103fa5e4, SymMakeEquiv(high->sym, g_103fa5e4, 4, 0), 0);
    low->reg = tlsContext.registers + 1;
    eax->reg = tlsContext.registers + 17;
    high->reg = tlsContext.registers + 3;
    edx->reg = tlsContext.registers + 19;
    Tuple *t = Tuple::MakeUnary(opcode, g_103fa5e4, eax, number, Tuple::InsertBefore, instr);
    Tuple::AppendDst(t, edx);
    Tuple::MakeBinary(0x288, g_103fa5e8, high, high, Tuple::MakeIntConst(g_103fa5dc, 0x20), Tuple::InsertBefore, instr);
    Tuple::MakeBinary(0x16d, g_103fa5e8, low, low, high, Tuple::InsertBefore, instr);
    Tuple::MakeUnary(0x13b, g_103fa5e8, instr->dst, low, Tuple::InsertBefore, instr);
    return t;
}

// @ 0x1024dd10 exact
Tuple *CgiRdWrXMSR(Tuple *instr, unsigned long opcode, Tuple **args)
{
    Tuple *result;
    if (opcode == 0x2b0) {
        Tuple *low = LoMakeTmpVarReg(g_103fa5e8);
        low->reg = tlsContext.registers + 1;
        Tuple *high = LoMakeTmpVarReg(g_103fa5e8);
        high->reg = tlsContext.registers + 3;
        Tuple *number = LoMakeTmpVarReg(g_103fa5e4);
        number->reg = tlsContext.registers + 18;
        Tuple::MakeUnary(0x13b, g_103fa5e4, number, args[0], Tuple::InsertBefore, instr);
        Tuple::MakeUnary(0x13b, g_103fa5e8, high, args[1], Tuple::InsertBefore, instr);
        Tuple::MakeUnary(0x13b, g_103fa5e8, low, args[2], Tuple::InsertBefore, instr);
        result = Tuple::MakeInstr(0x2b1, g_103fa5e4, Tuple::InsertBefore, instr);
        Tuple::AppendSrc(result, number);
        Tuple::AppendSrc(result, low);
        Tuple::AppendSrc(result, high);
        CgiTransferDestinationPAS(result, instr);
    } else {
        Tuple *number = LoMakeTmpVarReg(g_103fa5e4);
        number->reg = tlsContext.registers + 18;
        Tuple::MakeUnary(0x13b, g_103fa5e4, number, args[0], Tuple::InsertBefore, instr);
        Tuple *low = LoMakeTmpVarReg(g_103fa5e8);
        low->reg = tlsContext.registers + 1;
        Tuple *high = LoMakeTmpVarReg(g_103fa5e8);
        high->reg = tlsContext.registers + 3;
        Tuple *t = Tuple::MakeInstr(0x205, g_103fa5e4, Tuple::InsertBefore, instr);
        Tuple::AppendDst(t, low);
        Tuple::AppendDst(t, high);
        Tuple::AppendSrc(t, number);
        CgiTransferSourcePAS(t, instr);
        unsigned pas = PasOfSymSetHere(Read_dst(instr)->next);
        Tuple *memory = Tuple::MakeIndir(0x4fe, g_103fa5e8, 0, 0, args[1], 0, pas, 0xff);
        Tuple::MakeUnary(0x13b, g_103fa5e8, memory, high, Tuple::InsertBefore, instr);
        result = Tuple::MakeUnary(0x13b, g_103fa5e8, instr->dst, low, Tuple::InsertBefore, instr);
    }
    return result;
}

// @ 0x1024ae30 forced frame align on; prio k322 80
Tuple *CgiInsertQuadImmediate(Tuple *instr, Tuple **args)
{
    if (IsKind(args[2], 7) && IsKind(args[3], 7))
        return CgiExpandMMIntrin(instr, 4, args);
    Tuple *value = LoMakeTmpVarReg(g_103fa5d4);
    Tuple::MakeUnary(0x142, g_103fa5d4, value, args[0], Tuple::InsertBefore, instr);
    Tuple *field = LoMakeTmpVarReg(g_103fa5d4);
    Tuple::MakeUnary(0x142, g_103fa5d4, field, args[1], Tuple::InsertBefore, instr);
    Tuple *control = LoMakeTmpVarReg(g_103fa5e4);
    Tuple *length = LoMakeTmpVarReg(g_103fa5e4);
    Tuple *index = LoMakeTmpVarReg(g_103fa5e4);
    Tuple *lengthByte = Tuple::MakeReg(0x4fb, g_103fa5dc, SymMakeEquiv(length->sym, g_103fa5dc, 1, 0), 0);
    Tuple *indexByte = Tuple::MakeReg(0x4fb, g_103fa5dc, SymMakeEquiv(index->sym, g_103fa5dc, 1, 0), 0);
    Tuple::MakeUnary(0x13b, g_103fa5dc, lengthByte, LoForceOprToType(args[3], g_103fa5dc, instr), Tuple::InsertBefore, instr);
    Tuple::MakeBinary(0xa, g_103fa5e4, length, length, Tuple::MakeIntConst(g_103fa5e4, 0x3f), Tuple::InsertBefore, instr);
    Tuple::MakeBinary(0x288, g_103fa5e4, control, length, Tuple::MakeIntConst(g_103fa5dc, 8), Tuple::InsertBefore, instr);
    Tuple::MakeUnary(0x13b, g_103fa5dc, indexByte, LoForceOprToType(args[2], g_103fa5dc, instr), Tuple::InsertBefore, instr);
    Tuple::MakeBinary(0xa, g_103fa5e4, index, index, Tuple::MakeIntConst(g_103fa5e4, 0x3f), Tuple::InsertBefore, instr);
    Tuple::MakeBinary(0x16d, g_103fa5e4, control, control, index, Tuple::InsertBefore, instr);
    Tuple::MakeTernary(0x1c8, g_103fa5d4, field, field, control, Tuple::MakeIntConst(g_103fa5dc, 4), Tuple::InsertBefore, instr);
    Tuple::MakeBinary(0x2bf, g_103fa5d4, value, value, field, Tuple::InsertBefore, instr);
    return Tuple::MakeUnary(0x142, instr->dst->type, instr->dst, value, Tuple::InsertBefore, instr);
}

// @ 0x1024e800 forced frame align on; reg t627 eax
Tuple *CgiReadTSCP(Tuple *instr, Tuple **args)
{
    Tuple *low = LoMakeTmpVarReg(g_103fa5e8);
    Tuple *eax = Tuple::MakeReg(0x4fb, g_103fa5e4, SymMakeEquiv(low->sym, g_103fa5e4, 4, 0), 0);
    Tuple *high = LoMakeTmpVarReg(g_103fa5e8);
    Tuple *edx = Tuple::MakeReg(0x4fb, g_103fa5e4, SymMakeEquiv(high->sym, g_103fa5e4, 4, 0), 0);
    Tuple *aux = LoMakeTmpVarReg(g_103fa5e8);
    Tuple *ecx = Tuple::MakeReg(0x4fb, g_103fa5e4, SymMakeEquiv(aux->sym, g_103fa5e4, 4, 0), 0);
    low->reg = tlsContext.registers + 1;
    eax->reg = tlsContext.registers + 17;
    high->reg = tlsContext.registers + 3;
    edx->reg = tlsContext.registers + 19;
    aux->reg = tlsContext.registers + 2;
    ecx->reg = tlsContext.registers + 18;
    Tuple *t = Tuple::MakeInstrNoSrc(0x2c4, g_103fa5e4, eax, Tuple::InsertBefore, instr);
    Tuple::AppendDst(t, edx);
    Tuple::AppendDst(t, ecx);
    // the processor number goes to memory
    Tuple *address = args[0];
    address = Tuple::MakeTmpUnary(LoMOVorLEA(address), ((TupleType &)tlsContext.pointerType), address,
                                  Tuple::InsertBefore, instr);
    Tuple *memory = Tuple::MakeIndir(0x4fe, g_103fa5e4, 0, 0, address->dst, 0, 1, 0xff);
    Tuple *store = Tuple::MakeUnary(0x13b, g_103fa5c4, memory, ecx, Tuple::InsertBefore, instr);
    if (tlsContext.optimizing && !FWvmSafe.value)
        Tuple::AppendDst(store, Tuple::MakeSymSet(MscGetSrcPasIndex(instr)));
    Tuple *dst = instr->dst;
    if (dst && HasSymbol(dst)) {
        Tuple::MakeBinary(0x288, g_103fa5e8, high, high, Tuple::MakeIntConst(g_103fa5dc, 0x20), Tuple::InsertBefore, instr);
        Tuple::MakeBinary(0x16d, g_103fa5e8, low, low, high, Tuple::InsertBefore, instr);
        Tuple::MakeUnary(0x13b, g_103fa5e8, dst, low, Tuple::InsertBefore, instr);
    } else {
        Tuple *use = Tuple::MakeExcept(0x577, g_103fa5ec);
        Tuple::AppendSrc(use, low);
        Tuple::AppendSrc(use, high);
        Tuple::InsertBefore(instr, use);
    }
    return t;
}
