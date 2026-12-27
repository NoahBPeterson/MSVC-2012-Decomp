// build: ltcg
// Adds the buffer checks that an intrinsic needs, unless it is known to be safe.
#include "context.h"
struct tagSYM;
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
};
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    union { tagSYMLINK *owner; tagSYM *first; };
    tagSYM *next;
    int field_14;
    Tuple *def;
    int field_1c;
    int number;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    int field_38;
    Tuple *last;
};
#include "accessors.h"
CHECKED_READ(module)
CHECKED_READ(src)
struct tagFUNC;
struct tagMOD { char field_0[0x398]; unsigned field_398_0 : 27; unsigned checks : 4; };
void InstrumentAlloca(tagFUNC *func, Tuple *t, Tuple **a, Tuple **b);
// The checking function that replaces an intrinsic.
__declspec(noinline) char *IntrinsicWrapperName(unsigned short number)
{
    switch (number) {
    case 0xa3:
        return "_guard__strset";
    case 0xa4:
        return "_guard_strcpy";
    case 0xa6:
        return "_guard_strcat";
    case 0xac:
        return "_guard_memcpy";
    case 0xad:
        return "_guard_memset";
    case 0x341:
        return "_guard_MovsB";
    case 0x342:
        return "_guard_MovsW";
    case 0x343:
        return "_guard_MovsD";
    case 0x344:
        return "_guard_MovsQ";
    case 0x34b:
        return "_guard__wcsset";
    case 0x34c:
        return "_guard_wcscpy";
    case 0x34e:
        return "_guard_wcscat";
    case 0x5de:
        return "_guard_StosB";
    case 0x5df:
        return "_guard_StosW";
    case 0x5e0:
        return "_guard_StosD";
    case 0x5e1:
        return "_guard_StosQ";
    }
    return 0;
}
void ReplaceIntrinsicWithCall(tagFUNC *func, Tuple *t);
void InsertWriteCheckBeforeIntrinsic(tagFUNC *func, Tuple *t);
int MEMIntrinsicIsSafe(tagFUNC *func, Tuple *t);
int BLKIntrinsicIsSafe(tagFUNC *func, Tuple *t);
Tuple *BreakIntrinsicSDSU(Tuple *t);
void InsertWriteCheck(tagFUNC *func, Tuple *t, Tuple *to, Tuple *size);
void InsertWriteCheckBeforeBLKIntrinsic(tagFUNC *func, Tuple *t);
// @ 0x101c3d20 forced conv ?MEMIntrinsicIsSafe@@YIHPAUtagFUNC@@PAVTuple@@@Z dead=0; conv ?BLKIntrinsicIsSafe@@YIHPAUtagFUNC@@PAVTuple@@@Z dead=0
void AnalyzeIntrinsic(tagFUNC *func, Tuple *t, Tuple **a, Tuple **b)
{
    if (t->intrinNum == 0xd8)
        InstrumentAlloca(func, t, a, b);
    else if (t->intrinNum == 0x97 || t->intrinNum == 0x96) {
        unsigned checks = tlsContext.module->checks;
        if ((checks == 1 || checks == 3 || checks == 5) && BLKIntrinsicIsSafe(func, t))
            return;
        InsertWriteCheckBeforeBLKIntrinsic(func, t);
    } else if (t->intrinNum == 0xad || t->intrinNum == 0xac) {
        if ((Read_module(&tlsContext)->checks == 1 || Read_module(&tlsContext)->checks == 3 || Read_module(&tlsContext)->checks == 5) && MEMIntrinsicIsSafe(func, t))
            return;
        BreakIntrinsicSDSU(t);
        Tuple *to = t->src->sym->def->src;
        __assume(to != 0);
        Tuple *size = t->src->next->next->sym->def->src;
        InsertWriteCheck(func, t, to, size);
    } else if (IntrinsicWrapperName(t->intrinNum))
        ReplaceIntrinsicWithCall(func, t);
    else
        InsertWriteCheckBeforeIntrinsic(func, t);
}
