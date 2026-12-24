// build: ltcg
// GSShadowPtrParams from gs.obj: copies the pointer parameters that an overrun could reach to protected locals.
#include "tuple.h"
#include "bottomup.h"

struct ShadowSym;
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;                 // 0x20
    char field_24[0x17];
    unsigned typeKind : 5;          // 0x3b
    unsigned field_3b_5 : 27;
};
#pragma pack(pop)
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;              // 0x04
    unsigned char kind;             // 0x08
    unsigned char field_9;
    unsigned char flags;            // 0x0a
    unsigned char field_b;
    tagSYM *equiv;                  // 0x0c
    char field_10[0x2c];
    int vulnerable;                 // 0x3c
    char field_40[0x24];
};
struct SymbolChunk {
    SymbolChunk *next;
    tagSYM *end;
    int field_8;
    tagSYM symbols[1];              // 0x0c
};
struct SymbolPool {
    char field_0[0x10];
    SymbolChunk *chunks;            // 0x10
};
struct tagBLOCK { char field_0[0x1c]; Tuple *first; };
struct Graph { tagBLOCK *first; };
struct tagFUNC {
    tagSYMBOL *symbol;              // 0x00
    tagSYMBOL *hiddenParam;         // 0x04
    Graph *graph;                   // 0x08
    char field_c[0xd8];
    unsigned madeCopy : 1;          // 0xe4
    unsigned field_e4_1 : 31;
};
struct tagMOD { char field_0[0x396]; unsigned char flags; };
struct ThreadState {
    char field_0[0x850];
    tagMOD *module;                 // 0x850
    char field_854[0xdca0 - 0x854];
    unsigned ptrType;               // 0xdca0, the bits of a TupleType
    char field_dca4[0xdcf4 - 0xdca4];
    int optimizing;                 // 0xdcf4
    char field_dcf8[0x11534 - 0xdcf8];
    SymbolPool *symbols;            // 0x11534
};
__declspec(thread) ThreadState tls_0;

class ValidateNoWorkerWrite {};
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

void LoRecordGSShadowFormalParams(tagFUNC *);
int GSIsPtrParamCandidateFunction(tagFUNC *);
void GSInitShadowParams(tagFUNC *, Tuple *);
void GSMarkParamCands(tagFUNC *, Tuple *, Tuple *);
void GSReplaceVulnerableAppearances(tagFUNC *, Tuple *, Tuple *);
void GSVisitAllAppearancesFwd(tagFUNC *, Tuple *, Tuple *, void (*)(tagFUNC *, Tuple *, Tuple *));
void GSPropagateVulnerable();
void GSCleanupShadowParams();
tagSYM *SSGetBESym(tagSYMBOL *);
tagSYM *SymMakeUserVar(tagSYMBOL *);

Tuple *MakeProtectedCopy(tagFUNC *, tagSYM *, Tuple *, Tuple *);
// Stands in for the real one (subq_1016e610.cpp), for what the link learns from it: it does not read its second
// parameter, and it stores through the last one without keeping the address.
__declspec(noinline) void GSMakeProtectedCopy(tagFUNC *func, Tuple *, tagSYM *sym, Tuple *leaf, Tuple *where,
                                              Tuple **copies)
{
    func->madeCopy = 1;
    Tuple *copy = MakeProtectedCopy(func, sym, leaf, where);
    if (!*copies)
        *copies = copy;
}

// The type kind of a symbol. The assertion after the read keeps it a value of its own, compared as a whole register.
static __forceinline unsigned TypeKindOf(tagSYMBOL *symbol)
{
    unsigned kind = symbol->typeKind;
    __assume(symbol != 0);
    return kind;
}

// @ 0x100967f0 forced 0,37,1,2,9,10,11,12,13,14,15,18,21,22,23,24,25,26,27,28,32,33,34,35,36,3,8,4,5,6,7,19,20,16,17,29,30/31
void GSShadowPtrParams(tagFUNC *func)
{
    int lastIsSpecial = func->symbol->flags & 0x40;
    func->madeCopy = 0;
    if (!tls_0.optimizing || FWvmSafe.value)
        return;
    for (SymbolChunk *chunk = tls_0.symbols->chunks; chunk; chunk = chunk->next) {
        for (tagSYM *sym = chunk->symbols; sym < chunk->end; ++sym) {
            if (sym->kind != 0x10 && (sym->field_b & 0x20))
                sym->flags |= 8;
        }
    }
    LoRecordGSShadowFormalParams(func);
    if (!(tls_0.module->flags & 1) || !GSIsPtrParamCandidateFunction(func))
        return;

    Tuple *entry = Tuple::FindNext(func->graph->first->first, 0x17);
    GSInitShadowParams(func, entry);
    GSVisitAllAppearancesFwd(func, entry, func->graph->first->first, GSMarkParamCands);
    GSPropagateVulnerable();
    for (Tuple *p = entry->parameters; p; p = p->next) {
        tagSYM *sym = p->sym->equiv;
        tagSYMBOL *symbol = sym->symbol;
        if (TypeKindOf(symbol) == 6 && !(symbol->flags & 0x40000000))
            sym->vulnerable = 0;
        if (lastIsSpecial && !p->next)
            sym->vulnerable = 0;
    }

    Tuple *where = entry->next;
    Tuple *copies = 0;
    for (Tuple *p = entry->parameters; p; p = p->next) {
        tagSYM *sym = p->sym->equiv;
        if (sym->vulnerable)
            GSMakeProtectedCopy(func, entry, sym, p, where, &copies);
    }
    if (func->hiddenParam && SSGetBESym(func->hiddenParam) &&
        SSGetBESym(func->hiddenParam)->equiv->vulnerable) {
        tagSYM *var = SymMakeUserVar(func->hiddenParam);
        Tuple *leaf = Tuple::MakeSym(0x4fc, *(TupleType *)&tls_0.ptrType, var);
        GSMakeProtectedCopy(func, entry, var, leaf, where, &copies);
    }
    if (func->madeCopy) {
        if (copies)
            Tuple::InsertBefore(where, copies);
        GSVisitAllAppearancesFwd(func, entry, where, GSReplaceVulnerableAppearances);
    }
    GSCleanupShadowParams();
}
