// c2 17.00.61030: the back-end symbol table's initialisation (sym.obj), the walk that
// tracks which parameters and functions a function's tuples use (misc.obj), and the
// whole-program analysis entry for one function (wpatd.obj).
#include "tuple.h"

// A front-end symbol: only the fields these functions read.
struct tagSYMBOL {
    char field_0[0x20];
    unsigned field_20;          // 0x20  flags
    char field_24[0x34 - 0x24];
    unsigned char kind;         // 0x34
    char field_35[0x58 - 0x35];
    struct SymFlags *field_58;  // 0x58
};

// A symbol of the back-end symbol table, 0x64 bytes.
struct tagSYM {
    TupleType type;             // 0x00
    tagSYMBOL *symbol;          // 0x04  the front-end symbol
    unsigned char kind;         // 0x08
    unsigned char field_9;      // 0x09
    unsigned char field_a;      // 0x0a
    char field_b;               // 0x0b
    tagSYM *base;               // 0x0c
    tagSYM *next;               // 0x10
    char field_14[0x38 - 0x14];
    void *field_38;             // 0x38
    char field_3c[4];           // 0x3c
    void *field_40;             // 0x40
    char field_44[0x64 - 0x44];
};

// A block of 32 symbols whose keys follow each other.
struct tagSYMPOOL {
    tagSYMPOOL *next;           // 0x00
    tagSYM *free;               // 0x04  the first slot not handed out
    tagSYM *end;                // 0x08  one past the last slot
    tagSYM slots[32];           // 0x0c
};

struct tagBV;

// The symbol table of the function being compiled.
struct tagBESYMTAB {
    unsigned long nextKey;      // 0x00
    tagSYMPOOL **blocks;        // 0x04  the block of each 32 keys
    tagSYMPOOL **blocksEnd;     // 0x08
    tagSYMPOOL **blocksLimit;   // 0x0c
    tagSYMPOOL *firstPool;      // 0x10
    tagSYMPOOL *lastPool;       // 0x14
    tagSYMPOOL *framePool;      // 0x18
    tagSYMPOOL *globalPool;     // 0x1c
    tagSYMPOOL *hashPool;       // 0x20
    tagSYMPOOL *tempPool;       // 0x24
    tagSYMPOOL *otherPool;      // 0x28
    tagSYM *freeTemps;          // 0x2c
    tagSYM *freeFrame;          // 0x30
    tagSYM *freeGlobals;        // 0x34
    tagSYM *freeOther;          // 0x38
    tagSYM *dummy;              // 0x3c  the symbol with key 0
    tagBV *frameKeys;           // 0x40
    tagBV *globalKeys;          // 0x44
    tagBV *field_48;            // 0x48
};

// A sparse bit vector: its first chunk and the pool it was allocated from.
struct tagBV {
    void *head;                 // 0x00
    unsigned char pool;         // 0x04
};

// The compiling thread's state, at its own offsets in the thread block.
struct ThreadState {
    char field_0[0xdcf4];
    int ssaMode;                // 0xdcf4
    char field_dcf8[0xf5e0 - 0xdcf8];
    int paramUsed;              // 0xf5e0
    char field_f5e4[0x1073c - 0xf5e4];
    int pogoMode;               // 0x1073c
    char field_10740[0x11534 - 0x10740];
    tagBESYMTAB *symtab;        // 0x11534
};
extern __declspec(thread) ThreadState tls_0;

enum tagMEMPOOL { MPOOL_0 = 0, MPOOL_9 = 9 };

char *getmem(unsigned pool, unsigned size);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall SbvFreeList(tagBV *bv);
tagSYMPOOL *__fastcall SymAllocPool();
tagSYM *__fastcall SymAlloc(unsigned char kind);

// @ 0x10093940 open 96% regalloc: with `frame align pad` (it puts the pops at the end) and `reg t308 ecx` one thing is left: for blocksEnd = blocks the original loads the table to eax and copies it to ecx (mov eax, [symtab]; mov ecx, eax; mov eax, [eax+4]; mov [ecx+8], eax), ours loads it to ecx at once. About 30 spellings (accessors, __assume, unions, barriers, aliases, memcpy, a struct copy) did not give the copy
void __fastcall SymInit()
{
    tls_0.symtab = (tagBESYMTAB *)getmem(0, sizeof(tagBESYMTAB));
    tls_0.symtab->blocks = (tagSYMPOOL **)getmem(0, 0xfa0);
    tls_0.symtab->blocksEnd = tls_0.symtab->blocks;
    tls_0.symtab->blocksLimit = tls_0.symtab->blocks + 0xfa0 / sizeof(tagSYMPOOL *);
    tls_0.symtab->nextKey = 0;
    tls_0.symtab->firstPool = 0;
    tls_0.symtab->lastPool = 0;
    tls_0.symtab->framePool = SymAllocPool();
    tls_0.symtab->globalPool = SymAllocPool();
    tls_0.symtab->tempPool = SymAllocPool();
    tls_0.symtab->otherPool = SymAllocPool();
    tls_0.symtab->hashPool = 0;
    tls_0.symtab->freeTemps = 0;
    tls_0.symtab->freeFrame = 0;
    tls_0.symtab->freeGlobals = 0;
    tagBV *keys = BvAllocPbv(MPOOL_0);
    keys->pool = MPOOL_0;
    tls_0.symtab->globalKeys = keys;
    keys = BvAllocPbv(MPOOL_0);
    keys->pool = MPOOL_0;
    tls_0.symtab->field_48 = keys;
    keys = BvAllocPbv(MPOOL_0);
    keys->pool = MPOOL_0;
    tls_0.symtab->frameKeys = keys;
    tls_0.symtab->dummy = SymAlloc(4);
    tls_0.symtab->dummy->kind = 0x10;
    SbvFreeList(tls_0.symtab->frameKeys);
}

// A funclet descriptor and its info, reached through a funclet tuple's field_3c.
struct FuncletInfo {
    char field_0[0x34];
    tagFUNC *func;              // 0x34
};
struct Funclet {
    char field_0[4];
    FuncletInfo *info;          // 0x04
};
struct tagFLOWGRAPH;
struct tagFUNC {
    tagSYMBOL *symbol;          // 0x00
    int field_4;                // 0x04
    tagFLOWGRAPH *graph;        // 0x08
    char field_c[0xe4 - 0xc];
    unsigned field_e4;          // 0xe4
};
struct tagFLOWGRAPH {
    tagBLOCK *first;            // 0x00
    tagBLOCK *last;             // 0x04
};
struct tagBLOCK {
    tagBLOCK *next;             // 0x00
    char field_4[0x1c - 4];
    Tuple *first;               // 0x1c
    Tuple *last;                // 0x20
};

void __fastcall MscClearParamUsedAttrib(Tuple *t);

static __forceinline Funclet *GetFunclet(Tuple *t)
{
    return *(Funclet **)&t->field_3c;
}

// The symbol an operand names or goes through. The profile had the most frequent kind compared before
// the jump table; that comparison is written out here.
static __forceinline tagSYM *GetOperandSym(Tuple *s)
{
    unsigned kind = s->kind;
    if (kind != 1) {
        switch (kind) {
        case 1: case 2: case 3:
            break;
        case 5: case 6:
            return s->indirectSym;
        default:
            return 0;
        }
    }
    return s->sym;
}

// @ 0x100975f0 forced 0,1,2,3,4,8,9,10,11,12,13,14,15,16,17,18,5,6,7,19,20,21,22,23,24,25,26; counts entry=1000 fill L2=1/9 L6=1/99 L7=1/9 L9=1/9 L15=1/99 L11=1000/1 L16=1/1 L19=1/9 L23#1=1/9 L23#2=9/1 L24#1=1000/1 L24#2=1/1; prio _s$1 first; reg t312 eax
void __fastcall MscTrackParameterAndFunctionUsage(tagFUNC *func)
{
    if (!(func->field_e4 & 0x80000)) {
        Tuple *t = Tuple::FindNext(func->graph->first->first, 0x17);
        MscClearParamUsedAttrib(t);
    }
    for (Tuple *t = func->graph->first->first; t; t = t->next) {
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        if (t->kind == 0x17)
            continue;
        if (t->opcode == 0x579)
            MscTrackParameterAndFunctionUsage(GetFunclet(t)->info->func);
        int pass = 0;
        for (Tuple *s = t->src;; s = s->next) {
            if (!s) {
                if (pass++)
                    break;
                s = t->dst;
                if (!s)
                    break;
            }
            tagSYM *q = GetOperandSym(s);
            if (q && q->base->kind == 5) {
                if (pass == 1 && t->opcode == 0x577)
                    tls_0.paramUsed = 1;
                else
                    q->base->symbol->field_20 |= 0x100;
            }
        }
    }
}

// ---- wpatd.obj: WpaTDEnterFunc ----

// The descriptor at tagSYMBOL+0x58: inlining and range-analysis flags.
struct SymFlags {
    char field_0[0xb2];
    unsigned char field_b2;     // 0xb2
    char field_b3[0xfc - 0xb3];
    unsigned field_fc;          // 0xfc
};

struct tagSYMLIST;
struct tagBESYMLIST;

class ValidateNoWorkerWrite;
class ValidateNoWorkerAccess;
template <class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern AccessControlled<tagSYMLIST *, ValidateNoWorkerAccess> WpaEntryPointsBeingAddrTaken;
extern AccessControlled<tagBV *, ValidateNoWorkerAccess> WpaInitializedTrackableGlobals;

enum WPA_PHASE { WPA_PHASE_1 = 1 };

void __fastcall WpaTDCollectOriginallyRefdScalars(tagFUNC *func, Tuple *t, tagBV *refs);
int __fastcall WpaEntryIsTrackable(tagSYMBOL *symbol);
int __fastcall is_entrypoint_helper(tagSYMBOL *symbol, int);
void __fastcall WpaKillImplicitConstGlobs(tagSYMBOL *symbol, tagBV *bv);
void __fastcall SbvFree(tagBV *bv);
void __fastcall WpaInitialOptsAndSetup(tagFUNC *func, WPA_PHASE phase, int a3, int a4);
int __fastcall WpaSymCanBeRestrict(tagSYM *sym);
unsigned __fastcall SSSetIsWpaNoRestrict(tagSYMBOL *symbol, unsigned value);
void __fastcall OptFuncExpr(tagFUNC *func, int expr);
void __fastcall WpaTDEnterTupList(tagFUNC *func, Tuple *t, tagBESYMLIST **list);
void __fastcall WpaTDPrepareSSA(tagFUNC *func, tagBESYMLIST *list);
void __fastcall SsaOptimize(tagFUNC *func, int a, int b, int c, int d, int e, int f);
void __fastcall SsaPrunePhis(tagFUNC *func);
void __fastcall WpaTDCollectSSABasedInfo(tagFUNC *func, int a, int b, int c, int d);
void __fastcall WpaGenConstParamInfoUse(tagFUNC *func);
void __fastcall WpaGenConstGlobInfoUse(tagFUNC *func);
int __fastcall WpaSymbolIsListMember(tagSYMLIST *list, tagSYMBOL *symbol);
void __fastcall WpaGenEntryPointConstGlobInfoUse(tagFUNC *func, tagBV *bv);

void __fastcall WpaTDEnterFunc(tagFUNC *func);

