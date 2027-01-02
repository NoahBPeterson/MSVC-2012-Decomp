// build: ltcg /Ob1
// Expands a memcpy, a memset or a string instruction of a constant size into moves through a register.
// The original's TupleType constructor is out of line, and its Init is noalias.
#define TUPLETYPE_MAKE
#define TUPLETYPE_INIT __declspec(noalias)
#include "expand_b210.h"

// The original's TupleType::Size is out of line: it is called here, not inlined.
static __forceinline unsigned SizeOf(const TupleType &t)
{
    return t.bits & 0xfff;
}

enum { KIND_SYM = 3, KIND_CONST = 7 };             // Tuple::kind
enum { TyFloat = 5 };

int CgiFloatCopyCandidate(int size, unsigned __int64 length, Tuple **const args);
int CgiGcpuBlockIntrinBreakAlignOracle(Tuple *instr, Tuple **const args);
int CgiGetBlockIntrinArgAlign(Tuple *, Tuple *, int, int);
Tuple *CgiSetupRepeatedPatternForBlockInit(Tuple *value, TupleType, Tuple *where);
Tuple *CgiSetupXVal(TupleType, Tuple *value, Tuple *where);

#define MIN(a, b) ((a) < (b) ? (a) : (b))

// Bodies for callees that leave ecx alone: the link knows it, and the original counts on it.
__declspec(noinline) void TupleType::Init(TyBaseType base, unsigned short size, TyFEAlign)
{
    bits = (size & 0xfff) | ((base & 0x1f) << 12);
}
__declspec(noinline) unsigned char Tuple::get_kind() { return kind; }

// The element size of a string instruction: loaded without its sign, which is extended afterwards.
static __forceinline int ElementSize(Tuple *instr)
{
    unsigned raw = instr->elem;
    __assume(raw <= 0xffff);
    return (short)raw;
}

// @ 0x10151a10 forced 0,1,2,6,8,10,11,23,24,26,27,28,31,32,33,34,53,54,55,35,36,38,39,40,41,49,50,51,52,37,42,29,30,43,44,47,48,12,9,25,7,18,19,20,22,13,14,16,17,3,4,5,21/15,45,46; frame align on; reg _reg$1 ecx
Tuple *CgiUnrollBlockIntrin(Tuple *instr, Tuple **const args)
{
    int isFloat = 0;
    unsigned __int64 size = args[2]->value_u64;
    int isFill;
    int align;
    unsigned srcPas, dstPas;
    Tuple *to;
    Tuple *from;
    switch (instr->intrinNum) {
    case 0xac:
        isFill = 0;
        to = args[0];
        from = args[1];
        if (from->kind != KIND_SYM) {
            from = LoMakeTmpVarReg(g_103fa5e8);
            Tuple::MakeUnary(0x13b, g_103fa5e8, from, args[1], Tuple::InsertBefore, instr);
        }
        align = MIN(CgiGetBlockIntrinArgAlign(to, args[3], 8, 1), CgiGetBlockIntrinArgAlign(from, args[4], 8, 1));
        srcPas = MscGetSrcPasIndex(instr);
        dstPas = MscGetDstPasIndex(instr);
        if (CgiGcpuBlockIntrinBreakAlignOracle(instr, args))
            align = 8;
        isFloat = CgiFloatCopyCandidate(align, size, args);
        break;
    case 0x96:
        align = ElementSize(instr);
        size *= (unsigned)align;
        srcPas = MscGetSrcPasIndex(instr);
        dstPas = MscGetDstPasIndex(instr);
        if (CgiGcpuBlockIntrinBreakAlignOracle(instr, args))
            align = 8;
        to = args[0];
        from = args[1];
        if (from->kind != KIND_SYM) {
            from = LoMakeTmpVarReg(g_103fa5e8);
            Tuple::MakeUnary(0x13b, g_103fa5e8, from, args[1], Tuple::InsertBefore, instr);
        }
        isFill = 0;
        isFloat = CgiFloatCopyCandidate(align, size, args);
        break;
    case 0x97:
        align = ElementSize(instr);
        size *= (unsigned)align;
        if (CgiGcpuBlockIntrinBreakAlignOracle(instr, args)) {
            align = 8;
            TupleType type(TyInteger, (unsigned short)align);
            to = args[0];
            from = LoMakeTmpVarReg(type);
            Tuple::MakeUnary(0x13b, type, from, CgiSetupRepeatedPatternForBlockInit(args[1], type, instr),
                             Tuple::InsertBefore, instr);
        } else {
            TupleType type(TyInteger, (unsigned short)align);
            to = args[0];
            from = LoMakeTmpVarReg(type);
            Tuple::MakeUnary(0x13b, type, from, args[1], Tuple::InsertBefore, instr);
        }
        isFill = 1;
        srcPas = 0;
        dstPas = MscGetDstPasIndex(instr);
        break;
    default:
        isFill = 1;
        to = args[0];
        align = CgiGetBlockIntrinArgAlign(to, args[3], 8, IsKind(args[1], KIND_CONST));
        if (CgiGcpuBlockIntrinBreakAlignOracle(instr, args))
            align = 8;
        from = CgiSetupXVal(TupleType(TyInteger, (unsigned short)align), args[1], instr);
        srcPas = 0;
        dstPas = MscGetDstPasIndex(instr);
        break;
    }
    Tuple *target;
    if (IsKind(to, KIND_SYM)) {
        target = to;
    } else {
        target = LoMakeTmpVarReg(g_103fa5e8);
        Tuple::MakeUnary(0x13b, g_103fa5e8, target, to, Tuple::InsertBefore, instr);
    }

    Tuple *result;
    long offset = 0;
    unsigned piece = align;
    do {
        TupleType type = isFloat && piece == align ? TupleType((TyBaseType)TyFloat, (unsigned short)piece)
                                                   : TupleType(TyInteger, (unsigned short)piece);
        while (size >= piece) {
            Tuple *store;
            if (target->get_kind() == KIND_SYM)
                store = Tuple::MakeSym(SymExtractOpcode[target->sym->storage], type,
                                       SymMakeEquiv(target->sym, type, piece, offset));
            else
                store = Tuple::MakeIndir(0x4fe, type, 0, offset, target, 0, dstPas, 0xff);
            Tuple *load;
            unsigned char kind = from->get_kind();
            if (!isFill) {
                if (kind == KIND_SYM)
                    load = Tuple::MakeSym(SymExtractOpcode[from->sym->storage], type,
                                          SymMakeEquiv(from->sym, type, piece, offset));
                else
                    load = Tuple::MakeIndir(0x4fe, type, 0, offset, from, 0, srcPas, 0xff);
            } else {
                tagSYM *reg;
                if (kind == 1 && from->get_reg() && from->get_reg()->storage == 1)
                    reg = RegGetSubReg(from->reg, SizeOf(type) * 8, 0);
                else
                    reg = from->reg;
                load = Tuple::MakeReg(0x4fb, type, SymMakeEquiv(from->sym, type, SizeOf(type), 0), reg);
            }
            result = Tuple::MakeUnary(LoMoveOpcode(type), type, store, load, Tuple::InsertBefore, instr);
            offset += piece;
            size -= piece;
        }
        piece >>= 1;
    } while (piece >= 1);
    return result;
}
