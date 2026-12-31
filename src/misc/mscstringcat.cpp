// Expands a string append intrinsic: one loop looks for the end of the first string, a second one copies the other string there.
#include "tuple.h"
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
#pragma pack(push, 1)
struct tagSYMLINK {
    char field_0[0x10];
    int field_10;
};
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;             // 0x08
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    tagSYMLINK *owner;              // 0x0c
    int field_10;
    int field_14;
    Tuple *def;                     // 0x18
    int field_1c;
    int number;                     // 0x20
    char field_24[0x13];
    tagSYMBOL *symbol;              // 0x37
    char field_3b[9];
    unsigned char flags_44;         // 0x44
};
#pragma pack(pop)
// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
struct tagFUNC;
unsigned long MapOpcode(unsigned long opcode);
tagSYMBOL *funcnewlabel(tagFUNC *func);
extern TupleType g_103e8174, g_103e8178;
// @ 0x101d6440 forced conv ?Free@Tuple@@SIXPAV1@@Z dead=0; frame align pad; reg t707 eax
Tuple *MscStringCat(tagFUNC *func, Tuple *t)
{
    TupleType charType;
    int unit;
    unsigned short number = t->intrinNum;
    if (number != 0xa6) {
        charType = g_103e8174;
        unit = 2;
    } else {
        charType = g_103e8178;
        unit = 1;
    }
    Tuple *def = t->src->sym->def;
    def->opcode = MapOpcode(0x510);
    Tuple::ChangeSDSUtoSDMU(def);
    Tuple *string = def->dst;
    Tuple *first = def->src;
    if ((In(first->kind, 6) && first->sym->def) || first->kind != 2)
        first = 0;
    def = t->src->next->sym->def;
    def->opcode = MapOpcode(0x510);
    Tuple::ChangeSDSUtoSDMU(def);
    Tuple *source = def->dst;
    TupleType pointerType = string->type;
    Tuple *one = Tuple::MakeIntConst(pointerType, unit);
    Tuple *dst = t->dst;
    if (In(dst->kind, 6) && dst->sym->def)
        Tuple::ChangeSDSUtoSDMU(t);
    Tuple::UnlinkDst(t, dst);
    Tuple *zero = Tuple::MakeIntConst(charType, 0);
    Tuple *before;
    if (!first)
        before = Tuple::MakeUnary(0x510, pointerType, dst, string, Tuple::InsertBefore, t);
    else
        before = t->prev;
    Tuple *scan = Tuple::MakeLabel(funcnewlabel(func));
    Tuple::InsertAfter(before, scan);
    Tuple *character = Tuple::MakeIndir(0x4fe, charType, 0, 0, string, 0, 0, 1);
    Tuple *compare = Tuple::MakeTmpCompare(0x53d, charType, character, zero, Tuple::InsertAfter, scan);
    Tuple *copy = Tuple::MakeLabel(funcnewlabel(func));
    Tuple *last = Tuple::MakeBranch(0x546, 1, copy, compare->dst, compare, Tuple::InsertAfter, compare);
    last = Tuple::MakeBinary(0x52c, pointerType, string, string, one, Tuple::InsertAfter, last);
    last = Tuple::MakeBranch(0x547, 0, scan, 0, 0, Tuple::InsertAfter, last);
    Tuple::InsertAfter(last, copy);
    character = Tuple::MakeIndir(0x4fe, charType, 0, 0, source, 0, 0, 1);
    Tuple *value = Tuple::MakeTmpVar(charType);
    last = Tuple::MakeUnary(0x510, charType, value, character, Tuple::InsertAfter, copy);
    character = Tuple::MakeIndir(0x4fe, charType, 0, 0, string, 0, 0, 1);
    last = Tuple::MakeUnary(0x510, charType, character, last->dst, Tuple::InsertAfter, last);
    compare = Tuple::MakeTmpCompare(0x53d, charType, value, zero, Tuple::InsertAfter, last);
    Tuple *end = Tuple::MakeLabel(funcnewlabel(func));
    last = Tuple::MakeBranch(0x546, 1, end, compare->dst, compare, Tuple::InsertAfter, compare);
    last = Tuple::MakeBinary(0x52c, pointerType, string, string, one, Tuple::InsertAfter, last);
    last = Tuple::MakeBinary(0x52c, pointerType, source, source, one, Tuple::InsertAfter, last);
    last = Tuple::MakeBranch(0x547, 0, copy, 0, 0, Tuple::InsertAfter, last);
    Tuple::InsertAfter(last, end);
    if (first)
        end = Tuple::MakeUnary(0x510, pointerType, dst, first, Tuple::InsertBefore, t);
    Tuple::Unlink(t);
    Tuple::Free(t);
    return end;
}
