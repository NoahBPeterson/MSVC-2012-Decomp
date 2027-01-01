// Whether an operand's value comes from a load whose address is loaded or varies in the loop.
#include "loop.h"
#include "block.h"
#include "symbol.h"
#include "tuple.h"
struct tagPROBEINFO;
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
struct tagEDGE;
struct tagEDGE {
    int field_0;
    int field_4;
    tagBLOCK *block;
};
struct tagTUPLIST;
struct tagSEC;
static __forceinline bool IsKind(unsigned char kind, int wanted)
{
    unsigned char copy = kind;
    __assume(copy <= 0x7f);
    return copy == wanted;
}
extern const unsigned long RegAttrib[];
int LurInvariantTree(tagLOOP *loop, Tuple *t, int);
int LurIsInstrInLoop(tagLOOP *loop, Tuple *t);
// @ 0x100882d0 forced 0,1,2,3,4,5,22,25,26,23,24,28,29,6,7,8,9,10,11,27,12,13,15,19,20,21,14/16,17,18
int LurIsDoubleIndirLoad(tagLOOP *loop, Tuple *leaf)
{
    if ((1 << leaf->kind & 6) && leaf->sym->def) {
        Tuple *def = leaf->sym->def;
        switch (def->opcode) {
        case 0x510:
        case 0x514:
        case 0x52c:
        case 0x52e:
            for (Tuple *src = def->src; src; src = src->next)
                if (LurIsDoubleIndirLoad(loop, src))
                    return 1;
            break;
        case 0x512:
            if (def->src->kind == 6) {
                Tuple *base = def->src->src;
                int bit = 1 << base->kind;
                if ((bit & 6) && base->sym->def)
                    return !LurInvariantTree(loop, base, 0);
                if (!(bit & 6) && !(bit & 0x60))
                    return 1;
                if (base->kind == 1 && base->reg && base->reg->kind == 1 && (RegAttrib[base->reg->number_int] & 4))
                    return 1;
                Tuple *link = base->prev;
                if (!link)
                    return 1;
                int number = link->field_14 & 3;
                if (IsKind((unsigned char)number, 1))
                    return 0;
                return LurIsInstrInLoop(loop, link->prev);
            }
            break;
        }
    }
    return 0;
}

