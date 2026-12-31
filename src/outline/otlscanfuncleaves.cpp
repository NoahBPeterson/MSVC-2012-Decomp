// Marks in a function the kinds of variables its outlined code uses; returns whether there are any.
#include "tuple.h"
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
#pragma pack(push, 1)
struct tagSYMBOL { char field_0[0x28]; unsigned index; char field_2c[0xa]; unsigned char flags; };
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;                      // 0x04
    unsigned char kind;                     // 0x08
    unsigned char field_9[2];
    unsigned char field_b;
    tagSYM *owner;                          // 0x0c
    char field_10[0x10];
    int number;                             // 0x20
    unsigned size;                          // 0x24
    int offset;                             // 0x28
    int field_2c;
    unsigned char alignment;                // 0x30
    char field_31[7];
    unsigned char depth;                    // 0x38
    bool field_39;
    unsigned char field_3a;
    unsigned char field_3b;
    unsigned char field_3c;
    unsigned char field_3d;
    char field_3e[2];
    tagSYM *copy;                           // 0x40
    char field_44[0x20];
};
#pragma pack(pop)
// A block of symbols of a symbol table.
struct SymbolChunk { SymbolChunk *next; tagSYM *end; int field_8; tagSYM symbols[1]; };
struct tagBESYMTAB { char field_0[0x10]; SymbolChunk *chunks; };

struct tagFUNC { char field_0[0xe4]; int flags; int moreFlags; };
extern const TupleType g_103e8184;
extern const TupleType g_103e8188;
extern const TupleType g_103e818c;
// @ 0x101df450 exact
int OtlScanFuncLeaves(tagFUNC *func, Tuple *t)
{
    int result = 0;
    for (; t; t = t->next) {
        if (!(t->flags & 1))
            continue;
        switch (t->opcode) {
        case 0x555:
        case 0x58d:
            result |= OtlScanFuncLeaves(func, (Tuple *)t->field_3c);
            break;
        case 0x579:
            result |= OtlScanFuncLeaves(func, *(Tuple **)t->field_3c);
            break;
        case 0x556:
            result |= OtlScanFuncLeaves(func, *(Tuple **)(t->field_3c + 0x24));
            break;
        }
        int list = 0;
        for (Tuple *operand = t->src; operand || (!list++ && (operand = t->dst)); operand = operand->next) {
            const TupleType &type = operand->type;
            unsigned base = type.BaseType();
            if (base == 5) {
                func->flags |= 0x80;
                result = 1;
            } else if ((base == 0xc && type.size() <= 0x10) || (base == 0xd && type.size() <= 0x10) || (base == 0xe && type.size() <= 0x10)) {
                func->moreFlags |= 0x10;
                result = 1;
            } else if (TupleType::EquivType(type, g_103e8184) || TupleType::EquivType(type, g_103e8188) || TupleType::EquivType(type, g_103e818c)) {
                func->moreFlags |= 0x20;
                result = 1;
            }
            if (operand->kind == 2 || operand->kind == 3) {
                tagSYM *sym = operand->sym;
                if ((sym->field_b & 0x10) && (sym->kind == 3 || sym->kind == 4 || sym->kind == 5 || sym->kind == 6)
                    && (__int64)1 << (unsigned char)(sym->alignment - 1) > 0x10) {
                    func->moreFlags |= 8;
                    result = 1;
                }
            }
        }
    }
    return result;
}
