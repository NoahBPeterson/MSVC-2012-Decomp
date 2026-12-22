// Adds a class, what its members reach and all its base classes to a set.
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
    unsigned char kind;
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
static __forceinline tagBV *NewSet(tagMEMPOOL pool)
{
    tagBV *set = BvAllocPbv(pool);
    set->pool = (signed char)pool;
    return set;
}
tagSBV *SbvAlloc(tagBV *);
void SbvOr(tagBV *, tagBV *);
extern const unsigned __int64 BIT_masks[];
static __forceinline tagSBV *GetOrAddNode(tagBV *set, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    tagSBV **link = &set->head;
    tagSBV *node = *link;
    while (node) {
        if (node->firstBit >= first) {
            if (node->firstBit == first)
                return node;
            break;
        }
        link = &node->next;
        node = *link;
    }
    node = SbvAlloc(set);
    node->firstBit = first;
    node->next = *link;
    *link = node;
    return node;
}
static __forceinline void SetBit(tagBV *set, unsigned long bit)
{
    tagSBV *node = GetOrAddNode(set, bit);
    node->bits |= BIT_masks[bit & 63];
}
static __forceinline TypeList *BasesOf(tagRICHTYPE *type)
{
    while (type->kind == 5)
        type = type->base;
    return type->bases;
}
namespace TypeSystem {
void FieldTypeClosureImplementation(tagRICHTYPE *type, tagBV *types, unsigned char include);
static __forceinline tagBV *CachedClosure(tagRICHTYPE *type)
{
    tagBV *closure = type->closure;
    if (!closure) {
        tagBV *set = NewSet(POOL_WPA);
        FieldTypeClosureImplementation(type, set, 0);
        type->closure = set;
        __assume(type != 0);
        return set;
    }
    return closure;
}
}
static __forceinline bool AddCachedClosure(tagRICHTYPE *type, tagBV *types)
{
    unsigned kind = type->kind;
    if (kind < 3 || (kind > 4 && kind != 9))
        return false;
    tagBV *closure = TypeSystem::CachedClosure(type);
    if (!closure)
        return false;
    SbvOr(types, closure);
    SetBit(types, type->id);
    return true;
}
// @ 0x10053990 forced 0,1,3,5,8,9,6,7,10,12,15,16,17,18,19,11,4,13,14/2; frame align on
void ECGInvasionAnalysisAddTypeAndAllBaseTypes(tagRICHTYPE *type, tagBV *types)
{
    if (!AddCachedClosure(type, types))
        TypeSystem::FieldTypeClosureImplementation(type, types, 1);
    for (TypeList *b = BasesOf(type); b; b = b->next)
        ECGInvasionAnalysisAddTypeAndAllBaseTypes(b->type, types);
}
