// build: /Ob1
#include "unwind.h"
#include "context.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// @ 0x10115b60 exact
tagSEGDSCR *UWGetSegDesc(int segment)
{
    return &tlsContext.tls_119f8[segment];
}

// @ 0x10117050 forced 0,2,3,1
int UWIsSepSeg(tagSEGDSCR *segment)
{
    if (segment->symbol == *segment->primary)
        return 0;
    return (unsigned char)~segment->symbol->flags >> 7;
}

// @ 0x10116480 forced 0,2,3,1
tagFUNCLOC *UWGetFuncLoc(Tuple *t)
{
    int index = t->field_2c;
    if (index == -1)
        return 0;
    return &tlsContext.tls_119f0[index];
}

// @ 0x101985f0 forced reg t ecx
Tuple *UWGetNextNormalTuple(Tuple *t)
{
    t = Tuple::FindNextInstr(t);
    if (t && t->opcode == 0x54e)
        return Tuple::FindNextInstr(t);
    return t;
}

// @ 0x10198630 forced 0,1,2,3,5,6,4; reg t ecx
tagFUNCLOC *UWGetTerminatingFuncLoc(Tuple *t)
{
    if (!(t->flags & TUPLE_IS_INSTR))
        t = Tuple::FindPrevInstr(t);
    for (;;) {
        if (t->opcode != 0x54e && (t->opcode != 0x16a || !t->field_2c)) {
            unsigned char kind = t->kind;
            _ReadWriteBarrier(); // Keep the kind load in al.
            if (kind != 0xe)
                break;
        }
        t = Tuple::FindPrevInstr(t);
    }
    return UWGetFuncLoc(t);
}

struct RegisterEntry {
    char field_0[0x2c];
    unsigned encoding;
    char field_30[0x34];
};

// @ 0x10198520 exact
tagUWLIST *UWGetSaveItem(unsigned long reg)
{
    unsigned index = reg > 16 ? 16 : 0;
    __assume(index <= 16); // Keep the bank selection ahead of the encoding lookup.
    index += ((RegisterEntry *&)tlsContext.registers)[reg].encoding;
    return ((tagUWLIST *)tlsContext.unwindLists) + index;
}
