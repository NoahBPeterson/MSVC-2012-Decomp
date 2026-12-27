// Starts a try region at a tuple and makes it the current region.
#include "context.h"
struct tagSYM;
struct tagBLOCK;
struct tagREGION;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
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
    union { TupleType type; Tuple *branch; };
    union { int field_14; Tuple *lastRef; };
    Tuple *prev;
    union { tagBLOCK *block; tagREGION *region; Tuple *instr; };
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
};
enum REGIONKIND { REGION_TRY = 3 };
struct tagTRYINFO {
    int field_0;
    int field_4;
};
struct tagREGION {
    char field_0[0x20];
    tagTRYINFO *info;
    int tryKind;
};
tagREGION *RgnMakeRegion(REGIONKIND, Tuple *, int, tagREGION *);
// @ 0x101a7c60 forced 0,2,6,7,3,4,1,5; frame align pad
void RgnCreateAndPushTry(int number, Tuple *t)
{
    tlsContext.region = RgnMakeRegion(REGION_TRY, t, number, tlsContext.region);
    if (!tlsContext.tls_113f8)
        tlsContext.tls_113f8 = tlsContext.region;
    if (t->opcode == 0x56d) {
        tlsContext.region->info = (tagTRYINFO *)t->field_3c;
        if (((tagTRYINFO *)t->field_3c)->field_4 == 1)
            tlsContext.region->tryKind = 1;
        else
            tlsContext.region->tryKind = 0;
    } else {
        tlsContext.region->tryKind = 2;
    }
}
