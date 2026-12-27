// @ 0x101c0e60 forced frame align pad
// ECGBuildVirtualCalleeMap: builds the virtual callee map of one call-graph node
// (ecg.obj, 700 bytes).
// build: ltcg /Ob1 /EHs-c-
#include "pool.h"
#include <list>
#include <vector>
#include "context.h"

struct tagBV;
struct tagCALLGRAPHNODE;
struct tagRICHTYPE;
struct tagSYMBOL;
struct VirtualCall;
struct WorkItem;
typedef std::list<WorkItem, UTCPoolAllocator<41, WorkItem> > WorkList;

struct tagSBV;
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

struct tagVirtualCalleeMapEntry {
    unsigned type;
    long offset;
    tagSYMBOL *symbol;
    unsigned field_c;
    void *temporary;
    unsigned flags;
};

#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;
    tagSYMBOL *symbol;
    char field_8[0x8e];
    char field_96[0x1d];
    unsigned flags;                     // 0xb3
    char field_b7[0x3d];
    unsigned short firstSite, endSite;   // 0xf4, 0xf6
    union {
        tagVirtualCalleeMapEntry *sites; // 0xf8
        tagSYMBOL *target;               // the function a thunk jumps to
    };
    unsigned char flags_fc;             // 0xfc
};
struct tagSYMBOL {
    char field_0[0x28];
    unsigned long id;
    unsigned field_2c;
    tagRICHTYPE *type;
    char field_34[0xc];
    unsigned long slot;                 // 0x40
    char field_44[0x14];
    tagCALLGRAPHNODE *node;             // 0x58
};
struct tagMODIFIER;
struct tagRICHTYPE {
    unsigned long id;
    unsigned char kind;                 // 4
    char field_5[0x1b];
    tagMODIFIER *modifiers;             // 0x20
};
struct tagMODIFIER {
    char field_0[0x18];
    int field_18;
};
#pragma pack(pop)

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };

namespace TypeSystem {

struct VftableSlot;
struct SlotTable { VftableSlot **begin, **end; };
struct Vftable {
    unsigned field_0;
    SlotTable *slots;
    VftableSlot *GetSlot(unsigned long);
};
struct VftableSlot { tagSYMBOL *sym; VftableSlot *next; };

class Builder;
extern AccessControlled<Builder *, ValidateNoWorkerWrite> builder;

class Builder {
public:
    tagSYMBOL *LookUpSymbol(unsigned long);
};

tagRICHTYPE *GetTypeWithId(unsigned);
Vftable *VftableAtOffset(tagRICHTYPE *, unsigned long);
void OverriddenOrInheritSet(Vftable *, unsigned long, tagSYMBOL *, tagBV *,
                            std::vector<Vftable *, UTCPoolAllocator<8, Vftable *> > *, tagBV *);
int TypeIsOpen(tagRICHTYPE *);
}

tagRICHTYPE *ClassOf(tagSYMBOL *);

enum tagMEMPOOL { GraphPool = 8 };
tagBV *BvAllocPbv(tagMEMPOOL);

struct VectorPools {
    tagSBV *first[47];                  // 0x450
    tagSBV *last[47];                   // 0x50c
};

// As in bitvect/storage.cpp: the caller relies on ecx over the call.
__declspec(noinline) void SbvFreeList(tagBV *bv)
{
    if (bv->head) {
        int pool = bv->pool;
        if ((*(VectorPools *)tlsContext.firstFreeNode).first[pool])
            (*(VectorPools *)tlsContext.firstFreeNode).last[pool]->next = bv->head;
        else
            (*(VectorPools *)tlsContext.firstFreeNode).first[pool] = bv->head;
        for (tagSBV *node = bv->head; node; node = node->next) {
            if (!node->next) {
                (*(VectorPools *)tlsContext.firstFreeNode).last[pool] = node;
                break;
            }
        }
        bv->head = 0;
    }
}
void SbvFree(tagBV *);
unsigned long SbvCount(tagBV *);
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);

// Here with its body (src/ecg/queries.cpp), as its caller relies on ecx over the call.
__declspec(noinline) tagCALLGRAPHNODE *ECGGetFunctionSymbolNode(tagSYMBOL *sym)
{
    tagCALLGRAPHNODE *node = sym->node;
    if (node) {
        if (node->flags & 8)
            return node->target->node;
        return node;
    }
    return 0;
}
void ECGAddTemporaryVirtualCallee(tagCALLGRAPHNODE *, tagCALLGRAPHNODE *, tagSYMBOL *, unsigned short);
void ECGAddToWorkList(WorkList &, tagSYMBOL *, int);

void GetLiveAndDeadCallTargetSet(
    std::vector<TypeSystem::Vftable *, UTCPoolAllocator<8, TypeSystem::Vftable *> > &,
    tagBV *, tagBV *, tagSYMBOL *, tagRICHTYPE *, unsigned long, unsigned long,
    tagCALLGRAPHNODE *, unsigned, VirtualCall *&);

static __forceinline tagBV *NewSet(tagMEMPOOL pool)
{
    tagBV *set = BvAllocPbv(pool);
    set->pool = (signed char)pool;
    return set;
}

// The call site's entry in the map of its caller.
static __forceinline tagVirtualCalleeMapEntry &EntryOf(tagCALLGRAPHNODE *node, unsigned site)
{
    return node->sites[site - node->firstSite];
}

// More functions than the map lists may be called at the site.
static __forceinline void MarkOpen(tagCALLGRAPHNODE *node, unsigned site)
{
    tagVirtualCalleeMapEntry *entry = &node->sites[site - node->firstSite];
    __assume(entry != 0);
    entry->flags |= 1;
}

void __fastcall ECGBuildVirtualCalleeMap(tagCALLGRAPHNODE *node, WorkList &worklist,
                                        tagBV *bv, VirtualCall *&vcalls)
{
    if (!(node->flags & 4))
        return;

    node->flags |= 2;
    tagBV *live = NewSet(GraphPool);
    tagBV *targets = NewSet(GraphPool);
    std::vector<TypeSystem::Vftable *, UTCPoolAllocator<8, TypeSystem::Vftable *> > tables;

    unsigned short site = node->firstSite;
    if (site != node->endSite) do {
        unsigned index = site;
        tagSYMBOL *symbol = EntryOf(node, index).symbol;
        long offset;
        if (!symbol || (offset = EntryOf(node, index).offset) == -1) {
            EntryOf(node, index).flags |= 1;
            continue;
        }
        tagRICHTYPE *type = TypeSystem::GetTypeWithId(EntryOf(node, index).type);
        if (!type) {
            type = ClassOf(symbol);
            if (type->kind != 9 && type->modifiers && type->modifiers->field_18) {
                MarkOpen(node, index);
                continue;
            }
            offset = 0;
        }
        TypeSystem::Vftable *table = TypeSystem::VftableAtOffset(type, offset);
        unsigned long slot = symbol->slot;
        bool outOfRange = !table || slot >= (unsigned long)(table->slots->end - table->slots->begin);
        if (TypeSystem::TypeIsOpen(type) || outOfRange) {
            MarkOpen(node, index);
            if (outOfRange)
                continue;
        }

        TypeSystem::VftableSlot *method = table->GetSlot(slot);
        do {
            tagSYMBOL *function = method->sym;
            SbvFreeList(live);
            tables.clear();
            TypeSystem::OverriddenOrInheritSet(table, slot, function, live, &tables, 0);
            SbvFreeList(targets);
            GetLiveAndDeadCallTargetSet(tables, bv, targets, function, type, offset, slot, node, index, vcalls);

            if (SbvCount(targets) > 5) {
                MarkOpen(node, index);
            } else {
                tagSBVNEXTPOS pos;
                for (unsigned long i = SbvNextEx(targets, &pos); i != -1; i = SbvNextEx(0, &pos)) {
                    tagSYMBOL *sym = TypeSystem::builder.value->LookUpSymbol(i);
                    tagCALLGRAPHNODE *callee = ECGGetFunctionSymbolNode(sym);
                    if (!callee)
                        MarkOpen(node, index);
                    else
                        ECGAddTemporaryVirtualCallee(node, callee, sym, site);
                }
            }

            tagSBVNEXTPOS pos;
            for (unsigned long i = SbvNextEx(targets, &pos); i != -1; i = SbvNextEx(0, &pos)) {
                tagCALLGRAPHNODE *callee = ECGGetFunctionSymbolNode(TypeSystem::builder.value->LookUpSymbol(i));
                if (callee && !(callee->flags_fc & 0xc))
                    ECGAddToWorkList(worklist, callee->symbol, 0);
            }
            method = method->next;
        } while (method);
    } while (++site != node->endSite);

    tables.clear();
    SbvFree(live);
    SbvFree(targets);
}
