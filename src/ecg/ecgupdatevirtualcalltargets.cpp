// build: ltcg /Ob1 /EHs-c-
// Collects the functions that each virtual call site of a function reaches when the object has a given type.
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
namespace TypeSystem {
struct VftableSlot {
    tagSYMBOL *sym;
    VftableSlot *next;
};
struct SlotTable { VftableSlot **first, **last, **limit; };
struct TableList { Vftable **first, **last, **limit; };
struct Vftable {
    int field_0;
    SlotTable *slots;
    int field_8[2];
    TableList *children;
    unsigned long offset;
    Vftable *next;
    VftableSlot *GetSlot(unsigned long index);
};
}
#include "pool.h"
#include <vector>
typedef std::vector<TypeSystem::Vftable *, UTCPoolAllocator<8, TypeSystem::Vftable *> > VftableVector;
template<> void VftableVector::_Tidy();
namespace TypeSystem {
Vftable *GetChildVftable(Vftable *table, tagRICHTYPE *type);
}
namespace TypeSystem {
__declspec(noinline) Vftable *VftableAtOffset(tagRICHTYPE *type, unsigned long offset)
{
    for (Vftable *table = type->vftables; table; table = table->next)
        if (offset == table->offset)
            return table;
    return 0;
}
}
void SbvFree(tagBV *);
tagRICHTYPE *ECGGetBaseAggregateType(tagVirtualCalleeMapEntry &entry);
int sub_10190540(tagRICHTYPE *base, tagRICHTYPE *type);
void ECGAddTemporaryVirtualCallee(tagCALLGRAPHNODE *, tagCALLGRAPHNODE *, tagSYMBOL *, unsigned short);
__declspec(noinline) tagCALLGRAPHNODE *ECGGetFunctionSymbolNode(tagSYMBOL *function)
{
    tagCALLGRAPHNODE *node = function->node;
    if (node) {
        if (!(node->flags & 8))
            return node;
        return ((tagSYMBOL *)node->sites)->node;
    }
    return 0;
}
// @ 0x10190220 forced 0,18,1,2,3,5,6,16,17,4,7,8,9,10,11,13,14,15~,12; frame align pad
void ECGUpdateVirtualCallTargets(tagCALLGRAPHNODE *node, tagRICHTYPE *type)
{
    tagBV *seen = NewSet(POOL_FUNC);
    VftableVector tables;
    for (unsigned short i = node->firstSite; i != node->endSite; i++) {
        tagVirtualCalleeMapEntry *entry = &node->sites[i - node->firstSite];
        tagSYMBOL *symbol = entry->symbol;
        if (!symbol || entry->offset == -1 || (symbol->field_4c & 8) && (symbol->field_4c & 1))
            continue;
        tagRICHTYPE *base = ECGGetBaseAggregateType(*entry);
        if (base == type || sub_10190540(base, type)) {
            TypeSystem::Vftable *table = TypeSystem::VftableAtOffset(base, entry->offset);
            if (base != type)
                table = TypeSystem::GetChildVftable(table, type);
            TypeSystem::VftableSlot *slot = table->GetSlot(symbol->slot);
            do {
                tagSYMBOL *function = slot->sym;
                if (!((function->field_4c & 8) && (function->field_4c & 1))) {
                    tagCALLGRAPHNODE *callee = ECGGetFunctionSymbolNode(function);
                    if (callee)
                        ECGAddTemporaryVirtualCallee(node, callee, function, i);
                }
                slot = slot->next;
            } while (slot);
        }
    }
    SbvFree(seen);
}
