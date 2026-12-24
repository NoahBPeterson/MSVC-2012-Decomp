// build: ltcg
// Machine operands in an assembly listing.
#include "tuple.h"

struct tagSYM {
    char field_0[12];
    tagSYM *base;
    char field_10[16];
    unsigned reg;
    int field_24;
    long offset;
};
struct tagSYMBOL {
    char field_0[0x34];
    unsigned char kind;
};
struct RegisterInfo {
    TupleType type;
    char field_4[0x60];
};
template<class T, class V> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> Msdos;
extern const char *const RegName[];
// Thread state starts at 0x190 in this link.
struct ListState {
    char field_190[0x98a0 - 0x190];
    int column;
    char field_98a4[0x113f4 - 0x98a4];
    RegisterInfo *registers;
};
extern __declspec(thread) ListState tls_190;
extern TupleType g_103e7370, g_103e736c, g_103e7368;
extern const char g_1003f1c4[];
extern const char g_1003f184[];
extern const char g_1003a660[];
extern const char g_1003f188[];
extern const char g_10028680[];
extern const char g_100188ec[];
extern const char g_1002bb38[];
extern const char g_10028320[];
extern const char g_1003f190[];
extern const char g_1002d63c[];
extern const char g_1003f194[];
extern const char g_1002bb3c[];
extern const char g_1003f198[];

int __cdecl LiPrint(const char *, ...);
void LiPrintBeSym(tagSYM *);
void LiPrintFeSym(tagSYMBOL *);
void MdPrintPrefix(Tuple *, Tuple *, int);
extern const char g_1003f1a0[];
// Matched definition from print.cpp. The size is unused in this link.
__declspec(noinline) void MdPrintOffset(long off, int)
{
    if (off)
        tls_190.column += LiPrint(g_1003f1a0, off);
}
tagSYM *MscGetCorrespondingXMMRegister(tagSYM *, int);
// Reduced from code.obj's function: the caller only depends on it storing through `offset` without keeping the address.
__declspec(noinline) tagSYM *get_local_base_reg(Tuple *t, long *offset)
{
    tagSYM *sym;
    long value = 0;
    if (t->opcode == 0x4fc) {
        sym = t->sym;
    } else {
        sym = t->indirectSym;
        value = t->field_38;
    }
    value += sym->offset;
    if (offset)
        *offset = value;
    return sym->base;
}

static __forceinline bool shortVector(const TupleType &type)
{
    unsigned base = type.BaseType();
    return (base == 12 && ((unsigned short)type.bits & 0xfff) <= 16) ||
           (base == 13 && ((unsigned short)type.bits & 0xfff) <= 16) ||
           (base == 14 && ((unsigned short)type.bits & 0xfff) <= 16);
}

static __forceinline void printOffsetPrefix()
{
    tls_190.column += LiPrint(g_1003f188);
    if (Msdos.value)
        tls_190.column += LiPrint(g_10028680);
}

static __forceinline unsigned indexNumber(Tuple *index)
{
    tagSYM *reg = index->reg;
    const TupleType &type = index->type;
    if (TupleType::EquivType(type, g_103e7370) ||
        TupleType::EquivType(type, g_103e736c) ||
        TupleType::EquivType(type, g_103e7368) || shortVector(type))
        ;
    else
        reg = reg->base;
    return reg->reg;
}

static __forceinline void printScale(Tuple *o, int &column)
{
    unsigned shift = o->operandFlags & 15;
    if (shift > 0)
        column += LiPrint(g_1002d63c, 1 << shift);
}

static __forceinline void finishAddress(Tuple *o, long offset, int n, int &column)
{
    tagSYM *sym = o->indirectSym;
    if (sym)
        offset += sym->offset - sym->base->offset;
    MdPrintOffset(offset, n);
    column += LiPrint(g_1002bb3c);
}

// @ 0x10252030 layout
// Still open in truth, at 84%: regalloc: with frame align pad+callee, reg _value$1 ecx and reg _column$2 edi forced the build has the original's 1772 bytes; left are the column address (add edi, 0x98a0 where the original has lea edi, [eax+0x98a0]; __assume, a block pointer and copyprop off did not give it) and with it which copy of the common tail stays. check.py wrongly says layout: it stops at the first unused entry of the jump table
void __fastcall MdPrintOperand(Tuple *t, Tuple *o, int n)
{
    int *column;
    MdPrintPrefix(t, o, n);
    switch (o->opcode) {
    case 0x4fb: {
        tagSYM *reg = o->reg;
        unsigned number = reg->reg;
        if (tls_190.registers[number].type.BaseType() == 5 ||
            (tls_190.registers[number].type.BaseType() == 12 && ((unsigned short)tls_190.registers[number].type.bits & 0xfff) <= 16) ||
            (tls_190.registers[number].type.BaseType() == 13 && ((unsigned short)tls_190.registers[number].type.bits & 0xfff) <= 16) ||
            (tls_190.registers[number].type.BaseType() == 14 && ((unsigned short)tls_190.registers[number].type.bits & 0xfff) <= 16))
            number = MscGetCorrespondingXMMRegister(reg, 0)->reg;
        tls_190.column += LiPrint(RegName[number]);
        break;
    }
    case 0x4f7:
        if (((unsigned short)o->type.bits & 0xfff) == 8 && t->opcode == 0x13b &&
            t->dst->opcode == 0x4fb && t->src == o)
            tls_190.column += LiPrint(g_1003a660, o->field_28, o->field_2c);
        else
            tls_190.column += LiPrint(g_1003f1c4, o->field_28);
        break;
    case 0x504:
        if (o->indirectSym) {
            LiPrintBeSym(o->indirectSym);
            MdPrintOffset(o->field_38, n);
        } else {
            if (!(o->operandFlags & 0x1c00))
                tls_190.column += LiPrint(g_1003f184);
            Tuple *value = o->src;
            if (!value)
                tls_190.column += LiPrint(g_1003f1c4, o->field_38);
            else
                tls_190.column += LiPrint(g_1003a660, value->field_28, value->field_2c);
        }
        break;
    case 0x4fd:
        if (o->kind != 2)
            printOffsetPrefix();
        LiPrintBeSym(o->sym);
        MdPrintOffset(o->sym->offset - o->sym->base->offset, n);
        break;
    case 0x502:
        printOffsetPrefix();
        if (o->indirectSym)
            LiPrintBeSym(o->indirectSym);
        else
            tls_190.column += LiPrint(g_100188ec);
        MdPrintOffset(o->field_38, n);
        break;
    case 0x505:
        if (((tagSYMBOL *)o->sym)->kind == 4 && t->kind != 0xe && t->kind != 0x11)
            printOffsetPrefix();
        // Fall through to the common front-end name.
    case 0x506:
        LiPrintFeSym((tagSYMBOL *)o->sym);
        break;
    case 0x4ff:
    case 0x501: {
        LiPrintBeSym(o->indirectSym);
        column = &tls_190.column;
        *column += LiPrint(g_1002bb38);
        if (o->opcode == 0x4ff) {
            *column += LiPrint(g_10028320, RegName[o->src->reg->base->reg]);
            *column += LiPrint(g_1003f190, RegName[indexNumber(o->dst)]);
        } else {
            *column += LiPrint(g_10028320, RegName[indexNumber(o->dst)]);
        }
        printScale(o, *column);
        finishAddress(o, o->field_38, n, *column);
        break;
    }
    case 0x4fe: {
        LiPrintBeSym(o->indirectSym);
        column = &tls_190.column;
        *column += LiPrint(g_1003f194, RegName[o->src->reg->base->reg]);
        finishAddress(o, o->field_38, n, *column);
        break;
    }
    case 0x500: {
        long offset;
        tagSYM *base = get_local_base_reg(o, &offset);
        LiPrintBeSym(o->indirectSym);
        column = &tls_190.column;
        *column += LiPrint(g_1002bb38);
        *column += LiPrint(g_10028320, RegName[base->reg]);
        long displacement = offset - o->indirectSym->offset;
        *column += LiPrint(g_1003f190, RegName[indexNumber(o->dst)]);
        printScale(o, *column);
        finishAddress(o, displacement, n, *column);
        break;
    }
    case 0x4fc: {
        long offset;
        tagSYM *base = get_local_base_reg(o, &offset);
        LiPrintBeSym(o->sym);
        tls_190.column += LiPrint(g_1002bb38);
        tls_190.column += LiPrint(g_10028320, RegName[base->reg]);
        MdPrintOffset(offset - o->sym->base->offset, n);
        tls_190.column += LiPrint(g_1002bb3c);
        break;
    }
    case 0x508:
        if (o->field_38)
            tls_190.column += LiPrint(g_1003f198, o->field_38);
        else
            tls_190.column += LiPrint(g_100188ec);
        break;
    default:
        // Only operand opcodes have entries in the dispatch table.
        __assume(0);
    }
}
