// Gives the address of a local variable of the method being read, by number.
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
    union { Tuple *prev; unsigned long token; };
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
    static Tuple *MakeUserAddr(tagSYMBOL *);
};
struct tagMOD { int field_0; const char *name; };
struct MSILSIG { int field_0; const char *name; char field_8[0x5a]; short nargs; };
struct tagFUNC {
    MSILSIG *sig;
    char field_4[0xcc];
    unsigned nlocals;
    tagSYMBOL **locals;
    tagSYMBOL **args;
};
__declspec(noreturn) void __cdecl fatal_sz(int, ...);
// @ 0x101fd9e0 forced 0,2,3,4,1,5
Tuple *MSILGetLocSym(unsigned index)
{
    if (tlsContext.noConsts)
        return 0;
    tagFUNC *func = tlsContext.tls_dcd0;
    if (func->nlocals <= index)
        fatal_sz(0x160, func->sig->name, tlsContext.module->name);
    return Tuple::MakeUserAddr(func->locals[index]);
}
