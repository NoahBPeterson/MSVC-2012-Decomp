// Emitting a switch as compares and branches, one case after the other.
// @ 0x10164fd0 forced 0,11,19,1,2,7,8,9,10,20,23,3,14,5,6,12,13,18,24,25,26,27,28,29,44,30,31,33,35,36,4/17,15,16,21,39,40,41,32,45,42,34,43,37,38,22; frame align on; conv ?MakeSwitch@Tuple@@SIPAV1@KVTupleType@@PAV1@11P6IX11@Z1@Z dead=4; speed off; copyprop L19#2 off; counts entry=1000 fill
#include "context.h"
struct tagPROBEINFO {
    int field_0;
    int kind;                       // +4
    int field_8[5];
    __int64 *counts;                // +1c
    int size;                       // +20
};

class TupleType {
public:
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline bool IsSigned() const { return (bits & 0x1f000) == 0x1000; }
    unsigned bits;
};

class Tuple {
public:
    typedef void (__fastcall *Insert)(Tuple *, Tuple *);
    void *vtable;
    Tuple *next;
    int opcode;
    int kindAndFlags;
    TupleType type;                 // +10
    int field_14[7];
    Tuple *src;                     // +30
    Tuple *dst;                     // +34
    int field_38[3];
    int field_44;
    int field_48, field_4c;
    unsigned char isSparse : 1;     // +50
    unsigned char noDefault : 1;

    static void InsertListAfter(Tuple *where, Tuple *list);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeTmpCompare(unsigned long op, TupleType type, Tuple *a, Tuple *b, Insert insert, Tuple *where);
    static Tuple *MakeBranch(unsigned long op, unsigned char cond, Tuple *target, Tuple *flags, Tuple *compare,
                             Insert insert, Tuple *where);
    static Tuple *MakeSwitch(unsigned long op, TupleType type, Tuple *src, Tuple *defaultLabel, Tuple *list,
                             Insert insert, Tuple *where);
};

struct casenode_st {
    casenode_st *next;
    casenode_st *prev;
    __int64 low;                    // +8
    __int64 high;                   // +10
    Tuple *label;                   // +18
    int field_1c;
    __int64 below;                  // +20: profile counts of the values below, of this case and of those above
    __int64 count;                  // +28
    __int64 above;                  // +30
    __int64 field_38;
};

#include "accessors.h"
CHECKED_READ(mode)
struct tagPOGOMODE { int mode; };

unsigned long __fastcall SwMdDoCmpAsSub(casenode_st *list, int count, TupleType type);
void __fastcall SmdSwitchSizeOpt(casenode_st *list, Tuple *where, int count);
void __fastcall SwMakeCaseList(Tuple *sw, casenode_st *list, long count);
tagPROBEINFO *__fastcall PogoSetSwitchBranchInfo(Tuple *branch);
void __fastcall PogoAnnotateValueBranch(Tuple *branch, __int64 taken, __int64 notTaken);
tagPROBEINFO *__fastcall PogoAnnotateValueOpFromPool(Tuple *t, __int64 count, unsigned pool, int flag);

Tuple *__fastcall SwLinearSearch(casenode_st *list, Tuple *defaultLabel, long count, Tuple *value, Tuple *where,
                                 __int64 total, __int64 defaultCount)
{
    long last = count - 1;
    if (!tlsContext.managed) {
        if (SwMdDoCmpAsSub(list, count, value->type)) {
            Tuple *sw = Tuple::MakeSwitch(0x550, value->type, value, defaultLabel, 0, Tuple::InsertListAfter, where);
            sw->noDefault = tlsContext.noDefault;
            sw->isSparse = 1;
            SwMakeCaseList(sw, list, count);
            if (((tagPOGOMODE &)tlsContext.profileMode).mode == 2) {
                tagPROBEINFO *table = PogoAnnotateValueOpFromPool(sw, total, 1, 0);
                table->size = 1;
                *table->counts = defaultCount;
            }
            return sw;
        }
        SmdSwitchSizeOpt(list, where, count);
    }
    __int64 seen = 0;
    for (long i = last; i >= 0; --i) {
        // volatile: read again in every round, as the original does
        if (*(volatile int *)&tlsContext.noDefault && i == 0)
            break;
        if (list->low == list->high) {
            Tuple *compare = Tuple::MakeTmpCompare(0x53d, value->type, value, Tuple::MakeIntConst(value->type, list->low),
                                                   Tuple::InsertListAfter, where);
            where = Tuple::MakeBranch(0x546, 1, list->label, compare->dst, compare, Tuple::InsertListAfter, compare);
            if (((tagPOGOMODE &)tlsContext.profileMode).mode) {
                if (((tagPOGOMODE &)tlsContext.profileMode).mode == 1) {
                    PogoSetSwitchBranchInfo(where);
                } else {
                    PogoAnnotateValueBranch(where, list->count, list->above + list->below - seen);
                    seen += list->count;
                }
            }
        } else {
            unsigned char cond;
            if (!tlsContext.noDefault) {
                __int64 low = list->low;
                if (low == 0 || (i == last && low != 1)) {
                    cond = 3;
                } else {
                    low = list->low - 1;
                    cond = 5;
                }
                Tuple *compare = Tuple::MakeTmpCompare(0x53d, value->type, value, Tuple::MakeIntConst(value->type, low),
                                                       Tuple::InsertListAfter, where);
                where = Tuple::MakeBranch(0x546, cond, defaultLabel, compare->dst, compare, Tuple::InsertListAfter,
                                          compare);
                if (Read_mode(&((tagPOGOMODE &)tlsContext.profileMode))) {
                    if (Read_mode(&((tagPOGOMODE &)tlsContext.profileMode)) == 1) {
                        PogoSetSwitchBranchInfo(where);
                    } else {
                        __int64 gap = list->below - seen;
                        PogoAnnotateValueBranch(where, gap, list->above + list->count);
                        seen += gap;
                    }
                }
            }
            __int64 high = list->high;
            if (high == -1 && value->type.IsSigned()) {
                high = 0;
                cond = 3;
            } else {
                cond = 5;
            }
            Tuple *compare = Tuple::MakeTmpCompare(0x53d, value->type, value, Tuple::MakeIntConst(value->type, high),
                                                   Tuple::InsertListAfter, where);
            where = Tuple::MakeBranch(0x546, cond, list->label, compare->dst, compare, Tuple::InsertListAfter, compare);
            if (((tagPOGOMODE &)tlsContext.profileMode).mode) {
                if (((tagPOGOMODE &)tlsContext.profileMode).mode == 1) {
                    PogoSetSwitchBranchInfo(where);
                } else {
                    PogoAnnotateValueBranch(where, list->count, list->above);
                    seen += list->count;
                }
            }
        }
        list = list->next;
    }
    if (tlsContext.noDefault)
        return Tuple::MakeBranch(0x547, 0, list->label, 0, 0, Tuple::InsertListAfter, where);
    return Tuple::MakeBranch(0x547, 0, defaultLabel, 0, 0, Tuple::InsertListAfter, where);
}
