// Gives each temporary of a function the type signature of the value that is first assigned to it.
#include "accessors.h"
#include "context.h"
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned Size() const { return bits & 0xfff; }
    unsigned Class() const { return bits >> 12 & 0x1f; }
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
    union { tagBLOCK *block; unsigned useFlags; };
    union { int line; unsigned short lineOffset; };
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
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;
    Tuple *last;
};
struct tagGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    struct tagGRAPH *graph;
    char field_c[0x3c];
    int firstLine;
    char field_4c[0x98];
    unsigned flags;
};
// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int InSigned(int kind, int kinds)
{
    int found = 1 << kind & kinds;
    __assume(found <= kinds);
    return found;
}
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
#pragma pack(push, 1)
struct tagCORSIG {
    unsigned size;
    unsigned char bytes[1];
};
#pragma pack(pop)

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
    char field_24[0x11];
    unsigned char field_35;
    char field_36[0x1f];
    tagCORSIG *signature;
};
#pragma pack(pop)
struct tagVAR {
    int field_0;
    tagSYMBOL *symbol;
};
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;
    unsigned char kind;
    unsigned char field_9;
    unsigned char visited;
    unsigned char field_b;
    tagVAR *owner;
    int field_10;
    int field_14;
    Tuple *def;
};
static __forceinline bool IsKind(Tuple *t, unsigned char kind)
{
    unsigned char copy = t->kind;
    __assume(copy <= 0x7f);
    return copy == kind;
}
void WvmClearVisitedSym(tagFUNC *);
void SymPromoteTmpvar(tagSYM *, int);
tagCORSIG *WvmGetTypeSigSrc(Tuple *);
CHECKED_READ(lineOffset)
// @ 0x100efc60 forced 0,5,26,27,28,1,2,3,4,6,25,7,8,9,10,11,12,13,14,15,16,20,29/17,18,19,21,22,23,24; frame align pad
void WvmTypeTmps(tagFUNC *func)
{
    WvmClearVisitedSym(func);
    for (Tuple *t = func->graph->first->first; t; t = t->next) {
        if (!(t->flags & 1))
            continue;
        tlsContext.line = Read_lineOffset(t);
        if (Read_lineOffset(t))
            tlsContext.sourceLine = Read_lineOffset(t) + func->firstLine;
        for (Tuple *dst = t->dst; dst; dst = dst->next) {
            if (!IsKind(dst, 2) || (In(dst->kind, 6) && dst->sym->def))
                continue;
            tagSYM *sym = dst->sym;
            tagSYMBOL *symbol = sym->owner->symbol;
            if (!(InSigned((signed char)dst->kind, 6) && sym->kind == 3) && !(symbol && symbol->field_35 == 0x26))
                continue;
            if (symbol && symbol->flags & 0x2000000 && !(sym->visited & 2))
                continue;
            if (sym->visited & 2 && symbol && (!(symbol->flags & 0x2000000) || symbol->signature))
                continue;
            tagCORSIG *signature = WvmGetTypeSigSrc(t);
            if (!signature)
                continue;
            if (!symbol) {
                SymPromoteTmpvar(sym, 0);
                symbol = sym->symbol;
            }
            symbol->flags |= 0x2000000;
            symbol->signature = signature;
            sym->visited |= 2;
        }
    }
    WvmClearVisitedSym(func);
}
