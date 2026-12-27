// Sorts a loop into the class that says how it may be unrolled.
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
struct tagBLOCK;
struct tagLOOP;
struct tagSYMLINK { char field_0[0x10]; int field_10; };
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    unsigned char bits9;
    unsigned char bitsA;
    unsigned char field_b;
    tagSYMLINK *owner;
    char field_10[8];
    Tuple *def;
    char field_1c[4];
    int number;
    char field_24[0x16];
    unsigned short flags;
    char field_3c[8];
    unsigned char bits44;
};
struct tagTUPLIST { Tuple *instr; char field_4[0x10]; tagTUPLIST *next; };
struct LURINFO {
    char field_0[0x10];
    int peeled;
    int unrolled;
    char field_18[0x20];
    Tuple *first;
    int field_3c;
    Tuple *limit;
    Tuple *step;
    Tuple *induction;
    Tuple *increment;
    char field_50[0xc];
    tagTUPLIST *modified;
};
struct tagBLOCK {
    tagBLOCK *next;
    char field_4[0x18];
    Tuple *first;
    Tuple *last;
    char field_24[0x88];
    tagLOOP *loop;
};
struct tagLOOP {
    tagLOOP *next;
    tagLOOP *inner;
    tagLOOP *outer;
    char field_c[8];
    tagBLOCK *head;
    tagBLOCK *tail;
    char field_1c[0x24];
    LURINFO *lur;
    tagTUPLIST *ivs;
    char field_48[4];
    int flags;
};
enum lurClassTag { LUR_NONE, LUR_DO, LUR_2, LUR_3, LUR_4, LUR_5, LUR_C = 0xc, LUR_D, LUR_E, LUR_F, LUR_14 = 0x14 };

enum LUR_ANALYSIS_RESULT { LUR_ANALYSIS_NONE };
int FgInArcCount(tagBLOCK *);
int LurCanonicalBottomTestedWithAnalysis(tagLOOP *, Tuple *, unsigned char, LUR_ANALYSIS_RESULT *);
Tuple *LurDeriveTestFromSsa(Tuple *);
int LurLinearTest(tagLOOP *, Tuple *, __int64 *);
void LurObtainSecondaryIvs(tagLOOP *);
void LurSecondaryIvPositions(tagLOOP *);
int LurMultipleExits(tagLOOP *);
int LurReductionsPresent(tagLOOP *);
int LurNothingToRename(tagLOOP *);
// @ 0x10088700 forced 0,2,4,5,6,7,8,9,10,11,12,14,15,19,16,18,1,17,13,3
lurClassTag LurClassifyLoop(tagLOOP *loop, __int64 *step)
{
    *step = 0;
    if (loop->flags & 1)
        return LUR_C;
    if (loop->flags & 4)
        return LUR_D;
    if (FgInArcCount(loop->head) == 2) {
        if (loop->flags & 2) {
            Tuple *branch = loop->tail->last->prev;
            LUR_ANALYSIS_RESULT result;
            if (LurCanonicalBottomTestedWithAnalysis(loop, branch, 1, &result)) {
                Tuple *test = LurDeriveTestFromSsa(branch);
                if (test && branch->prev == test && LurLinearTest(loop, test, step)) {
                    LurObtainSecondaryIvs(loop);
                    LurSecondaryIvPositions(loop);
                    if (!LurMultipleExits(loop) && tlsContext.tls_ef98 && LurReductionsPresent(loop))
                        return LUR_4;
                    return LUR_DO;
                }
            }
            LurObtainSecondaryIvs(loop);
            LurSecondaryIvPositions(loop);
            return LurNothingToRename(loop) ? LUR_5 : LUR_2;
        }
        return LUR_F;
    }
    return LUR_E;
}
