// Emitting a switch as a jump table: subtract the lowest case, compare with the range, jump through the table.
// @ 0x101662b0 forced frame align on; conv ?MakeSwitch@Tuple@@SIPAV1@KVTupleType@@PAV1@11P6IX11@Z1@Z dead=4; counts entry=1000 fill L4#1=0/1000 L15#1=10/990 L15#2=10/980 L15#3=10/970 L15#4=10/960 L21#1=960/0 L43#1=1000/0; speed off; reg _list$1 edi; reg _value$1#1 edx; reg _value$1#2 edx; reg _value$1#3 edx; reg _value$1#4 eax; reg _defaultCount$2#2 edi; reg _defaultCount$2#3 eax
struct tagPROBEINFO {
    int field_0;
    int kind;                       // +4
    int field_8[5];
    __int64 *counts;                // +1c
    int size;                       // +20
};

enum TyBaseType { TY_UNSIGNED = 2 };
enum TyFEAlign { TYALIGN_NONE = 0xfff };
enum tagMEMPOOL { POOL_FUNCTION };

class TupleType {
public:
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType(TyBaseType base, unsigned short size) { Init(base, size, TYALIGN_NONE); }
    __forceinline unsigned short Size() const { return bits & 0xfff; }
    unsigned bits;
private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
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
    unsigned char field_50_0 : 1;   // +50
    unsigned char noDefault : 1;

    static void InsertListAfter(Tuple *where, Tuple *list);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *ChangeLeafType(Tuple *leaf, TupleType type);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeTmpBinary(unsigned long op, TupleType type, Tuple *a, Tuple *b, Insert insert, Tuple *where);
    static Tuple *MakeUnary(unsigned long op, TupleType type, Tuple *dst, Tuple *src, Insert insert, Tuple *where);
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
    __int64 field_20;
    __int64 field_28;
    __int64 field_30;
    __int64 countSoFar;             // +38
};

extern __declspec(thread) int tls_f700;
#include "accessors.h"
CHECKED_READ(mode)
struct tagPOGOMODE { int mode; };
extern __declspec(thread) tagPOGOMODE tls_1073c;
extern __declspec(thread) int tls_11504;
extern __declspec(thread) int tls_123f4;

casenode_st *__fastcall SwCaseIndex(casenode_st *list, long index);
void __fastcall SwMakeCaseList(Tuple *sw, casenode_st *list, long count);
tagPROBEINFO *__fastcall PogoSetSwitchBranchInfo(Tuple *branch);
void __fastcall PogoAnnotateValueBranch(Tuple *branch, __int64 taken, __int64 notTaken);
tagPROBEINFO *__fastcall PogoAnnotateValueOpFromPool(Tuple *t, __int64 count, unsigned pool, int flag);
void __fastcall PogoSwAnnotateJumpTable(Tuple *value, tagPROBEINFO *table, tagPROBEINFO *values, long low, long high);

Tuple *__fastcall SwJumpTable(casenode_st *list, Tuple *defaultLabel, long count, unsigned long, unsigned long,
                              Tuple *value, Tuple *where, int noRangeCheck, tagPROBEINFO *probe,
                              __int64 total, __int64 defaultCount)
{
    __int64 low = list->low;
    __int64 range = SwCaseIndex(list, count - 1)->high - low;
    if (low) {
        Tuple *sub = Tuple::MakeTmpBinary(0x52d, value->type, value, Tuple::MakeIntConst(value->type, low),
                                          Tuple::InsertListAfter, where);
        where = Tuple::MakeUnary(0x510, value->type, value, sub->dst, Tuple::InsertListAfter, sub);
        long n;
        casenode_st *p;
        for (n = count, p = list; n; --n, p = p->next) {
            p->low -= low;
            p->high -= low;
        }
    }
    if (tls_f700 && !noRangeCheck && !tls_11504 && !tls_123f4) {
        TupleType type;
        type = TupleType(TY_UNSIGNED, value->type.Size());
        Tuple *compare = Tuple::MakeTmpCompare(0x53d, type, Tuple::ChangeLeafType(Tuple::Copy(value, POOL_FUNCTION), type),
                                               Tuple::MakeIntConst(type, range), Tuple::InsertListAfter, where);
        where = Tuple::MakeBranch(0x546, 4, defaultLabel, compare->dst, compare, Tuple::InsertListAfter, compare);
        if (Read_mode(&tls_1073c)) {
            if (Read_mode(&tls_1073c) == 1) {
                PogoSetSwitchBranchInfo(where);
            } else {
                casenode_st *last = SwCaseIndex(list, count - 1);
                __int64 inRange = list->countSoFar - last->countSoFar;
                __int64 rest = inRange - total + defaultCount;
                PogoAnnotateValueBranch(where, total - inRange, rest);
                total = inRange;
                defaultCount = rest;
                __int64 after = last->countSoFar;
                casenode_st *p = list;
                do {
                    p->countSoFar -= after;
                    p = p->next;
                } while (p);
            }
        }
    }
    Tuple *sw = Tuple::MakeSwitch(0x550, value->type, value, defaultLabel, 0, Tuple::InsertListAfter, where);
    sw->noDefault = tls_11504;
    SwMakeCaseList(sw, list, count);
    if (tls_1073c.mode == 2) {
        tagPROBEINFO *table = PogoAnnotateValueOpFromPool(sw, total, 1, 0);
        table->size = 2;
        *table->counts = defaultCount;
        table->kind = 0x14;
        PogoSwAnnotateJumpTable(value, table, probe, (long)low, (long)(low + range));
    }
    sw->field_44 = 0;
    return sw;
}
