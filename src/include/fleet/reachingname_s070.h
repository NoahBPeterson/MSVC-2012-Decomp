// src/include/reachingname.h as fleet session s070 wrote it; its files build with this one
// Reaching-name analysis for debug information (ReachingName.obj).
// Field offsets and signatures are read off c2.dll 17.00.61030.
#pragma once
#include "symbol.h"
#include <unordered_map>
#include <utility>
#include "tuple.h"
#include "pool.h"

struct tagBV {
    unsigned char field_0[4];
    unsigned char pool_kind;                    // +4
    unsigned char field_5[1];
};
struct SymFieldC {
    unsigned char field_0[0x20];
    unsigned field_20;                          // +0x20
    unsigned char field_24[0x14];               // +0x24..+0x37
    tagBV *def_bv;                              // +0x38
};
struct SymInfo28 {
    unsigned char field_0[8];
    unsigned char field_8;                      // +8
    unsigned char field_9[3];
    SymFieldC *field_c;                         // +0xc
};
struct tagSYMBOL;
struct tagSYMDEFINFO {
    unsigned char field_0[0x38];
    tagBV *bv;
};
struct ReachingEdge;
struct tagBLOCK {
    tagBLOCK *next;                             // +0
    unsigned char pad_4[4];                     // +4
    ReachingEdge *field_8;                      // +8
    unsigned char pad_c[0x10];                  // +0xc..+0x1b
    Tuple *tuples;                              // +0x1c
    Tuple *tuples_end;                          // +0x20
    unsigned char pad_24[8];                    // +0x24..+0x2b
    tagBV *bv_2c;                               // +0x2c
    tagBV *bv_30;                               // +0x30
    tagBV *bv_34;                               // +0x34
    tagBV *bv_38;                               // +0x38
    tagBV *bv_3c;                               // +0x3c
    unsigned char pad_40[8];                    // +0x40..+0x47
    tagBV *bv_48;                               // +0x48
    tagBV *bv_4c;                               // +0x4c
};
struct ReachingEdge {
    void *field_0;                              // +0
    ReachingEdge *next;                         // +4
    tagBLOCK *target;                           // +8
};
struct tagBlockList {
    tagBLOCK *head;                             // +0
};
struct tagFUNC {
    void *symbol;                               // +0
    unsigned char pad_4[4];                     // +4
    tagBlockList *blocks;                       // +8
    unsigned char pad_c[0xc];                   // +0xc..+0x17
    tagBV *bv_18;                               // +0x18
    unsigned char pad_1c[0x14];                 // +0x1c..+0x2f
    tagBV *bv_30;                               // +0x30
};
struct tagPAS;
struct tagGRAPH;
struct tagSBVNEXTPOS {
    unsigned char bytes[12];
};

enum tagMEMPOOL;

namespace ReachingName { struct ReachingNamingDefInfo; }

namespace OptDbg {
class CDbgInfoGenerator {
public:
    static tagSYM *__fastcall GetPreRenameSymbol(tagSYM *sym);
    static tagSYM *__fastcall GetNormalizedSym(tagSYM *sym);
    static tagSYM *__fastcall GetNormalizedSym(Tuple *t);
    void __thiscall CollectDefRange(ReachingName::ReachingNamingDefInfo *info, tagSYMBOL *sym, Tuple *t, unsigned bit);
    void __thiscall AddDefRangeForParamAtEntry(Tuple *t);
};
}

namespace ReachingName {

// One definition recorded for a symbol; 0x18 bytes.
struct ReachingNamingDefInfo {
    void *field_0;
    void *field_4;
    void *field_8;
    unsigned char field_c;
    unsigned char field_d;
    unsigned char field_e[2];
    unsigned field_10;
    unsigned field_14;
};

class ReachingNameAnalyzer {
public:
    void __thiscall AnalyzeNamingDefAndCollectDefRanges();

private:
    void __thiscall CollectAliasedSymDefs(tagSYM *sym, unsigned bit);
    unsigned __thiscall EnumerateOneDefinition(Tuple *t, unsigned bit);
    unsigned __thiscall EnumerateRegisterAndNamedDefinitions();
    void __thiscall GetMustOwnership();
    tagBV *__thiscall MustOwnershipGenSet(tagBV *bv);
    void __thiscall NamingStateGen(tagBV *a, Tuple *t, unsigned bit, tagBV *d);
    void __thiscall NamingStateKill(tagBV *a, Tuple *t, unsigned bit);
    void __thiscall NamingStateUpdate(tagBV *a, tagBV *b, Tuple *t, unsigned bit, tagBV *d);
    tagBV *__thiscall ReachingToMustOwnership(ReachingNamingDefInfo *info);

protected:
    void __thiscall CollectDefRanges();
    void __thiscall ComputeGenKill();
    void __thiscall ComputeReachingNamingDefs();
    void __thiscall GetGenKillSet(tagBV *a, tagBV *b, Tuple *t);
    void __thiscall RecordOneGen(Tuple *a, Tuple *b, tagSYM *sym, unsigned bit);
    void __thiscall RecordOneGenKill(tagBLOCK *block, Tuple *a, Tuple *b);

    class SymRegPairHash {
    public:
        size_t operator()(const std::pair<unsigned long, unsigned long> &p) const {
            return p.first + (p.second << 16);
        }
    };
    typedef std::pair<unsigned long, unsigned long> SymRegPair;
    typedef std::unordered_map<SymRegPair, tagBV *, SymRegPairHash,
        std::equal_to<SymRegPair>,
        UTCPoolAllocator<8, std::pair<SymRegPair, tagBV *> > > MustOwnershipMap;

public:
    MustOwnershipMap mustOwnership;             // +0x0
    tagSYMBOL *symbol;                          // +0x20
    tagFUNC *field_24;                          // +0x24
    OptDbg::CDbgInfoGenerator *dbg;             // +0x28
    ReachingNamingDefInfo *defs;                // +0x2c
    unsigned count;                             // +0x30
    unsigned field_34;                          // +0x34
    unsigned char field_38[8];                  // tail
};

} // namespace ReachingName

// Bit-vector library.
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
unsigned long __fastcall SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
void __fastcall SbvOr(tagBV *a, tagBV *b);
void __fastcall SbvCopy(tagBV *a, tagBV *b);
void __fastcall SbvAnd(tagBV *a, tagBV *b);
void __fastcall SbvMinus(tagBV *a, tagBV *b);
unsigned char __fastcall SbvCmp(tagBV *a, tagBV *b);
void __fastcall SbvFree(tagBV *bv);
void __fastcall SbvFreeList(tagBV *bv);
tagBV *__fastcall SbvCreateFrom(tagBV *bv);
void __fastcall SbvUnionMinus(tagBV *a, tagBV *b, tagBV *c, tagBV *d);
void __fastcall SbvClrBit(tagBV *bv, unsigned long bit);
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);

// Other helpers.
int __fastcall MscIsTupCopy(Tuple *t, int n);
tagPAS *__fastcall ItfGetPas(unsigned long n);
void __fastcall GrInitDFOWalk(tagGRAPH *g);
char *__fastcall getmem(unsigned pool, unsigned size);
