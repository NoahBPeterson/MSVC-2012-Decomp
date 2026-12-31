// Machine operands in an assembly listing.
#include "tuple.h"
#include "context.h"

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
extern const TupleType g_103e7370;
extern const TupleType g_103e736c;
extern const TupleType g_103e7368;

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
    tlsContext.column += LiPrint("OFFSET ");
    if (Msdos.value)
        tlsContext.column += LiPrint("FLAT:");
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
        column += LiPrint("*%d", 1 << shift);
}

// @ 0x10252030 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,43,44,45,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,91,92,93,94,95,96; frame align pad+callee; reg _value$1 ecx; conv ?MdPrintOffset@@YIXJH@Z dead=1; slot _type$1$5139 -4; slot _type$1$5131 -4; slot _type$1$5128 -4; slot _reg$1$5141 8; slot _reg$1$5132 8; slot _reg$1$5126 8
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
        if (((RegisterInfo * &)tlsContext.registers)[number].type.BaseType() == 5 ||
            (((RegisterInfo * &)tlsContext.registers)[number].type.BaseType() == 12 && ((unsigned short)((RegisterInfo * &)tlsContext.registers)[number].type.bits & 0xfff) <= 16) ||
            (((RegisterInfo * &)tlsContext.registers)[number].type.BaseType() == 13 && ((unsigned short)((RegisterInfo * &)tlsContext.registers)[number].type.bits & 0xfff) <= 16) ||
            (((RegisterInfo * &)tlsContext.registers)[number].type.BaseType() == 14 && ((unsigned short)((RegisterInfo * &)tlsContext.registers)[number].type.bits & 0xfff) <= 16))
            number = MscGetCorrespondingXMMRegister(reg, 0)->reg;
        tlsContext.column += LiPrint(RegName[number]);
        return;
    }
    case 0x4f7:
        if (((unsigned short)o->type.bits & 0xfff) == 8 && t->opcode == 0x13b &&
            t->dst->opcode == 0x4fb && t->src == o)
            tlsContext.column += LiPrint("%I64d", o->field_28, o->field_2c);
        else
            tlsContext.column += LiPrint("%ld", o->field_28);
        return;
    case 0x504:
        if (o->indirectSym) {
            LiPrintBeSym(o->indirectSym);
            MdPrintOffset(o->field_38, n);
        } else {
            if (!(o->operandFlags & 0x1c00))
                tlsContext.column += LiPrint("ds:");
            Tuple *value = o->src;
            if (!value)
                tlsContext.column += LiPrint("%ld", o->field_38);
            else
                tlsContext.column += LiPrint("%I64d", value->field_28, value->field_2c);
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
            tlsContext.column += LiPrint("$");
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
        column = &tlsContext.column;
        *column += LiPrint("[%s", RegName[o->src->reg->base->reg]);
        place = o->field_38;
        break;
    }
    case 0x4ff:
    case 0x501: {
        LiPrintBeSym(o->indirectSym);
        column = &tlsContext.column;
        *column += LiPrint("[");
        if (o->opcode == 0x4ff) {
            *column += LiPrint("%s", RegName[o->src->reg->base->reg]);
            *column += LiPrint("+%s", RegName[indexNumber(o->dst)]);
        } else {
            *column += LiPrint("%s", RegName[indexNumber(o->dst)]);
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
            column = &tlsContext.column;
            *column += LiPrint("[");
            *column += LiPrint("%s", RegName[base->reg]);
            place = offset - o->indirectSym->offset;
        }
        *column += LiPrint("+%s", RegName[indexNumber(o->dst)]);
        printScale(o, *column);
        break;
    }
    case 0x4fc: {
        long offset;
        tagSYM *base = get_local_base_reg(o, &offset);
        LiPrintBeSym(o->sym);
        tlsContext.column += LiPrint("[");
        tlsContext.column += LiPrint("%s", RegName[base->reg]);
        MdPrintOffset(offset - o->sym->base->offset, n);
        tlsContext.column += LiPrint("]");
        return;
    }
    case 0x508:
        if (o->field_38)
            tlsContext.column += LiPrint("$+%d", o->field_38);
        else
            tlsContext.column += LiPrint("$");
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
    tlsContext.column += LiPrint("]");
}
