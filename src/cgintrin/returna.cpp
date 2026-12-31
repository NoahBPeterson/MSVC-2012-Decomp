// Lowering of _ReturnAddress intrinsic (cgintrin.obj).
#include "tuple.h"
#include "context.h"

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


int __fastcall iltype(TupleType type);
tagSYMBOL *__fastcall newname(unsigned int il, long len, unsigned short flags, tagMEMPOOL pool, int a, unsigned long b);
tagSYM *__fastcall SymMakeUserVar(tagSYMBOL *sym);
tagSYM *__fastcall SSGetBESym(tagSYMBOL *sym);
void __fastcall ItfAddPasForTmpVar(tagSYM *sym);

// @ 0x1024eb10 exact
Tuple *__fastcall CgiReturnA(Tuple *instr)
{
    if (!(tlsContext.func->flags_e8 & 0x40)) {
        unsigned short size = (unsigned short)(instr->type.bits & 0xfff);
        tlsContext.argSave = newname(iltype(instr->type), size, 3, MEMPOOL_0, 1, 0);
        tlsContext.argSave->name = "__$ReturnAddr";
        tlsContext.argSave->field_18 = 0;
        tagSYM *be = SymMakeUserVar(tlsContext.argSave);
        be->flags_a |= 4;
        be->flags_9 |= 0x20;
        ItfAddPasForTmpVar(be);
        tlsContext.func->flags_e8 |= 0x40;
    }
    Tuple *src;
    unsigned short num = instr->intrinNum;
    if (num == 0xe5) {
        src = Tuple::MakeUserVar(tlsContext.argSave);
        src->flags_1c |= 0x100;
    } else {
        src = Tuple::MakeDataAddr(0x4fc, SSGetBESym(tlsContext.argSave));
    }
    return Tuple::Volatilize(Tuple::MakeUnary(0x13b, instr->type, instr->dst, src, Tuple::InsertBefore, instr), 1);
}
