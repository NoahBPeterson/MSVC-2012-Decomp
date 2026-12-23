// Adds the types that can come in through a value of a type, base classes included, to a set.
struct tagMOD;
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
    char field_18[0xc];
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
};
#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[0x96];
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
    char field_3f[0xd];
    unsigned char field_4c;
    char field_4d[0xb];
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
void SbvSetBit(tagBV *, unsigned long);
static __forceinline tagBV *NewSet(tagMEMPOOL pool)
{
    tagBV *set = BvAllocPbv(pool);
    set->pool = (signed char)pool;
    return set;
}
static __forceinline TypeList *BasesOf(tagRICHTYPE *type)
{
    while (type->kind == 5)
        type = type->base;
    return type->bases;
}
void SbvFreeList(tagBV *);
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
extern __declspec(thread) tagBV *tls_5c8[];
namespace TypeSystem {
tagRICHTYPE *GetTypeWithId(unsigned id);
void FieldTypeClosure(tagRICHTYPE *type, tagBV *types, unsigned char include);
}
tagRICHTYPE *ECGInvasionAnalysisGetTypeClosure(tagRICHTYPE *, tagBV *, int);
void ECGInvasionAnalysisAddTypeAndAllBaseTypes(tagRICHTYPE *type, tagBV *types);
// @ 0x10053790 forced 0,14,1,2,5,7,8,9,11,12,13,10,3,4,6; frame align on
tagRICHTYPE *ECGInvasionAnalysisGetInvadingTypeClosure(tagRICHTYPE *type, tagBV *types, int wantPointee)
{
    tagBV *set = NewSet(POOL_FUNC);
    tagRICHTYPE *result = ECGInvasionAnalysisGetTypeClosure(type, set, wantPointee);
    tagSBVNEXTPOS pos;
    for (unsigned long id = SbvNextEx(set, &pos); id != ~0ul; id = SbvNextEx(0, &pos)) {
        tagRICHTYPE *member = TypeSystem::GetTypeWithId(id);
        if (member->kind == 3 || member->kind == 4) {
            TypeSystem::FieldTypeClosure(member, types, 1);
            for (TypeList *b = BasesOf(member); b; b = b->next)
                ECGInvasionAnalysisAddTypeAndAllBaseTypes(b->type, types);
        } else
            SbvSetBit(types, id);
    }
    SbvFreeList(set);
    tagBV **freeList = &tls_5c8[set->pool];
    set->nextFree = *freeList;
    *freeList = set;
    return result;
}
