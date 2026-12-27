// Numbers the symbols of a function that may hold a pointer to a pointer, for the cross pointer analysis.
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
    int line;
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
    static Tuple *FindNext(Tuple *, unsigned char);
};
#include "accessors.h"
CHECKED_READ(info)
CHECKED_READ(kindBits)
static __forceinline int Bit(unsigned flags, int at)
{
    int found = flags >> at & 1;
    if (found)
        found = 1;
    return found;
}
class BottomUpInformation {
public:
    bool get_ipIsNoReturn();
};
struct TypeRec {
    int field_0;
    union { unsigned char kind; unsigned kindBits; };
    char field_8[8];
    union { TypeRec *inner; struct Pointer *pointer; int size; unsigned qualifiers; };
};
#pragma pack(push, 1)
struct Pointer {
    char field_0[9];
    struct { int field_0; TypeRec *target; } *pointee;
    int levels;
};
struct FuncInfo {
    char field_0[0x50];
    BottomUpInformation summary;
};
struct tagSYMBOL {
    char field_0[0x20];
    unsigned char flags;
    char field_21[0xf];
    TypeRec *type;
    unsigned char storage;
    char field_35[6];
    unsigned bits;
    char field_3f[0x19];
    FuncInfo *info;
};
#pragma pack(pop)
struct SymEntry {
    int field_0;
    tagSYMBOL *symbol;
    unsigned char kind;
    char field_9[3];
    SymEntry *first;
    SymEntry *next;
    char field_14[0x24];
    unsigned long number;
    char field_3c[0x28];
};
struct SymBlock {
    SymBlock *next;
    SymEntry *end;
    int field_8;
    SymEntry entries[1];
};
struct tagBESYMTAB {
    char field_0[0x10];
    SymBlock *blocks;
};
struct Use {
    char field_0[4];
    Use *next;
    char field_8[0x1c];
    SymEntry *sym;
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;
};
struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    tagBLOCK **blocks;
    char field_c[0xd8];
    unsigned flags;
};
namespace InterProceduralCrossPointer {
// @ 0x10135430 forced 0,1,3,4,5,6,7,9,10,11,37,38,39,8~,2/12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36
unsigned long MarkDoublePointers(tagFUNC *func)
{
    if (!(func->flags & 0x80000)) {
        tagSYMBOL *sym = func->symbol;
        if (sym->flags & 0x80)
            return 0;
        if (sym->storage == 4 && Bit(sym->bits, 15) && Read_info(sym)->summary.get_ipIsNoReturn())
            return 0;
    }
    TypeRec *type = func->symbol->type;
    if (!type || ((type->kindBits & 0xff) != 6 && (type->kindBits & 0xff) != 8))
        return 0;
    Pointer *pointer = type->pointer;
    if (pointer->levels != 1 || pointer->pointee->target->kind != 1 || pointer->pointee->target->size != 8)
        return 0;
    Tuple *t = Tuple::FindNext((*func->blocks)->first, 0x17);
    if (!t)
        return 0;
    CContext *state = &tlsContext;
    __assume(state != 0);
    unsigned long count = 0;
    for (SymBlock *b = state->symtab->blocks; b; b = b->next)
        for (SymEntry *e = b->entries; e < b->end; e++) {
            if (e->kind == 0x10 || e->first != e)
                continue;
            for (SymEntry *s = e; s; s = s->next)
                s->number = 0;
        }
    for (Use *u = (Use *)t->field_2c; u; u = u->next) {
        SymEntry *s = u->sym;
        tagSYMBOL *symbol = s->symbol;
        if (!symbol)
            continue;
        TypeRec *r = symbol->type;
        if (!r)
            continue;
        if (r->kind != 7)
            continue;
        TypeRec *target = r->inner;
        if (!target)
            continue;
        
        if ((target->kindBits & 0xff) == 7 || ((target->kindBits & 0xff) == 1 && (target->qualifiers & 0x700)))
            for (SymEntry *x = s->first; x; x = x->next)
                x->number = ++count;
    }
    return count;
}
}
