// Turns the profile of a switch into the cases to test early, and logs them.
#include "context.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    unsigned short Size() const { return bits & 0xfff; }
    unsigned Base() const { return bits >> 12 & 0x1f; }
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
    unsigned ssaKind : 2;
    unsigned defNo : 30;
    Tuple *prev;
    union { tagBLOCK *block; unsigned leafFlags; };
    unsigned short line;
    unsigned short field_22;
    union { tagSYM *sym; struct { unsigned char size; unsigned char state; }; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagBLOCK *phiBlock; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
};
struct _iobuf;
template<class T, class V> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<_iobuf *, ValidateNoWorkerWrite> PogoLogFile;
struct casenode_st { casenode_st *next; char field_4[4]; __int64 low; __int64 high; Tuple *target; char field_1c[0xc]; __int64 count; char field_30[0x14]; unsigned noLow : 1; unsigned noHigh : 1; unsigned isRange : 1; };
struct SWITCHCOUNT { __int64 count; };
struct SWITCHINFO { char field_0[0x1c]; SWITCHCOUNT *entry; char field_20[0x10]; __int64 count; };
struct SWITCHDEFAULT { char field_0[0x18]; Tuple *target; };
struct tagPOGOVALUEPROBE { char field_0[0x14]; SWITCHDEFAULT *cases; };
casenode_st *PogoSwUseTemplatedProfileInfo(tagPOGOVALUEPROBE *, Tuple *);
int __cdecl PogoWriteLog(const char *, ...);
// @ 0x1021cc90 forced frame align pad
casenode_st *PogoSwUseProfileInfo(tagPOGOVALUEPROBE *probe, Tuple *t)
{
    SWITCHINFO *info = (SWITCHINFO *)t->start;
    casenode_st *cases = PogoSwUseTemplatedProfileInfo(probe, t);
    if (!tlsContext.profileMode)
        return 0;
    if (PogoLogFile.value && cases) {
        __int64 total = info->entry->count + info->count;
        for (casenode_st *node = cases; node; node = node->next)
            total += node->count;
        Tuple *fallback = probe->cases->target;
        PogoWriteLog("OPT:\tOptimized switch on line %u\n", ((unsigned &)tlsContext.sourceLine));
        for (casenode_st *node = cases; node; node = node->next) {
            if (node->noLow) {
                int percent = (int)(node->count * 100 / total);
                if (!node->noHigh)
                    PogoWriteLog("OPT:\tCreated default node for values <= %I64d (%u%%)\n", node->high, percent);
                else if (!node->isRange)
                    PogoWriteLog("OPT:\tCreated default node for values >= %I64d (%u%%)\n", node->low, percent);
                else
                    PogoWriteLog("OPT:\tCreated default node for values %I64d..%I64d (%u%%)\n", node->low, node->high, percent);
            } else if (node->target == fallback)
                PogoWriteLog("OPT:\tCreated default node for %I64d (%u%%)\n", node->low, (int)(node->count * 100 / total));
            else
                PogoWriteLog("OPT:\tPulled out node %I64d for early comparison (%u%%)\n", node->low, (int)(node->count * 100 / total));
        }
    }
    return cases;
}
