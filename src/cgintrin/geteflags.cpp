// Lowering of __readeflags / eflags helper (cgintrin.obj).
#include "context.h"
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &o) : bits(o.bits) {}
};

struct tagSYM {
    char pad_00[0x09];
    unsigned char flags_9;     // 0x09
    unsigned char flags_a;     // 0x0a
};

struct tagSYMBOL {
    int field_0;
    void *name;                // 0x04
    char pad_08[0x10];
    int field_18;              // 0x18
};

struct tagFUNC {
    char pad_00[0xe8];
    unsigned int flags_e8;     // 0xe8
};

enum tagMEMPOOL {
    MEMPOOL_0 = 0
};

class Tuple {
public:
    char pad_00[0x10];
    TupleType type;            // 0x10
    char pad_14[0x20];
    Tuple *dst;                // 0x34

    static void __fastcall InsertBefore(Tuple *a, Tuple *b);
    static Tuple *__fastcall MakeUserVar(tagSYMBOL *sym);
    static Tuple *__fastcall MakeUnary(unsigned long op, TupleType type, Tuple *dst, Tuple *src, void (__fastcall *fn)(Tuple *, Tuple *), Tuple *pos);
};

int __fastcall iltype(TupleType type);
tagSYMBOL *__fastcall newname(unsigned int il, long len, unsigned short flags, tagMEMPOOL pool, int a, unsigned long b);
tagSYM *__fastcall SymMakeUserVar(tagSYMBOL *sym);
void __fastcall ItfAddPasForTmpVar(tagSYM *sym);

// @ 0x1024a9f0 exact
Tuple *__fastcall CgiGetEflags(Tuple *instr)
{
    if (!(tlsContext.func->flags_e8 & 0x80)) {
        unsigned short size = (unsigned short)(instr->type.bits & 0xfff);
        tlsContext.tls_115b8 = newname(iltype(instr->type), size, 3, MEMPOOL_0, 1, 0);
        tlsContext.tls_115b8->name = "__$Eflags";
        tlsContext.tls_115b8->field_18 = 0;
        tagSYM *be = SymMakeUserVar(tlsContext.tls_115b8);
        be->flags_a |= 4;
        be->flags_9 |= 0x20;
        tagFUNC *fn = tlsContext.func;
        fn->flags_e8 |= 0x80;
        ItfAddPasForTmpVar(be);
    }
    tagSYMBOL *symbol = tlsContext.tls_115b8;
    __assume(symbol != 0);  // invented: with the value named, ecx is free for the function pointer above
    Tuple *src = Tuple::MakeUserVar(symbol);
    return Tuple::MakeUnary(0x13b, instr->type, instr->dst, src, Tuple::InsertBefore, instr);
}
