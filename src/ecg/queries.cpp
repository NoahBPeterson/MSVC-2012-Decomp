// Extended call graph: virtual call sites and types entering the program.
#include "tuple.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include "ip-analysis.h"
#include <string.h>

struct TypeModifier {
    unsigned flags;
    TypeModifier *next;
};

struct tagRICHTYPE {
    unsigned field_0;
    unsigned char kind;
    char field_5[0xb];
    TypeModifier *modifiers;
    tagRICHTYPE *base;
};

struct tagVirtualCalleeMapEntry {
    unsigned typeId;
    unsigned field_4;
    tagSYMBOL *function;
    char field_c[8];
    unsigned flags;
};

struct tagCALLGRAPHNODE {
    char field_0[0xb3];
    unsigned char flags;
    char field_b4[0x40];
    unsigned short firstSite, endSite;
    union {
        tagVirtualCalleeMapEntry *sites;
        tagSYMBOL *target;
    };
};

#pragma pack(push, 1)
struct tagSYMBOL {
    unsigned field_0;
    const char *name;
    char field_8[0x20];
    unsigned long id;
    unsigned field_2c;
    tagRICHTYPE *type;
    unsigned char kind;
    char field_35[6];
    unsigned flags;
    char field_3f[0x11];
    unsigned char functionKind;
    char field_51[7];
    tagCALLGRAPHNODE *node;
};
#pragma pack(pop)

struct tagSYM {
    char field_0[0xc];
    struct Binding {
        unsigned field_0;
        tagSYMBOL *symbol;
    } *binding;
};

namespace TypeSystem {
tagRICHTYPE *GetTypeWithId(unsigned);
struct VftableSlot;
class Vftable {
    unsigned field_0;
    struct Slots {
        VftableSlot **begin, **end;
    } *slots;
public:
    VftableSlot *GetSlot(unsigned long);
};

// @ 0x10054180 forced 0,1,2,4,3
VftableSlot *Vftable::GetSlot(unsigned long index)
{
    Slots *table = slots;
    if (!table || index >= (unsigned long)(table->end - table->begin))
        return 0;
    _ReadWriteBarrier(); // Reload begin after checking the slot index.
    return table->begin[index];
}
}

tagRICHTYPE *ClassOf(tagSYMBOL *);
void ECGUniqueizeVirtualCallees(tagCALLGRAPHNODE *, unsigned short);
void ECGSynthesizeTypeForVirtualFunction(tagSYMBOL *, tagRICHTYPE *);
tagRICHTYPE *ECGInvasionAnalysisGetInvadingTypeClosure(tagRICHTYPE *, tagBV *, int);
void ECGGetInvadingTypesFromEntryType(tagRICHTYPE *, tagBV *,
    tagRICHTYPE *(__fastcall *)(tagRICHTYPE *, tagBV *, int));

// @ 0x101904f0 forced 0,2,1
tagRICHTYPE *ECGGetBaseAggregateType(tagVirtualCalleeMapEntry &entry)
{
    tagSYMBOL *function = entry.function;
    tagRICHTYPE *type = TypeSystem::GetTypeWithId(entry.typeId);
    return type ? type : ClassOf(function);
}

// @ 0x101acc90 exact
void ECGAddUnknownVirtualCallee(tagCALLGRAPHNODE *node, unsigned short site)
{
    tagVirtualCalleeMapEntry *entry = &node->sites[site - node->firstSite];
    entry->flags |= 1;
}

// @ 0x100fcc40 forced 0,4,1,2,3; frame align pad
void ECGUniqueizeVirtualCallees(tagCALLGRAPHNODE *node)
{
    if (node->flags & 2)
        for (unsigned short i = node->firstSite; i != node->endSite; ++i)
            ECGUniqueizeVirtualCallees(node, i);
}

// @ 0x100fd270 forced 0,1,4,2,3
tagCALLGRAPHNODE *ECGGetFunctionSymbolNode(tagSYMBOL *function)
{
    tagCALLGRAPHNODE *node = function->node;
    if (node) {
        if (!(node->flags & 8))
            return node;
        return node->target->node;
    }
    return 0;
}

// @ 0x100718c0 exact
int IsConstructor(tagSYMBOL *function)
{
    return (function->functionKind & 0x7f) == 1;
}

// @ 0x1019fb40 forced 0,2,3,1
int ECGIsVftableSymbol(tagSYMBOL *symbol)
{
    if (!symbol->name)
        return 0;
    return !strncmp(symbol->name, "??_7", 4);
}

// @ 0x1019fb10 forced 0,2,1,3,4,5,6
int ECGIsVftableSettingInstruction(Tuple *t)
{
    if (!(t->flags & TUPLE_IS_INSTR))
        return 0;
    if (t->opcode != 0x510)
        return 0;
    Tuple *src = t->src;
    if (src->kind != 3)
        return 0;
    tagSYMBOL *symbol = src->sym->binding->symbol;
    if (!symbol)
        return 0;
    return ECGIsVftableSymbol(symbol);
}

// @ 0x1018aba0 forced 0,4,5,1,2,3
tagRICHTYPE *ECGGetTupleType(Tuple *t)
{
    if (t->kind == 2 && t->sym) {
        tagSYMBOL *symbol = t->sym->binding->symbol;
        if (symbol && symbol->type)
            return symbol->type;
    }
    // The rich type overlays the line number on operands.
    return *(tagRICHTYPE **)&t->line;
}

// @ 0x101b2f80 forced 0,6,7,9,10,1,4,2,3,5,8
int ECGTypeIsPointerOrReferenceType(tagRICHTYPE *type)
{
    while (type->kind == 5) {
        for (TypeModifier *m = type->modifiers; m; m = m->next)
            if (m->flags & 0x40)
                return 1;
        type = type->base;
    }
    return type->kind == 7;
}

// @ 0x10053420 forced 0,2,1; frame align pad
int EntryFilterFunction(tagSYMBOL *function, tagRICHTYPE *type)
{
    if (!function->type)
        ECGSynthesizeTypeForVirtualFunction(function, type);
    return 1;
}

// @ 0x10052ea0 exact
void ECGGetInvadingTypesFromEntryPoint(tagSYMBOL *entry, tagBV *types)
{
    if (entry->type)
        ECGGetInvadingTypesFromEntryType(entry->type, types, ECGInvasionAnalysisGetInvadingTypeClosure);
}

struct CatchInfo {
    char field_0[0x14];
    tagSYMBOL *exception;
};

// @ 0x101ac5c0 forced 0,3,1,2; frame align pad
void ECGGetInvadingTypesFromCatch(Tuple *t, tagBV *types)
{
    tagSYMBOL *exception = (*(CatchInfo **)t->field_3c)->exception;
    if (exception && exception->type)
        ECGInvasionAnalysisGetInvadingTypeClosure(exception->type, types, 1);
}

template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> g_103e7290; // invading types
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> g_103e72a0; // entry points
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> g_103e72a4; // address-taken functions
void SbvOr(tagBV *, tagBV *);
void SbvSetBit(tagBV *, unsigned long);
void walk_syms_with_context(int, void *, void (__fastcall *)(void *, tagSYMBOL *));
void sub_1005f240(void *, tagSYMBOL *);

// @ 0x101a0bf0 exact
void ECGInvasionAnalysisProcessGlobals()
{
    tagBV *types = BvAllocPbv((tagMEMPOOL)8);
    types->pool = 8;
    walk_syms_with_context(0, types, sub_1005f240);
    SbvOr(g_103e7290.value, types);
}

// @ 0x10136210 forced 0,2,1
void ECGAddEntryPoint(tagSYMBOL *entry)
{
    if (!g_103e72a0.value) {
        tagBV *entries = BvAllocPbv((tagMEMPOOL)0x12);
        entries->pool = 0x12;
        g_103e72a0.value = entries;
    }
    SbvSetBit(g_103e72a0.value, entry->id);
}

// @ 0x10071500 forced 0,1,4,2,3; frame align pad
void ECGMarkAddressTakenFunction(tagSYMBOL *symbol)
{
    if ((symbol->kind == 4 || symbol->kind == 0xe) && (symbol->flags & 0x8000))
        SbvSetBit(g_103e72a4.value, symbol->id);
}

extern AccessControlled<unsigned __int64, ValidateNoWorkerWrite> g_103e72a8; // analysis complexity

// @ 0x101b3100 forced 0,1,3,2
int ECGComplexityExceedsThreshold()
{
    return g_103e72a8.value > 100000000;
}
