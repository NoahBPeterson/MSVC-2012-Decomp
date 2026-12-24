// build: ltcg
// Visit the saves that generate this block's live register set. A save
// opens a child region starting at the instruction's function location.
#include "tuple.h"

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first, *last;
    long generated, killed, liveIn, liveOut;
};
struct tagFUNC {
    char field_0[0xac];
    long savedRegs;
};
struct tagFUNCLOC {
    Tuple *tuple;
    int offset;
    char field_8[0xc];
};
struct tagWRAPRGN {
    char field_0[0x1c];
    tagFUNCLOC *start, *end;
    long saved, mask;
    unsigned char field_2c, prologSize;
};
struct tagSYM {
    char field_0[0x20];
    unsigned number;
};
struct RegisterEntry {
    char field_0[0x2c];
    unsigned index;
    char field_30[0x34];
};
struct ThreadState { // starts at 0x40 in the link
    char field_40[0x113f4 - 0x40];
    RegisterEntry *registers;
};
extern __declspec(thread) ThreadState tls_40;
tagSYM *MscGetCorrespondingXMMRegister(tagSYM *, int);
tagFUNCLOC *UWGetFuncLoc(Tuple *);
tagWRAPRGN *UWCreateNewWrapRegion(tagWRAPRGN *, tagFUNCLOC *, long, int);
int UWInsertUnwindOpcode(tagFUNC *, Tuple *, tagWRAPRGN *, int, int);

static __forceinline unsigned Bank(unsigned number) { if (number > 16) return 16; return 0; }
static __forceinline unsigned RegisterBit(unsigned number)
{
    return 1u << (tls_40.registers[number].index + Bank(number));
}

// @ 0x10198670 forced 0,1,2,3,5,6,7,8,4
tagWRAPRGN *UWShrinkWrapSave(tagFUNC *func, tagBLOCK *block, tagWRAPRGN *region)
{
    long remaining = block->generated;
    long live = block->liveIn;
    Tuple *t = block->first;
    do {
        t = Tuple::FindNextOpcodeBB(t, 0x7e, 0x141);
        if (t->src->kind != KIND_REG)
            continue;
        tagSYM *reg = MscGetCorrespondingXMMRegister(t->src->reg, 0);
        unsigned number = reg->number;
        if (!(func->savedRegs & RegisterBit(number)))
            continue;
        remaining &= ~RegisterBit(number);
        tagFUNCLOC *loc = UWGetFuncLoc(t);
        if (region->start == loc)
            region->start = 0;
        else
            region->end = loc - 1;
        live |= RegisterBit(number);
        region = UWCreateNewWrapRegion(region, loc, live, 0);
        region->saved |= RegisterBit(number);
        Tuple *save = loc->tuple;
        int size = UWGetFuncLoc(save)->offset + (unsigned char)save->field_24 - loc->offset;
        UWInsertUnwindOpcode(func, t, region, size, 0);
        region->prologSize = (unsigned char)size;
    } while (remaining);
    return region;
}

// The body of tuple.obj's function: it reads neither opcode argument.
Tuple *Tuple::FindNextOpcodeBB(Tuple *t, unsigned long, unsigned long)
{
    for (t = t->next; t; t = t->next) {
        if (t->opcode == 0x7e || t->opcode == 0x141)
            return t;
        if (t->kind == KIND_BLOCK)
            break;
    }
    return 0;
}
