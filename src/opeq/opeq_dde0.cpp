// Looks at every assignment and unary copy of a function for operator-assignment rewrites.
#include "context.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    unsigned short line;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
};
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    union { tagSYMLINK *owner; tagSYM *first; };
    tagSYM *next;
    int field_14;
    Tuple *def;
    int field_1c;
    int number;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    int field_38;
    Tuple *last;
};
#include "accessors.h"
CHECKED_READ(line)
// Whether the leaf is a register whose only definition is known.
static __forceinline bool IsSdu(Tuple *leaf)
{
    return leaf->kind == 1 && leaf->reg && leaf->sym->kind == 3 && leaf->sym->def;
}
struct deep_search_info {
    Tuple *instr;
    Tuple *leaf;
    Tuple *found;
    Tuple *foundLeaf;
    int negated;
    int opcode;
};
struct tagREGIONLIST {
    char field_0[0x1c];
    Tuple *first;
};
struct tagFUNC {
    char field_0[8];
    tagREGIONLIST **body;
    char field_c[0x3c];
    int lineBase;
};
void opeq_tuple(Tuple *t, deep_search_info *info);
// @ 0x1004dde0 forced 0,1,2,3,4,5,11,12,6,7,8,10,9~; frame align on; reg _func$1 edi
void Opeq(tagFUNC *func)
{
    deep_search_info info;
    for (Tuple *t = (*func->body)->first, *next; t; t = next) {
        next = t->next;
        tlsContext.line = t->line;
        if (Read_line(t))
            tlsContext.sourceLine = Read_line(t) + func->lineBase;
        if ((t->opcode == 0x510 || t->opcode == 0x511) && !IsSdu(t->dst))
            opeq_tuple(t, &info);
    }
}
