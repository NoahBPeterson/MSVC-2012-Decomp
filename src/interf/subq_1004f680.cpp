// build: ltcg /Ob1
// ItfSummarizeFuncInterf (interf.obj): after a function is compiled, records for its callers which parameters it
// dereferences, writes through and returns, and whether it touches memory that the parameters do not lead to.
#include "accessors.h"

extern "C" void _ReadWriteBarrier(void);        // makes the line be read again after its first store
#pragma intrinsic(_ReadWriteBarrier)

struct tagSBV;
struct tagBV {
    tagSBV *first;
    unsigned char pool;             // 0x04
};
struct tagSBVNEXTPOS {
    void *node;
    unsigned bits[2];
};
enum tagMEMPOOL { MEMPOOL_FUNC = 0, MEMPOOL_SUMMARY = 5, MEMPOOL_LOCAL = 9 };
struct tagBLOCK;
struct tagSYM;
struct tagCILMETASCOPE;
struct tagOOHASH;

class BottomUpInformation {
    char field_0[0x14];
    tagBV *ipNotGlobalParamsBv;     // 0x14
    tagBV *ipReturnedParamsBv;      // 0x18
    tagBV *ipKillDerefParamsBv;     // 0x1c
    tagBV *ipRefDerefParamsBv;      // 0x20
    char field_24[0x39 - 0x24];
    unsigned char ipNoUnknownKills : 1;     // 0x39
    unsigned char ipNoUnknownRefs : 1;
    unsigned char : 5;
    unsigned char ipNoGlobalStateMods : 1;
    unsigned char ipNoGlobalStateRefs : 1;  // 0x3a
    unsigned char : 7;

    bool CanWriteRealValue();
public:
    tagBV *get_ipNotGlobalParamsBv();
    tagBV *get_ipReturnedParamsBv();
    tagBV *get_ipKillDerefParamsBv();
    tagBV *get_ipRefDerefParamsBv();
    void set_ipReturnedParamsBv(tagBV *bv) { if (CanWriteRealValue()) ipReturnedParamsBv = bv; }
    void set_ipKillDerefParamsBv(tagBV *bv) { if (CanWriteRealValue()) ipKillDerefParamsBv = bv; }
    void set_ipRefDerefParamsBv(tagBV *bv) { if (CanWriteRealValue()) ipRefDerefParamsBv = bv; }
    void set_ipNoGlobalStateMods(bool value);
    void set_ipNoGlobalStateRefs(bool value);
    void set_ipNoUnknownKills(bool value);
    void set_ipNoUnknownRefs(bool value);
};

struct FuncSummary {
    char field_0[0x50];
    BottomUpInformation bottomUp;   // 0x50
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;                 // 0x20
    char field_24[0x3b - 0x24];
    unsigned baseType : 5;          // 0x3b
    unsigned : 27;
    char field_3f[0x58 - 0x3f];
    FuncSummary *summary;           // 0x58
    char field_5c[0x9e - 0x5c];
    unsigned memberToken;           // 0x9e
    char field_a2[0xaa - 0xa2];
    tagSYMBOL *field_aa;            // 0xaa
};
#pragma pack(pop)

// One of the memory locations that a pointer may lead to.
struct PasEntry {
    PasEntry *next;
    unsigned index;                 // 0x04
    tagBV *definitions;             // 0x08
};
struct PointsTo {
    tagBV *definitions;             // 0x00
    int field_4;
    PasEntry *entries;              // 0x08
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    char field_e[0x1c - 0xe];
    unsigned operandFlags;          // 0x1c: 0x100 volatile
    unsigned short line;            // 0x20
    char field_22[2];
    union {
        tagSYM *sym;                // 0x24
        unsigned setIndex;          // of an operand of kind 0xb
        struct {
            unsigned char noKills;  // 0x24, of an instruction: none that a caller could see
            unsigned char noRefs;   // 0x25
        };
    };
    unsigned pas;                   // 0x28
    Tuple *parameters;              // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34

    static tagSYMBOL *GetCallFeSym(Tuple *);
};

struct ParamInfo;
struct tagSYM {
    char field_0[4];
    tagSYMBOL *symbol;              // 0x04
    unsigned char kind;             // 0x08
    unsigned char flags;            // 0x09
    char field_a[2];
    tagSYM *base;                   // 0x0c
    int field_10;                   // 0x10
    char field_14[4];
    Tuple *definition;              // 0x18
    char field_1c[0x38 - 0x1c];
    PointsTo *pointsTo;             // 0x38
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                   // 0x1c
};
struct tagBLOCKS {
    tagBLOCK *first;
};
struct tagFUNC {
    tagSYMBOL *symbol;              // 0x00
    tagSYMBOL *returnAddress;       // 0x04
    tagBLOCKS *blocks;              // 0x08
    char field_c[0x48 - 0xc];
    int baseLine;                   // 0x48
};

struct Definition {                 // 0x18 bytes
    char field_0[8];
    tagBV *killed;                  // 0x08
    char field_c[4];
    Tuple *instr;                   // 0x10
    char field_14[4];
};

struct tagCILMETASCOPE {
    char field_0[0x34];
    tagOOHASH *types;               // 0x34
};
struct tagMOD {
    char field_0[0x2f4];
    tagCILMETASCOPE scope;          // 0x2f4
};
struct tagOONODE {
    char field_0[0x34];
    unsigned char flags;            // 0x34: 1 when it has a finalizer
};

struct ThreadState {
    char field_0[0x850 - 0x0];
    tagMOD *field_850;
    char field_854[0xdcb0 - 0x854];
    int field_dcb0;             // the current line, from the start of the file
    char field_dcb4[0xdcbc - 0xdcb4];
    int field_dcbc;             // the current line, from the start of the function
    char field_dcc0[0xdd00 - 0xdcc0];
    int field_dd00;
    char field_dd04[0xec28 - 0xdd04];
    Definition *field_ec28;
    unsigned field_ec2c;        // the first index of a set of locations
    char field_ec30[0xec5c - 0xec30];
    tagSYM *field_ec5c;
    char field_ec60[0xec68 - 0xec60];
    unsigned field_ec68;        // the first index that belongs to a symbol
    char field_ec6c[0xec84 - 0xec6c];
    tagBV *field_ec84;
    tagBV *field_ec88;
    char field_ec8c[0xec94 - 0xec8c];
    tagBV *field_ec94;
    tagBV *field_ec98;
    char field_ec9c[0xecd0 - 0xec9c];
    tagBV **field_ecd0;         // what each parameter leads to
    int field_ecd4;             // the number of parameters
    char field_ecd8[0x1073c - 0xecd8];
    int field_1073c;
    char field_10740[0x123f4 - 0x10740];
    int field_123f4;            // whether the module has metadata
};
// Defined here, not extern: the linked image then has it at offset 0, as the original has.
__declspec(thread) ThreadState tls_0;

char *getmem(unsigned, unsigned);
tagBV *BvAllocPbv(tagMEMPOOL);
void SbvSetBit(tagBV *, unsigned long);
unsigned char SbvTestBit(tagBV *, unsigned long);
unsigned char SbvAnyCommon(tagBV *, tagBV *);
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
void SbvFree(tagBV *);
tagSYM *SSGetBESym(tagSYMBOL *);
unsigned ItfGetDummyDefNo(tagSYM *);
unsigned ItfGetRealIndex(unsigned);
int ItfIsAggregatePasIndex(unsigned);
void ItfCheckConservAggregatePasIndex(unsigned, int *, int *);
void ItfComputeConservativeAggregatePasIndices(tagBV *);
void ItfCheckForDeadStorable(tagFUNC *, tagBV *);
int WpaSsrIsCtor(tagSYMBOL *);
int WpaIsCtorThisParam(tagFUNC *, Tuple *, tagSYM *);
unsigned IMetaGetClassFromMember(tagCILMETASCOPE *, unsigned);
unsigned long IMetaGetMemberFlags(tagCILMETASCOPE *, unsigned);
tagOONODE *ooFindType(tagOOHASH *, unsigned);

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
struct tagCALLGRAPHNODE;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;

// The bodies of the setters, from src/gs/realvalue.cpp and src/interf/bottomup.cpp and bottomupflags.cpp: with them
// c2 knows that CanWriteRealValue does not read `this`, and how a bool is passed.
__declspec(noinline) bool BottomUpInformation::CanWriteRealValue()
{
    return CGnodes.value != 0 && tls_0.field_dd00 == 0;
}
__declspec(noinline) void BottomUpInformation::set_ipNoGlobalStateMods(bool value)
{
    if (CanWriteRealValue())
        ipNoGlobalStateMods = value;
}
__declspec(noinline) void BottomUpInformation::set_ipNoGlobalStateRefs(bool value)
{
    if (CanWriteRealValue())
        ipNoGlobalStateRefs = value;
}
__declspec(noinline) void BottomUpInformation::set_ipNoUnknownKills(bool value)
{
    if (CanWriteRealValue())
        ipNoUnknownKills = value;
}
__declspec(noinline) void BottomUpInformation::set_ipNoUnknownRefs(bool value)
{
    if (CanWriteRealValue())
        ipNoUnknownRefs = value;
}

static __forceinline tagBV *NewBv(tagMEMPOOL pool)
{
    tagBV *bv = BvAllocPbv(pool);
    bv->pool = pool;
    return bv;
}

static __forceinline bool IsPointer(tagSYMBOL *symbol)
{
    unsigned type = symbol->baseType;
    return type == 3 || type == 0xc || type == 4;
}

// The mask is a value of its own, so that c2 keeps the `and` (docs/codegen.md, "Loops and conditions").
static __forceinline int IsRegister(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

CHECKED_READ(kind)
static __forceinline bool IsGlobal(tagSYM *sym)
{
    if (((volatile tagSYM *)sym)->kind == 7)
        return true;
    if (((volatile tagSYM *)sym)->kind == 8)
        return true;
    return false;
}
static __forceinline unsigned char Kind(Tuple *t) { unsigned char v = t->kind; __assume(t != 0); return v; }
static __forceinline unsigned short LineOf(Tuple *t) { unsigned short line = t->line; __assume(t != 0); return line; }
static __forceinline unsigned char NoKills(Tuple *t) { unsigned char v = t->noKills; __assume(t != 0); return v; }
static __forceinline unsigned char NoRefs(Tuple *t) { unsigned char v = t->noRefs; __assume(t != 0); return v; }
CHECKED_READ(killed)
CHECKED_READ(definition)

static __forceinline BottomUpInformation *Info(tagSYMBOL *symbol) { return &symbol->summary->bottomUp; }
static __forceinline BottomUpInformation *Known(tagSYMBOL *symbol)
{
    FuncSummary *summary = symbol->summary;
    __assume(summary != 0);
    return &summary->bottomUp;
}

// @ 0x1004f680 open 93% regalloc: whole body. The original keeps the thread block in edi and has symbol, the operands and the two flags of a parameter (bl, bh) in ebx; this build has them the other way round, with the flags on the stack. Forcing the thread block into edi, or counts entry=1000 fill with speed off, removes a third of the difference. Also left: the first loop has its test copied in front, and the last two setters get a movzx for their bool; fit does not prove it, and with registers and a profile searched 87 instructions still differ at best
void ItfSummarizeFuncInterf(tagFUNC *func, unsigned firstDef, unsigned endDef)
{
    Tuple *entry = func->blocks->first->first;
    while (entry->kind != 0x17)
        entry = entry->next;

    int number = func->returnAddress && SSGetBESym(func->returnAddress) ? 1 : 0;
    int count = number;
    int pointers = number;
    for (Tuple *p = entry->parameters; p; p = p->next) {
        if (IsPointer(p->sym->base->symbol))
            ++pointers;
        ++count;
    }

    tagSYMBOL *symbol = func->symbol;
    tagBV *summary = NewBv(MEMPOOL_SUMMARY);
    Info(symbol)->set_ipKillDerefParamsBv(summary);
    summary = NewBv(MEMPOOL_SUMMARY);
    Info(symbol)->set_ipRefDerefParamsBv(summary);
    summary = NewBv(MEMPOOL_SUMMARY);
    Info(symbol)->set_ipReturnedParamsBv(summary);

    tagBV *known = NewBv(MEMPOOL_LOCAL);
    int isCtor;
    tagBV *throughThis;
    if (tls_0.field_123f4) {
        isCtor = WpaSsrIsCtor(symbol);
        throughThis = NewBv(MEMPOOL_LOCAL);
    }

    tls_0.field_ecd4 = count;
    if (count > 0)
        tls_0.field_ecd0 = (tagBV **)getmem(MEMPOOL_FUNC, count * sizeof(tagBV *));
    for (int i = 0; i < tls_0.field_ecd4; ++i)
        tls_0.field_ecd0[i] = NewBv(MEMPOOL_FUNC);

    if (pointers) {
        if (number) {
            for (PasEntry *e = SSGetBESym(func->returnAddress)->pointsTo->entries; e; e = e->next) {
                SbvSetBit(known, e->index);
                SbvSetBit(tls_0.field_ecd0[0], ItfGetRealIndex(e->index));
            }
            SbvSetBit(Known(symbol)->get_ipKillDerefParamsBv(), 0);
            SbvSetBit(Known(symbol)->get_ipReturnedParamsBv(), 0);
            SbvSetBit(Known(symbol)->get_ipRefDerefParamsBv(), 0);
        }
        for (Tuple *p = entry->parameters; p; p = p->next, ++number) {
            tagSYM *param = p->sym->base;
            if (!IsPointer(param->symbol))
                continue;
            int isThis = 0;
            if (tls_0.field_123f4 && isCtor)
                isThis = WpaIsCtorThisParam(func, entry, param);
            if ((func->symbol->flags & 0x400) || (param->flags & 2) || param->base->field_10) {
                SbvSetBit(Known(symbol)->get_ipKillDerefParamsBv(), number);
                SbvSetBit(Known(symbol)->get_ipRefDerefParamsBv(), number);
                continue;
            }

            unsigned dummy = ItfGetDummyDefNo(param);
            unsigned char killed = 0, referenced = 0;
            if (SbvTestBit(tls_0.field_ec88, dummy))
                SbvSetBit(Known(symbol)->get_ipReturnedParamsBv(), number);
            if (SbvTestBit(tls_0.field_ec94, dummy)) {
                SbvSetBit(Known(symbol)->get_ipKillDerefParamsBv(), number);
                killed = 1;
            }
            if (SbvTestBit(tls_0.field_ec98, dummy)) {
                SbvSetBit(Known(symbol)->get_ipRefDerefParamsBv(), number);
                referenced = 1;
            }

            tagBV *definitions = param->pointsTo->definitions;
            if (Known(symbol)->get_ipNotGlobalParamsBv()
                && SbvTestBit(Known(symbol)->get_ipNotGlobalParamsBv(), number)) {
                if (!killed || !referenced) {
                    for (unsigned d = firstDef; d < endDef; ++d) {
                        if (Read_killed(&tls_0.field_ec28[d]) && SbvAnyCommon(Read_killed(&tls_0.field_ec28[d]), definitions)
                            && !SbvTestBit(definitions, d)) {
                            SbvSetBit(Known(symbol)->get_ipKillDerefParamsBv(), number);
                            SbvSetBit(Known(symbol)->get_ipRefDerefParamsBv(), number);
                            break;
                        }
                    }
                }
            } else {
                SbvSetBit(Known(symbol)->get_ipKillDerefParamsBv(), number);
                SbvSetBit(Known(symbol)->get_ipRefDerefParamsBv(), number);
            }

            // Every instruction that may define the parameter has to be a plain copy of it.
            tagSBVNEXTPOS pos;
            for (unsigned long d = SbvNextEx(definitions, &pos); d != (unsigned long)-1; d = SbvNextEx(0, &pos)) {
                Tuple *t = tls_0.field_ec28[d].instr;
                if (!t || NoRefs(t))
                    continue;
                if (t->opcode == 0x510) {
                    Tuple *src = t->src;
                    if (IsRegister(src) && Read_definition(src->sym)) {
                        Tuple *from = Read_definition(src->sym);
                        if (from->opcode == 0x52c && from->src->kind == 2 && from->src->sym == param)
                            continue;
                    }
                }
                definitions = 0;
                break;
            }

            if (definitions) {
                for (PasEntry *e = param->pointsTo->entries; e; e = e->next) {
                    SbvSetBit(known, e->index);
                    if (tls_0.field_123f4 && isThis)
                        SbvSetBit(throughThis, e->index);
                    SbvSetBit(tls_0.field_ecd0[number], ItfGetRealIndex(e->index));
                }
                if (tls_0.field_ec5c) {
                    for (PasEntry *e = tls_0.field_ec5c->pointsTo->entries; e; e = e->next) {
                        if (SbvAnyCommon(definitions, e->definitions)) {
                            SbvSetBit(known, e->index);
                            if (tls_0.field_123f4 && isThis)
                                SbvSetBit(throughThis, e->index);
                            SbvSetBit(tls_0.field_ecd0[number], ItfGetRealIndex(e->index));
                        }
                    }
                }
            }
        }
    }
    ItfComputeConservativeAggregatePasIndices(known);

    int unknownKills = 0, unknownRefs = 0, globalKills = 0, globalRefs = 0;
    if (tls_0.field_123f4) {
        unsigned token = func->symbol->memberToken;
        unsigned type = IMetaGetClassFromMember(&tls_0.field_850->scope, token);
        if (isCtor) {
            if (ooFindType(tls_0.field_850->scope.types, type)->flags & 1)
                unknownKills = 1;
            else
                ItfCheckForDeadStorable(func, throughThis);
        }
        if ((IMetaGetMemberFlags(&tls_0.field_850->scope, token) & 0x10) && (type & 0xffffff))
            unknownKills = 1;
    }

    for (Tuple *t = func->blocks->first->first; t; t = t->next) {
        if (!(t->flags & 1))
            continue;
        tls_0.field_dcbc = t->line;
        _ReadWriteBarrier();
        if (LineOf(t))
            tls_0.field_dcb0 = LineOf(t) + func->baseLine;
        if (t->opcode == 0x58d) {
            do
                t = t->next;
            while (t->opcode != 0x58d);
            continue;
        }
        if (Kind(t) == 0xe) {
            tagSYMBOL *callee = Tuple::GetCallFeSym(t);
            if (callee == symbol)
                continue;
            if (tls_0.field_1073c == 1 && callee && callee == symbol->field_aa)
                continue;
        }
        if (!NoKills(t) && (!globalKills || !unknownKills)) {
            for (Tuple *o = t->dst; o; o = o->next) {
                unsigned pas;
                if (o->kind == 6) {
                    if (o->operandFlags & 0x100)
                        unknownKills = 1;
                    pas = o->pas;
                } else if (o->kind == 0xb) {
                    pas = o->setIndex;
                } else {
                    if (o->kind == 2) {
                        if (o->operandFlags & 0x100)
                            unknownKills = 1;
                        if (IsGlobal(o->sym))
                            globalKills = 1;
                    }
                    continue;
                }
                if (pas < tls_0.field_ec68) {
                    unknownKills = 1;
                } else if (pas >= tls_0.field_ec2c) {
                    if (ItfIsAggregatePasIndex(pas)) {
                        int unknown, global;
                        ItfCheckConservAggregatePasIndex(pas, &unknown, &global);
                        if (unknown)
                            unknownKills = 1;
                        if (global)
                            globalKills = 1;
                    } else if (!SbvTestBit(known, pas)) {
                        unknownKills = 1;
                    } else if (SbvTestBit(tls_0.field_ec84, pas)) {
                        globalKills = 1;
                    }
                }
            }
        }
        if (!NoRefs(t) && (!globalRefs || !unknownRefs)) {
            for (Tuple *o = t->src; o; o = o->next) {
                unsigned pas;
                if (o->kind == 6) {
                    if (o->operandFlags & 0x100)
                        globalKills = 1;
                    pas = o->pas;
                } else if (o->kind == 0xb) {
                    pas = o->setIndex;
                } else {
                    if (o->kind == 2) {
                        if (o->operandFlags & 0x100)
                            globalKills = 1;
                        if (IsGlobal(o->sym))
                            globalRefs = 1;
                    }
                    continue;
                }
                if (pas < tls_0.field_ec68) {
                    unknownRefs = 1;
                } else if (pas >= tls_0.field_ec2c) {
                    if (ItfIsAggregatePasIndex(pas)) {
                        int unknown, global;
                        ItfCheckConservAggregatePasIndex(pas, &unknown, &global);
                        if (unknown)
                            unknownRefs = 1;
                        if (global)
                            globalRefs = 1;
                    } else if (!SbvTestBit(known, pas)) {
                        unknownRefs = 1;
                    } else if (SbvTestBit(tls_0.field_ec84, pas)) {
                        globalRefs = 1;
                    }
                }
            }
        }
    }

    SbvFree(known);
    if (tls_0.field_123f4)
        SbvFree(throughThis);
    Info(symbol)->set_ipNoGlobalStateMods(!unknownKills && !globalKills);
    Info(symbol)->set_ipNoGlobalStateRefs(!unknownRefs && !globalRefs);
    Info(symbol)->set_ipNoUnknownKills(!unknownKills);
    Info(symbol)->set_ipNoUnknownRefs(!unknownRefs);
    tls_0.field_dcbc = 0;
}
