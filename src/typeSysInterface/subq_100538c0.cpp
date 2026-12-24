// @ 0x100538c0 forced 0,1,3,5,6,9,10,7,8,11,13,15,12,4~,2~/14
// Adds a rich type's field-type closure to a set (typeSysInterface.obj).
struct tagBV;
struct tagSBV;
struct tagRICHTYPE;
enum tagMEMPOOL { POOL_WPA = 0x12 };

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
struct tagRICHTYPE {
    unsigned long id;               // 00
    unsigned char kind;             // 04
    char field_8[8];                // 05
    union { tagRICHTYPE *pointee; void *modifiers; void *bases; };  // 10
    tagRICHTYPE *base;              // 14
    char field_18[0xc];             // 18
    unsigned derivedSize;           // 24
    tagBV *related;                 // 28
    tagBV *closure;                 // 2c
};
tagBV *BvAllocPbv(tagMEMPOOL);
tagSBV *SbvAlloc(tagBV *);
void SbvOr(tagBV *, tagBV *);
extern const unsigned __int64 BIT_masks[];

static __forceinline tagBV *NewSet(tagMEMPOOL pool)
{
    tagBV *set = BvAllocPbv(pool);
    set->pool = (signed char)pool;
    return set;
}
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

namespace TypeSystem {
void FieldTypeClosureImplementation(tagRICHTYPE *type, tagBV *types, unsigned char include);

static __forceinline tagBV *CachedClosure(tagRICHTYPE *type)
{
    tagBV *cached = type->closure;
    if (cached)
        return cached;
    tagBV *closure = NewSet(POOL_WPA);
    FieldTypeClosureImplementation(type, closure, 0);
    type->closure = closure;
    return closure;
}
void __fastcall FieldTypeClosure(tagRICHTYPE *type, tagBV *types, unsigned char include)
{
    unsigned kind = type->kind;
    if (kind >= 3 && (kind <= 4 || kind == 9)) {
        if (tagBV *closure = CachedClosure(type)) {
        SbvOr(types, closure);
        if (include)
            SetBit(types, type->id);
            return;
        }
    }
    FieldTypeClosureImplementation(type, types, include);
}
} // namespace TypeSystem
