// Build per-function interference and points-at information.
#include "tuple.h"
#include "context.h"

struct tagSYM {
    char pad_0[8];
    unsigned char kind;
    unsigned char flags;
    unsigned char flags2;
    char pad_b[0x59];
};
struct SymChunk {
    SymChunk *next;
    tagSYM *end;
    char pad_8[4];
    tagSYM symbols[1];
};
struct tagBESYMTAB {
    char pad_0[0x10];
    SymChunk *head;
};
struct BottomUpInformation {
    void set_ipSafeGlobalNotKilled(bool value);
    void set_ipSafeGlobalNotRefd(bool value);
    void set_ipNoUnknownKills(bool value);
    void set_ipNoUnknownRefs(bool value);
    void set_ipNoGlobalStateMods(bool value);
    void set_ipNoGlobalStateRefs(bool value);
};
struct FunctionInfo {
    char pad_0[0x50];
    BottomUpInformation bottomUp;
};
struct tagSYMBOL {
    char pad_0[0x58];
    FunctionInfo *info;
};
struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;
};
struct tagFUNC {
    tagSYMBOL *sym;
    char pad_4[4];
    tagBLOCK **blocks;
    char pad_c[0xd8];
    unsigned flags;
};
struct tagBV {
    void *head;
    signed char pool;
};
struct RemovedTuple {
    RemovedTuple *next;
    Tuple *tuple;
};
struct PriorPas {
    char pad_0[4];
    void *field_4;
};
// The current symbol has an unaligned pointer at 0xb2.
#pragma pack(push, 1)
struct CurrentSymbol {
    char pad_0[0xb2];
    PriorPas *prior;
};
#pragma pack(pop)

struct DEFINFO;
struct tagFUNCINTERF;
struct tagBLOCKLIST;
struct tagSETJMPLIST;
enum tagMEMPOOL { PERMANENT = 0, INTERF = 8, TEMP = 9 };
struct tagCALLGRAPHNODE;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;

void __fastcall WpaBottomUpLocalProcessFunc(tagFUNC *);
void __fastcall ItfRepairScopes(tagFUNC *);
void __fastcall ItfInlineAssumptions(tagFUNC *);
void __fastcall freemem(tagMEMPOOL);
char *__fastcall getmem(unsigned, unsigned);
unsigned __fastcall ComputeAddressTaken(tagFUNC *, Tuple *);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL);
void __fastcall SbvFree(tagBV *);
unsigned __fastcall EnumerateLocalSyms(tagBV *, tagBV *);
tagBV *__fastcall SbvCreateFrom(tagBV *);
void __fastcall SbvMinus(tagBV *, tagBV *);
tagBLOCKLIST *__fastcall SetjmpGenAndKill(tagBLOCK *, unsigned, tagBV *, tagSYM **, tagBV *);
void __fastcall GrgPropagateSetsForwards(tagFUNC *, int);
void __fastcall GrgPropagateSetsBackwards(tagFUNC *);
tagSETJMPLIST *__fastcall GetSetjmpLiveness(tagBLOCKLIST *, tagBV *, unsigned, tagSYM **);
tagFUNCINTERF *__fastcall GetFuncSetjmpInterf(tagBLOCK *, tagSETJMPLIST *, unsigned, tagBV *,
                                             tagBV *, tagSYM **, tagBV *);
void __fastcall InsertGlobalDummyDefs(tagFUNC *);
unsigned __fastcall AllocateSymAliasInfoStructs(int);
void __fastcall InsertRestrictUserVarEntryDefs(tagFUNC *);
void __fastcall MergeAliasedSyms(tagFUNC *);
unsigned __fastcall EnumerateDefinitions(Tuple *, unsigned);
DEFINFO *__fastcall ComputeReachingDefs(tagFUNC *, unsigned, unsigned);
unsigned __fastcall ComputeReachesAndAliases(tagFUNC *, tagBLOCK *, unsigned);
void __fastcall ComputeDefAliasesClosure(unsigned, unsigned);
void __fastcall RemoveAddressTrackableLocals();
void __fastcall ComputePointsAtSets(unsigned, unsigned, unsigned, unsigned);
void __fastcall AddSetjmpPointsAtSets(tagSETJMPLIST *, tagFUNCINTERF *, unsigned);
void __fastcall ItfFlagParamsGoingGlobal(tagFUNC *, unsigned, unsigned);
void __fastcall ItfSummarizeFuncInterf(tagFUNC *, unsigned, unsigned);
void __fastcall MapPointsAtSets(Tuple *, unsigned, unsigned);
void __fastcall BuildPasTypeTables();
void __fastcall BuildPASLists();
void __fastcall ItfOutlineAssumptions(tagFUNC *);
void __fastcall ItfRemoveScopes(tagFUNC *);
void __fastcall ItfCSERefineInfo(tagFUNC *);

static __forceinline tagBV *NewVector(tagMEMPOOL pool)
{
    tagBV *set = BvAllocPbv(pool);
    set->pool = (signed char)pool;
    return set;
}

// @ 0x10052840 forced 0,6,7,8,22,24,25,27,28,29,30,32,33,34,35,37,38,40,1,5,2,3,4,39,23,31,26,36/9,10,11,12,13,14,15,16,17,18,19,20,21; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; conv ?ComputePointsAtSets@@YIXIIII@Z dead=1; conv ?GetFuncSetjmpInterf@@YIPAUtagFUNCINTERF@@PAUtagBLOCK@@PAUtagSETJMPLIST@@IPAUtagBV@@2PAPAUtagSYM@@2@Z dead=4; reg _next$1 ecx; reg _next$2 ecx; cse L11#10 off
void __fastcall ItfBuildInterference(tagFUNC *func)
{
    WpaBottomUpLocalProcessFunc(func);
    for (SymChunk *chunk = tlsContext.symtab->head; chunk; chunk = chunk->next) {
        for (tagSYM *sym = chunk->symbols; sym < chunk->end; ++sym) {
            if (sym->kind != 0x10) {
                sym->flags &= ~8;
                sym->flags2 &= ~2;
            }
        }
    }
    if (((CurrentSymbol *)tlsContext.funcSymbol)->prior && ((CurrentSymbol *)tlsContext.funcSymbol)->prior->field_4) {
        for (Tuple *t = (*func->blocks)->first; t; t = t->next) {
            if (t->flags & TUPLE_IS_INSTR) {
                Tuple *next;
                for (Tuple *src = t->src; src; src = next) {
                    next = src->next;
                    if (src->kind == KIND_PAS)
                        Tuple::UnlinkSrc(t, src);
                }
                for (Tuple *dst = t->dst; dst; dst = next) {
                    next = dst->next;
                    if (dst->kind == KIND_PAS)
                        Tuple::UnlinkDst(t, dst);
                }
            }
        }
    }
    ItfRepairScopes(func);
    tlsContext.tls_ebcc = 0;
    ItfInlineAssumptions(func);
    freemem(INTERF);
    freemem(TEMP);
    tlsContext.mergeAliases = 0;
    tlsContext.unknownEffect = 0;
    tlsContext.hasBarrier = 0;
    tlsContext.tls_ecec = 0;
    tlsContext.leafPasMerge = (func->flags & 0x800) == 0;

    unsigned taken = ComputeAddressTaken(func, (*func->blocks)->first);
    tlsContext.tls_ec48 = 3 * taken + 7;
    tlsContext.lastAddressPas = tlsContext.tls_ec48 - 1;
    tlsContext.modeTwo = NewVector(TEMP);
    tlsContext.modeOne = NewVector(TEMP);
    tlsContext.tls_ec8c = NewVector(TEMP);
    tlsContext.tls_ecf0 = NewVector(PERMANENT);

    // The later use repeats the 0x800 guard and assumes the bit stays fixed for the pass.
    tagSETJMPLIST *jumps;
    tagFUNCINTERF *interference;
    if (func->flags & 0x800) {
        tagBV *locals = NewVector(TEMP);
        tagBV *all = NewVector(TEMP);
        unsigned count = EnumerateLocalSyms(locals, all);
        tagBV *rest = SbvCreateFrom(all);
        SbvMinus(rest, locals);
        tagSYM **syms = (tagSYM **)getmem(INTERF, count * sizeof(tagSYM *));
        tagBLOCKLIST *blocks = SetjmpGenAndKill(*func->blocks, count, locals, syms, rest);
        GrgPropagateSetsForwards(func, 0);
        GrgPropagateSetsBackwards(func);
        jumps = GetSetjmpLiveness(blocks, locals, count, syms);
        // The fifth argument's stack slot is unused by the linked callee.
        interference = GetFuncSetjmpInterf(*func->blocks, jumps, count, locals, all, syms, rest);
        SbvFree(locals);
        SbvFree(all);
        SbvFree(rest);
    }

    tlsContext.safePas = tlsContext.tls_ec48++;
    tlsContext.volatileSet = tlsContext.tls_ec48++;
    tlsContext.tls_ec68 = tlsContext.tls_ec48;
    InsertGlobalDummyDefs(func);
    unsigned symbols = AllocateSymAliasInfoStructs(tlsContext.mergeAliases);
    InsertRestrictUserVarEntryDefs(func);
    if (tlsContext.mergeAliases)
        MergeAliasedSyms(func);

    tlsContext.firstIndirect = tlsContext.tls_ec48;
    unsigned defs = EnumerateDefinitions((*func->blocks)->first, symbols);
    ((DEFINFO *&)tlsContext.pasDefinitions) = ComputeReachingDefs(func, symbols, defs);
    tlsContext.tls_ec78 = getmem(INTERF, tlsContext.firstIndirect * sizeof(unsigned));
    tlsContext.tls_ec58 = 0;
    tlsContext.tls_ec5c = 0;
    tlsContext.defCount = defs;
    tlsContext.volatileSymbolPas = 0;
    if (CGnodes.value && !tlsContext.tls_dd00) {
        tlsContext.pasInterf = NewVector(TEMP);
        tlsContext.tls_ec90 = 3;
        tlsContext.tls_ec94 = NewVector(TEMP);
        tlsContext.tls_ec98 = NewVector(TEMP);
    }
    tlsContext.symSets = NewVector(PERMANENT);
    tlsContext.tls_ebfc = NewVector(PERMANENT);
    tlsContext.activeSymSets = NewVector(PERMANENT);
    tlsContext.tls_ecf8 = NewVector(TEMP);
    tlsContext.tls_ecfc = NewVector(PERMANENT);

    unsigned reaches = ComputeReachesAndAliases(func, *func->blocks, taken);
    tlsContext.lower = reaches;
    ComputeDefAliasesClosure(symbols, defs);
    RemoveAddressTrackableLocals();
    unsigned pasBase = tlsContext.tls_ec48;
    tlsContext.tls_eca4 = pasBase;
    tlsContext.tls_ecac = pasBase;
    unsigned symBase = tlsContext.symCount;
    tlsContext.tls_eca8 = symBase;
    tlsContext.tls_ecb0 = symBase;
    tlsContext.tls_ec48 += 16;
    tlsContext.symCount += 16;
    tlsContext.tls_ec84 = NewVector(PERMANENT);
    // The linked ComputePointsAtSets reads its first and two stack arguments only.
    ComputePointsAtSets(reaches, defs, symbols, tlsContext.symCount);
    if (func->flags & 0x800)
        AddSetjmpPointsAtSets(jumps, interference, tlsContext.symCount);

    tlsContext.paramCount = 0;
    if (CGnodes.value && !tlsContext.tls_dd00) {
        if (!tlsContext.mergeAliases) {
            ItfFlagParamsGoingGlobal(func, symbols, defs);
            ItfSummarizeFuncInterf(func, symbols, defs);
            tlsContext.tls_ebcc = 1;
        } else {
            func->sym->info->bottomUp.set_ipSafeGlobalNotKilled(false);
            func->sym->info->bottomUp.set_ipSafeGlobalNotRefd(false);
            func->sym->info->bottomUp.set_ipNoUnknownKills(false);
            func->sym->info->bottomUp.set_ipNoUnknownRefs(false);
            func->sym->info->bottomUp.set_ipNoGlobalStateMods(false);
            func->sym->info->bottomUp.set_ipNoGlobalStateRefs(false);
        }
        SbvFree(tlsContext.pasInterf);
        tlsContext.pasInterf = 0;
        SbvFree(tlsContext.tls_ec94);
        tlsContext.tls_ec94 = 0;
        SbvFree(tlsContext.tls_ec98);
        tlsContext.tls_ec98 = 0;
    }

    MapPointsAtSets((*func->blocks)->first, tlsContext.tls_ec48, tlsContext.firstIndirect);
    BuildPasTypeTables();
    BuildPASLists();
    while (tlsContext.tls_ec80) {
        Tuple::Remove(tlsContext.tls_ec80->tuple, 0);
        tlsContext.tls_ec80 = tlsContext.tls_ec80->next;
    }
    freemem(INTERF);
    freemem(TEMP);
    ItfOutlineAssumptions(func);
    ItfRemoveScopes(func);
    tlsContext.hasPas = 1;
    ItfCSERefineInfo(func);
}
