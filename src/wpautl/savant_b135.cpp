// Functions of wpautl.obj, misc.obj and sizemd.obj brought together in one file.
// build: ltcg /GS
#include "tuple.h"
#include "paraminfo.h"
#include "real_constant.h"

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg, PogoMasterFlag;
char *getmem(unsigned pool, unsigned size);

struct tagBV;
struct tagWPARANGEDESC;

struct tagCONSTPARAMINFO {
    unsigned char param;
    char field_1[23];
};

struct tagMEMREFALIGNPARAMINFO {
    unsigned char param, alignment;
};

struct tagWPARANGEPARAMINFO {
    unsigned char param;
    tagWPARANGEDESC *range;
};

struct tagCALLGRAPHNODE {
    char field_0[0x28];
    tagCONSTPARAMINFO *constants;
    void *field_2c;
    tagMEMREFALIGNPARAMINFO *alignments;
    tagWPARANGEPARAMINFO *ranges;
    tagBV *restrictParams;
    tagBV *almostRestrictParams;
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
    char field_24[0x10];
    unsigned char kind;
    char field_35[6];
    unsigned attributes;
    char field_3f[0x19];
    tagCALLGRAPHNODE *entry;
};
#pragma pack(pop)

struct tagSYM {
    TupleType type;             // 0x00
    tagSYMBOL *symbol;          // 0x04
    unsigned char kind;         // 0x08
    char field_9[0xf];
    Tuple *field_18;            // 0x18
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;
};

struct tagFLOWGRAPH {
    tagBLOCK *blocks;
};

struct tagFUNC {
    tagSYMBOL *func_symbol;     // 0x00
    tagSYMBOL *returnSymbol;    // 0x04
    tagFLOWGRAPH *graph;        // 0x08
    char field_c[0x34];
    tagWPAPARAMINFO *params;    // 0x40
};

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

int WpaWpaParamIsRestrict(tagSYMBOL *sym, unsigned char param);
int WpaWpaParamIsConst(unsigned param, tagSYMBOL *sym, unsigned char *index);
int WpaWpaParamHasKnownMemRefAlign(unsigned param, tagSYMBOL *sym, unsigned char *index);
int WpaWpaParamHasRange(unsigned param, tagSYMBOL *sym, unsigned char *index);

// Defined here so that the whole-program link can see that it leaves ecx, its argument, alone.
__declspec(noinline) tagBV *WpaEntryRestrictParamInfo(tagSYMBOL *sym)
{
    if (PogoMasterFlag.value == 1 || !sym->entry)
        return 0;
    return sym->entry->restrictParams;
}

// The same for the counter in dh across this one.
__declspec(noinline) Tuple *Tuple::FindNext(Tuple *t, unsigned char kind)
{
    t = t->next;
    while (t && t->kind != kind)
        t = t->next;
    return t;
}
// Keeps the kind a parameter of FindNext.
Tuple *NextOfKind(Tuple *t, unsigned char kind) { return Tuple::FindNext(t, kind); }

// @ 0x10138530 forced 0,2,3,5,6,8,9,38,1,4,7,10,11,12,13,14,22,23,24,25,26,27,36,37,28,30,32,33,34,35,29,31,15,17,18,19,20,21,16; reg _param$1 dh; frame align pad
void __fastcall WpaMemorizeParamInfo(tagFUNC *func)
{
    tagSYMBOL *sym = func->func_symbol;
    tagBV *restrict = WpaEntryRestrictParamInfo(sym);
    tagCALLGRAPHNODE *entry = sym->entry;
    tagCONSTPARAMINFO *constants = entry ? entry->constants : 0;
    tagMEMREFALIGNPARAMINFO *aligns = entry ? entry->alignments : 0;
    tagWPARANGEPARAMINFO *ranges = entry ? entry->ranges : 0;
    tagWPAPARAMINFO *list = 0;
    unsigned char index;
    unsigned char param;

    if (Ltcg.value && (restrict || constants || aligns || ranges)) {
        tagSYMBOL *returnSym = func->returnSymbol;
        if (returnSym) {
            int isRestrict = WpaWpaParamIsRestrict(sym, 1);
            int hasAlign = WpaWpaParamHasKnownMemRefAlign(1, sym, &index);
            if (isRestrict || hasAlign) {
                tagWPAPARAMINFO *info = (tagWPAPARAMINFO *)getmem(0, sizeof(tagWPAPARAMINFO));
                info->next = list;
                info->symbol = returnSym;
                list = info;
                if (isRestrict)
                    info->isRestrict = 1;
                if (hasAlign)
                    info->alignment = aligns[index].alignment;
            }
            param = 2;
        } else {
            param = 1;
        }
        Tuple *p = Tuple::FindNext(func->graph->blocks->first, 0x17)->parameters;
        for (; p; p = p->next, ++param) {
            int isRestrict = WpaWpaParamIsRestrict(sym, param);
            int isConst = WpaWpaParamIsConst(param, sym, &index);
            int hasAlign = WpaWpaParamHasKnownMemRefAlign(param, sym, &index);
            int hasRange = WpaWpaParamHasRange(param, sym, &index);
            if (hasAlign || isRestrict || isConst || hasRange) {
                tagSYMBOL *symbol = p->sym->symbol;
                tagWPAPARAMINFO *info = (tagWPAPARAMINFO *)getmem(0, sizeof(tagWPAPARAMINFO));
                info->next = list;
                info->symbol = symbol;
                list = info;
                if (isRestrict)
                    info->isRestrict = 1;
                unsigned char i = index;
                if (isConst)
                    info->constant = &constants[i];
                if (hasAlign)
                    info->alignment = aligns[i].alignment;
                _ReadWriteBarrier();        // the range below reads index again
                if (hasRange)
                    *(tagWPARANGEPARAMINFO **)info->field_c = &ranges[index];
            }
        }
    }
    func->params = list;
}

// The fmath constants MscFltInit sets up, and the operations it validates.
extern s_realt Flzero, Flone, Flnegone, Fltwo, Flthree, Flnegzero, Flnegzeropointfive, Flqnan,
                Flmaxsignint64, Fltwopow64;

enum FPMOperation { FPM_OPERATION_UNKNOWN = 0 };
unsigned char __fastcall FPMOperationIsAllowed(FPMOperation operation);
extern "C" int __cdecl _FMadd(s_realt *, s_realt *, s_realt *, int);
extern "C" int __cdecl _FMmul(s_realt *, s_realt *, s_realt *, int);
extern "C" int __cdecl _FMsub(s_realt *, s_realt *, s_realt *, int);
extern "C" int __cdecl _FMdiv(s_realt *, s_realt *, s_realt *, int);
// The original's whole-program link passed this one's first two arguments in registers and left the
// round argument on the stack for the caller to clean.
extern "C" int __fastcall _FMneg(s_realt *, s_realt *, int);

void __fastcall MscFltInit();

// The case list SmdByteSwitch walks: each node holds the 64-bit span of its case values.
struct casenode_st {
    casenode_st *next;          // 0x00
    casenode_st *prev;          // 0x04
    __int64 lo;                 // 0x08
    __int64 hi;                 // 0x10
};

unsigned long __fastcall MapOpcode(unsigned long op);
Tuple *__fastcall SzoRetypeLeaf(Tuple *t, TupleType type, int zero);

void __fastcall SmdByteSwitch(casenode_st *node, Tuple *t, int size);

