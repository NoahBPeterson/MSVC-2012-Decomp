// build: ltcg /Ob1
// Notes the types that a cast between a pointer to a class and a plain value can let in or out.
#include "access.h"

struct tagMOD;
namespace TypeSystem { struct Vftable; }
struct tagSYMBOL;
struct tagCALLGRAPHNODE;
class Tuple;
struct tagRICHTYPE;
enum tagMEMPOOL { POOL_FUNC = 8, POOL_WPA = 0x12 };
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    unsigned __int64 bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    union { tagSBV *head; tagBV *nextFree; };
    signed char pool;
};
struct tagSBVNEXTPOS { unsigned state[3]; };
struct TypeModifier {
    unsigned flags;
    TypeModifier *next;
};
struct TypeList {
    tagRICHTYPE *type;
    TypeList *next;
};
struct tagRICHTYPE {
    unsigned long id;
    unsigned kind : 8;
    char field_8[8];
    union { tagRICHTYPE *pointee; TypeModifier *modifiers; TypeList *bases; };
    tagRICHTYPE *base;
    char field_18[8];
    TypeSystem::Vftable *vftables;
    unsigned derivedSize;
    tagBV *related;
    tagBV *closure;
};
struct TemporaryCallee {
    TemporaryCallee *next;
    tagCALLGRAPHNODE *node;
    tagSYMBOL *symbol;
};
struct tagVirtualCalleeMapEntry {
    unsigned type;
    unsigned long offset;
    tagSYMBOL *symbol;
    tagSYMBOL *target;
    union { TemporaryCallee *callees; tagSYMBOL *second; };
    unsigned flags;
};
struct CallGraphInfo {
    char field_0[8];
    tagBV *outParams;
    tagBV *invadingTypes;
};
#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    int field_0;
    tagSYMBOL *function;
    char field_8[0x8e];
    CallGraphInfo *info;
    char field_9a[0x19];
    unsigned flags;
    char field_b7[0x18];
    int size;
    char field_d3[0x21];
    unsigned short firstSite, endSite;
    tagVirtualCalleeMapEntry *sites;
    unsigned field_fc;
};
struct tagSYMBOL {
    tagSYMBOL *link;
    const char *name;
    tagMOD *module;
    char field_c[0x1c];
    unsigned long id;
    unsigned field_2c;
    tagRICHTYPE *type;
    unsigned char kind;
    char field_35[6];
    unsigned flags;
    char field_3f;
    unsigned long slot;
    char field_44[8];
    unsigned field_4c;
    char field_50[8];
    tagCALLGRAPHNODE *node;
};
#pragma pack(pop)
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[0x17];
    int number;
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind, flags;
    char field_e[6];
    unsigned field_14;
    char field_18[0x10];
    tagSYM *reg;
    Tuple *params;
    char field_30[0x13];
    unsigned char callFlags;
    char field_44[8];
    unsigned short site;
};
struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    struct Blocks {
        struct Block { char field_0[0x1c]; Tuple *first; } *entry;
    } *blocks;
};
tagBV *BvAllocPbv(tagMEMPOOL);
static __forceinline tagBV *NewSet(tagMEMPOOL pool)
{
    tagBV *set = BvAllocPbv(pool);
    set->pool = (signed char)pool;
    return set;
}
void SbvOr(tagBV *, tagBV *);
void SbvFree(tagBV *);
void SbvSetBit(tagBV *, unsigned long);
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> g_103e7290;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> g_103e7294;
tagRICHTYPE *ECGInvasionAnalysisGetTypeClosure(tagRICHTYPE *, tagBV *, int);
static __forceinline tagRICHTYPE *SkipModifiers(tagRICHTYPE *type)
{
    while (type->kind == 5)
        type = type->base;
    return type;
}
namespace TypeSystem {
__declspec(noinline) int IsScalarType(tagRICHTYPE *type)
{
    if (type->kind == 7)
        return IsScalarType(SkipModifiers(type->pointee));
    return type->kind == 1;
}
}
static __forceinline int IsClass(tagRICHTYPE *type)
{
    type = SkipModifiers(type);
    unsigned kind = *(volatile unsigned *)((char *)type + 4) & 0xff;
    return kind == 3 || kind == 4;
}
// @ 0x101905f0 forced 0,1,2,4,5,6,7,16,25,17,18,19,20,21,22,23,24,3~,8,9,10,14,15,11,12,13; frame align pad
void ECGAddUnsafeCastInvadingType(tagRICHTYPE *from, tagRICHTYPE *to, int local, tagCALLGRAPHNODE *node)
{
    if (to->kind == 7) {
        tagRICHTYPE *type = to->pointee;
        if (type && IsClass(type) && TypeSystem::IsScalarType(from)) {
            type = SkipModifiers(type);
            tagBV *types;
            if (local && node) {
                types = node->info->invadingTypes;
                if (!types) {
                    types = NewSet(POOL_WPA);
                    node->info->invadingTypes = types;
                }
            } else
                types = g_103e7290.value;
            SbvSetBit(types, type->id);
            return;
        }
    }
    if (from->kind == 7) {
        tagRICHTYPE *type = from->pointee;
        if (type && IsClass(type) && TypeSystem::IsScalarType(to)) {
            tagBV *types = NewSet(POOL_FUNC);
            ECGInvasionAnalysisGetTypeClosure(from, types, 1);
            SbvOr(g_103e7294.value, types);
            SbvFree(types);
        }
    }
}
