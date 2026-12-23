// Encodes the shape of the inlinee as one bit per branch arc, or decodes it back into the list of remainder entries.
#include "tuple.h"
struct tagBV { int field_0; unsigned char pool; };
struct tagARC { tagARC *nextOut; tagARC *nextIn; tagBLOCK *source; tagBLOCK *sink; };
struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    tagARC *incoming;
    tagARC *outgoing;
    int field_10, field_14;
    unsigned flags;
    Tuple *marker;
    Tuple *last;
    int field_24, field_28;
    tagBV *field_2c, *field_30, *field_34;
    int field_38;
    tagBV *field_3c, *field_40, *field_44, *field_48;
    char field_4c[0x50];
    tagBV *field_9c;
    char field_a0[8];
    tagBV *field_a8;
    char field_ac[0xc];
    int number;
    int field_bc;
    short field_c0;
};
struct tagFLOWGRAPH { tagBLOCK *first, *last; };
struct tagFUNC { tagSYMBOL *symbol; int field_4; tagFLOWGRAPH *graph; char field_c[0x3c]; int field_48; };
// A branch without a condition list whose opcode is a plain or extended goto.
static __forceinline bool IsCondBranchOp(unsigned op)
{
    if (op == 0x54d)
        return true;
    if (op <= 0x5bb)
        return false;
    if (op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af)
        return false;
    return true;
}
struct tagBLOCKLIST { tagBLOCK *block; tagBLOCKLIST *next; };
struct tagFUNCINFO { char field_0[0x40]; tagBV *shape; };
struct tagSYMBOL { char field_0[0x58]; tagFUNCINFO *info; };
class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);
char *getmem(unsigned, unsigned);
// @ 0x1017ff50 forced 0,3,4,10,23,24,1,2,11,12,13,14,15,21,22,18,19,20,16,17,25/5,6,7,8,9; frame align pad
void PtInlEncodeDecodeShape(tagFUNC *func, tagBLOCKLIST **list, unsigned long *count)
{
    unsigned long bit = 0;
    tagBV *shape = func->symbol->info->shape;
    for (tagBLOCK *block = func->graph->first; block; block = block->next) {
        int entry = block->flags & 1;
        Tuple *t = block->last->prev;
        if (!((t->kind == 0x11 && (t->field_3c || IsCondBranchOp(t->opcode))) || t->kind == 0x13) || (t->flags & 8))
            continue;
        for (tagARC *arc = block->outgoing; arc; arc = arc->nextOut, bit++) {
            tagBLOCK *sink = arc->sink;
            if (NoCodeGenPass.value) {
                if (entry && !(sink->flags & 1))
                    SbvSetBit(shape, bit);
            } else if (SbvTestBit(shape, bit)) {
                unsigned flags = sink->flags;
                if (!(flags & 2)) {
                    sink->flags = flags | 2;
                    (*count)++;
                    tagBLOCKLIST *e = (tagBLOCKLIST *)getmem(8, 0xc);
                    e->block = sink;
                    e->next = *list;
                    *list = e;
                }
            }
        }
    }
}
