// build: /GS
// Hot patching: the first instruction of a function must be at least two bytes long.
#include "tuple.h"
#include "context.h"

struct DATABUF;
int decode(tagFUNC *func, Tuple *t, char *buf, long, int, tagSYMBOL *, DATABUF *);
unsigned long MapOpcode(unsigned long opcode);

extern TupleType g_103fa824;        // the type of an instruction without a value

struct BlockInfo {
    BlockInfo *next;                // +0x00
    char field_4[0x1c - 4];
    Tuple *first;                   // +0x1c
};
struct FuncInfo {
    char field_0[8];
    BlockInfo *blocks;              // +0x08
};

// The test as a call of its own keeps the loop's condition in one place, as the original has it.
static __forceinline int IsValid(Tuple *t)
{
    if (!t)
        return 0;
    return 1;
}

static __forceinline Tuple *FirstLabelOrInstr(Tuple *t)
{
    while (IsValid(t) && !(t->flags & TUPLE_IS_INSTR || t->kind == KIND_LABEL))
        t = t->next;
    return t;
}

// @ 0x1011a7f0 forced 0,1,3,4,5,2~,6,7,8,15,9,10,14/11,12,13; reg t260 edx
void MdmEnsureFuncHotPatchable(tagFUNC *func)
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    if (state->managed)
        return;
    Tuple *t = FirstLabelOrInstr(((FuncInfo *)func)->blocks->next->first);
    if (!t)
        return;
    if (t->kind != KIND_LABEL) {
        char code[0x48];            // the decode writes past its first four bytes, as in csize
        unsigned long opcode = t->opcode;
        int size = decode(func, t, code + 4, 0, 0, 0, 0);
        t->opcode = MapOpcode(opcode);
        if (size != 1)
            return;
        switch ((unsigned long)t->opcode) {
        case 0x81: case 0x82:
        case 0x1fd: case 0x1fe:
        case 0x212:
            return;
        }
    }
    Tuple::MakeInstr(0x16a, g_103fa824, Tuple::InsertBefore, t);
}
