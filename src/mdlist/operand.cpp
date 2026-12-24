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
// The compiler's state of one thread, as far as the listing uses it.
struct ListState {
    char field_0[0x9898];
    int column;
    char field_989c[0x113ec - 0x989c];
    RegisterInfo *registers;
};
struct ThreadBlock {
    char field_0[8];
    ListState state;
};
extern __declspec(thread) ThreadBlock tls_0;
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
void MdPrintOffset(long, int);
tagSYM *MscGetCorrespondingXMMRegister(tagSYM *, int);
tagSYM *get_local_base_reg(Tuple *, long *);

static __forceinline bool shortVector(const TupleType &type)
{
    unsigned base = type.BaseType();
    return (base == 12 && ((unsigned short)type.bits & 0xfff) <= 16) ||
           (base == 13 && ((unsigned short)type.bits & 0xfff) <= 16) ||
           (base == 14 && ((unsigned short)type.bits & 0xfff) <= 16);
}

static __forceinline void printOffsetPrefix()
{
    tls_0.state.column += LiPrint(g_1003f188);
    if (Msdos.value)
        tls_0.state.column += LiPrint(g_10028680);
}

static __forceinline unsigned indexNumber(Tuple *index)
{
    tagSYM *reg = index->reg;
    const TupleType &type = index->type;
    if (TupleType::EquivType(type, g_103e7370) ||
        TupleType::EquivType(type, g_103e736c) ||
        TupleType::EquivType(type, g_103e7368) || shortVector(type))
        return reg->reg;
    return reg->base->reg;
}

static __forceinline void printScale(Tuple *o, int &column)
{
    unsigned shift = o->operandFlags & 15;
    if (shift > 0)
        column += LiPrint(g_1002d63c, 1 << shift);
}

// @ 0x10252030 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,43,44,45,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,91,92,93,94,95,96; frame align pad+callee; reg _value$1 ecx; conv ?MdPrintOffset@@YIXJH@Z dead=1; slot _type$1$3670 -4; slot _type$1$3662 -4; slot _type$1$3659 -4; slot _reg$1$3672 8; slot _reg$1$3663 8; slot _reg$1$3657 8
void __fastcall MdPrintOperand(Tuple *t, Tuple *o, int n)
{
    int *column;
    long place;
    tagSYM *sym;
    MdPrintPrefix(t, o, n);
    switch (o->opcode) {
    case 0x4fb: {
        tagSYM *reg = o->reg;
        unsigned number = reg->reg;
        if (tls_0.state.registers[number].type.BaseType() == 5 ||
            (tls_0.state.registers[number].type.BaseType() == 12 && ((unsigned short)tls_0.state.registers[number].type.bits & 0xfff) <= 16) ||
            (tls_0.state.registers[number].type.BaseType() == 13 && ((unsigned short)tls_0.state.registers[number].type.bits & 0xfff) <= 16) ||
            (tls_0.state.registers[number].type.BaseType() == 14 && ((unsigned short)tls_0.state.registers[number].type.bits & 0xfff) <= 16))
            number = MscGetCorrespondingXMMRegister(reg, 0)->reg;
        tls_0.state.column += LiPrint(RegName[number]);
        return;
    }
    case 0x4f7:
        if (((unsigned short)o->type.bits & 0xfff) == 8 && t->opcode == 0x13b &&
            t->dst->opcode == 0x4fb && t->src == o)
            tls_0.state.column += LiPrint(g_1003a660, o->field_28, o->field_2c);
        else
            tls_0.state.column += LiPrint(g_1003f1c4, o->field_28);
        return;
    case 0x504:
        if (o->indirectSym) {
            LiPrintBeSym(o->indirectSym);
            MdPrintOffset(o->field_38, n);
        } else {
            if (!(o->operandFlags & 0x1c00))
                tls_0.state.column += LiPrint(g_1003f184);
            Tuple *value = o->src;
            if (!value)
                tls_0.state.column += LiPrint(g_1003f1c4, o->field_38);
            else
                tls_0.state.column += LiPrint(g_1003a660, value->field_28, value->field_2c);
        }
        return;
    case 0x4fd:
        if (o->kind != 2)
            printOffsetPrefix();
        LiPrintBeSym(o->sym);
        MdPrintOffset(o->sym->offset - o->sym->base->offset, n);
        return;
    case 0x502:
        printOffsetPrefix();
        if (o->indirectSym)
            LiPrintBeSym(o->indirectSym);
        else
            tls_0.state.column += LiPrint(g_100188ec);
        MdPrintOffset(o->field_38, n);
        return;
    case 0x505:
        if (((tagSYMBOL *)o->sym)->kind == 4 && t->kind != 0xe && t->kind != 0x11)
            printOffsetPrefix();
        // Fall through to the common front-end name.
    case 0x506:
        LiPrintFeSym((tagSYMBOL *)o->sym);
        return;
    case 0x4fe: {
        LiPrintBeSym(o->indirectSym);
        column = &tls_0.state.column;
        *column += LiPrint(g_1003f194, RegName[o->src->reg->base->reg]);
        place = o->field_38;
        break;
    }
    case 0x4ff:
    case 0x501: {
        LiPrintBeSym(o->indirectSym);
        column = &tls_0.state.column;
        *column += LiPrint(g_1002bb38);
        if (o->opcode == 0x4ff) {
            *column += LiPrint(g_10028320, RegName[o->src->reg->base->reg]);
            *column += LiPrint(g_1003f190, RegName[indexNumber(o->dst)]);
        } else {
            *column += LiPrint(g_10028320, RegName[indexNumber(o->dst)]);
        }
        printScale(o, *column);
        place = o->field_38;
        break;
    }
    case 0x500: {
        {
            // Gone before the index is printed: its stack slot is used again there.
            long offset;
            tagSYM *base = get_local_base_reg(o, &offset);
            LiPrintBeSym(o->indirectSym);
            column = &tls_0.state.column;
            *column += LiPrint(g_1002bb38);
            *column += LiPrint(g_10028320, RegName[base->reg]);
            place = offset - o->indirectSym->offset;
        }
        *column += LiPrint(g_1003f190, RegName[indexNumber(o->dst)]);
        printScale(o, *column);
        break;
    }
    case 0x4fc: {
        long offset;
        tagSYM *base = get_local_base_reg(o, &offset);
        LiPrintBeSym(o->sym);
        tls_0.state.column += LiPrint(g_1002bb38);
        tls_0.state.column += LiPrint(g_10028320, RegName[base->reg]);
        MdPrintOffset(offset - o->sym->base->offset, n);
        tls_0.state.column += LiPrint(g_1002bb3c);
        return;
    }
    case 0x508:
        if (o->field_38)
            tls_0.state.column += LiPrint(g_1003f198, o->field_38);
        else
            tls_0.state.column += LiPrint(g_100188ec);
        return;
    default:
        // Only operand opcodes have entries in the dispatch table.
        __assume(0);
    }
    sym = o->indirectSym;
    if (sym)
        place += sym->offset - sym->base->offset;
    MdPrintOffset(place, n);
    // Through the thread variable, not `column`: the three cases then form its address with lea, as the original does.
    tls_0.state.column += LiPrint(g_1002bb3c);
}
