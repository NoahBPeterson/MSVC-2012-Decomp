// except.obj, p2symtab.obj and wpatd.obj pieces (batch 209).
// build: /EHs-c- /GS /Zc:wchar_t-
#include "tuple.h"

struct tagMOD;
struct tagSYMTAB;
struct tagCALLGRAPHNODE;
enum tagMEMPOOL;

// A basic block: its tuple range.
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *marker;            // 0x1c
    Tuple *last;              // 0x20
};

struct tagFLOWGRAPH {
    tagBLOCK *first;          // 0x00
    tagBLOCK *last;           // 0x04
};

// A symbol as the SEH code reads it: the label tuple's symbol carries the
// nesting level at 0x3b, and a tuple's src symbol its kind at 0x35.
#pragma pack(push, 1)
struct tagSYM {
    char field_0[0x35];
    unsigned char kind_35 : 8; // 0x35
    char field_36;
    Tuple *label;             // 0x37
    int level;                // 0x3b
};
#pragma pack(pop)

// The function's flags: the SEH preprocessing marks the one it has done.
struct FuncFlags {
    unsigned : 24;
    unsigned sehPreprocessed : 1;  // 0x1000000
};

struct tagFUNC {
    tagSYMBOL *symbol;        // 0x00
    int field_4;              // 0x04
    tagFLOWGRAPH *graph;      // 0x08
    char field_c[0xd8];       // 0x0c
    FuncFlags flags;          // 0xe4
};

// The SEH record a try/catch/leave tuple points at (Tuple::field_3c).
struct tagSEHINFO {
    tagSEHINFO *next;         // 0x00
    int handler;              // 0x04
    int opcode;               // 0x08
    int level;                // 0x0c
    char field_10[0x38];      // 0x10
    unsigned flags;           // 0x48
    char field_4c[0x24];      // 0x4c
    Tuple *field_70;          // 0x70
    Tuple *tuple;             // 0x74
};

// An entry of the current-scope stack kept in the thread block.
struct ScopeEntry {
    tagSEHINFO *info;         // 0x00
    ScopeEntry *next;         // 0x04
};

// A block of the debug-info pool allocator.
struct PooledMemoryAllocatorFreelist {
    PooledMemoryAllocatorFreelist *field_0;   // +0
    PooledMemoryAllocatorFreelist *next;      // +4
    unsigned char used;                      // +8
    unsigned char field_9;
    unsigned short field_a;
    unsigned size;                           // +0xc
};

// The thread block (per-thread compiler state), reached directly at TLS offset 0.
struct ThreadBlock {
    char field_0[0x690];
    PooledMemoryAllocatorFreelist pool0;  // 0x690
    char field_6a0[0x850 - 0x6a0];
    tagMOD *module;           // 0x850 the module whose symbols are walked
    int field_854;            // 0x854
    char field_858[0x58d8 - 0x858];
    int symIndex;             // 0x58d8 the symbol-table iterator's bucket
    tagSYMBOL *symCur;        // 0x58dc
    tagSYMTAB *symTab;        // 0x58e0
    char field_58e4[0xdbe4 - 0x58e4];
    int ehDepth;              // 0xdbe4 how many EH constructs are open
    Tuple *sehLabel;          // 0xdbe8
    ScopeEntry *scopes;       // 0xdbec the open scopes
    ScopeEntry *freeScopes;   // 0xdbf0
    char field_dbf4[0xdcf4 - 0xdbf4];
    int field_dcf4;           // 0xdcf4
    char field_dcf8[0xdd24 - 0xdcf8];
    void *field_dd24;         // 0xdd24
    char field_dd28[0xdd48 - 0xdd28];
    int level;                // 0xdd48
    char field_dd4c[0x1073c - 0xdd4c];
    int field_1073c;          // 0x1073c
    char field_10740[0x123f4 - 0x10740];
    int funcHasScopeExit;     // 0x123f4
};

// The same block seen from offset 8: some fields are reached through it.
struct Tls8 {
    char field_0[0xdbdc];
    int ehDepth;              // 0xdbdc, the 0xdbe4 of the block
    char field_dbe0[0xdd40 - 0xdbe0];
    int level;                // 0xdd40, the 0xdd48 of the block
    char field_dd44[0xf6fc - 0xdd44];
    tagSYMTAB *symtab;        // 0xf6fc, the current function's table
};

extern __declspec(thread) ThreadBlock tls_0;
extern __declspec(thread) Tls8 tls_8;

tagSYMBOL *__fastcall newlabel();
tagSEHINFO *__fastcall current_try();
tagSEHINFO *__fastcall new_tryinfo();
unsigned long __fastcall MapOpcode(unsigned long op);
Tuple *__fastcall SehCloneFinally(Tuple *t);
Tuple *__fastcall move_na_unwind(Tuple *t, Tuple **na);

static __forceinline unsigned char SymKind(tagSYM *sym)
{
    unsigned char kind = sym->kind_35;
    __assume(sym != 0);
    return kind;
}

static __forceinline tagSEHINFO *SehInfo(Tuple *t)
{
    __assume(t != 0);
    return *(tagSEHINFO **)&t->field_3c;
}

static __forceinline ScopeEntry *Scopes(ThreadBlock *block)
{
    __assume(block != 0);
    return block->scopes;
}

// Takes the innermost scope off the stack and puts its entry on the free list.
static __forceinline void PopScope()
{
    ScopeEntry *next = Scopes(&tls_0)->next;
    Scopes(&tls_0)->next = tls_0.freeScopes;
    tls_0.freeScopes = tls_0.scopes;
    tls_0.scopes = next;
}

// @ 0x101a1db0 forced 0,1,2,3,4,5,39,40,6,7,9,38,33,11,12,13,14,15,18,32,19,8,10,20,22,25,26,36,37,23,24/16,17,21,27,28,29,30,31,34,35; shrinkwrap off; reg t508 esi
void __fastcall preprocess_SEH(tagFUNC *func)
{
    Tuple *label;
    Tuple *na;
    tagBLOCK *last = func->graph->last;
    na = 0;
    Tuple *end = last->last;
    Tuple *t = func->graph->first->marker->next;
    label = 0;
    while (t != end) {
        Tuple *next = t->next;
        switch (t->kind) {
        case 0x11:  // a label reference
            if (SymKind(t->src->sym) == 0x47 && !func->flags.sehPreprocessed)
                next = move_na_unwind(t, &na);
            break;
        case 0x14:  // an EH instruction
            switch (t->opcode) {
            case 0x56d:  // try
                *(tagSEHINFO **)&t->field_3c = new_tryinfo();
                break;
            case 0x56e: {  // }
                tagSEHINFO *info = *(tagSEHINFO **)&t->field_3c;
                int flag = info && (info->flags & 1);
                *(tagSEHINFO **)&t->field_3c = current_try();
                PopScope();
                if (SehInfo(t)->handler == 2) {
                    tls_0.ehDepth--;
                    if (!flag && !tls_0.funcHasScopeExit)
                        next = SehCloneFinally(t);
                    SehInfo(t)->flags |= 1;
                }
                break;
            }
            case 0x58a:  // a catch the reader spells differently
                current_try()->flags |= 2;
                t->opcode = MapOpcode(0x56f);
                // falls into the catch
            case 0x56f:  // catch
                *(tagSEHINFO **)&t->field_3c = current_try();
                (*(tagSEHINFO **)&t->field_3c)->handler = 2;
                (*(tagSEHINFO **)&t->field_3c)->tuple = t;
                {
                    Tls8 *state = &tls_8;
                    __assume(state != 0);
                    state->ehDepth++;
                }
                break;
            case 0x573:  // a filter
                *(tagSEHINFO **)&t->field_3c = current_try();
                (*(tagSEHINFO **)&t->field_3c)->handler = 1;
                break;
            case 0x574:  // a leave
                *(tagSEHINFO **)&t->field_3c = current_try();
                break;
            }
            break;
        case 0x18:  // a scope start
            label = t;
            break;
        case 0x1a: {  // a label
            tagSEHINFO *info = current_try();
            int level;
            if (info) {
                level = info->level;
            } else {
                Tls8 *state = &tls_8;
                __assume(state != 0);
                level = state->level;
            }
            t->indirectSym->level = level;
            break;
        }
        }
        t = next;
    }
    Tuple *&sehLabel = tls_0.sehLabel;
    sehLabel = Tuple::MakeLabel(newlabel());
    sehLabel->indirectSym->level = tls_0.level;
    Tuple::InsertBefore(label, sehLabel);
}

// ---------------------------------------------------------------------------
// p2symtab.obj: walking the symbol table with a context and a visitor.

struct tagMOD {
    char field_0[4];
    int field_4;              // 0x04
    char field_8[0x10];
    int field_18;             // 0x18
    int field_1c;             // 0x1c
    char field_20[0x368];
    unsigned char field_388;  // 0x388
    char field_389[0xb];
    unsigned flags_394;       // 0x394
};

#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *next;          // 0x00
    char *name;               // 0x04
    tagMOD *module;           // 0x08
    char field_c[0x14];       // 0x0c
    unsigned flags;           // 0x20
    char field_24[0x10];      // 0x24
    unsigned char field_34;   // 0x34
    char field_35[0xa];       // 0x35
    unsigned char storageFlags; // 0x3f
    char field_40;            // 0x40
    unsigned char flags_41;   // 0x41
    char field_42[0x16];      // 0x42
    tagCALLGRAPHNODE *node;   // 0x58
    unsigned char flags_5c;   // 0x5c
    char field_5d[0x23];      // 0x5d
    tagSYMBOL *nextEentry;    // 0x80
    char field_84[0x2a];      // 0x84
    unsigned flags_ae;        // 0xae
};
#pragma pack(pop)

struct tagSYMTAB {
    tagSYMBOL *buckets[0x400];
};

extern tagSYMTAB Symtab0;

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
template<class T, class V> class RaceToWrite { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;

__declspec(noreturn) void __fastcall assert(const unsigned short *expr, int line);
tagSYMBOL *__fastcall foreach_ssr(tagSYMTAB *table, tagSYMBOL *sym);
void __fastcall ModWalkL2SymsWithContext(void *context, void (__fastcall *visit)(void *, tagSYMBOL *));
void __fastcall sub_1005ee40(void *context, tagSYMBOL *sym);
void __fastcall sub_1005efc0(void *context, tagSYMBOL *sym);
class StackPack {
    static void __fastcall unallocHelper(void *context, tagSYMBOL *sym);
    friend void __fastcall walk_syms_with_context(int all, void *context, void (__fastcall *visit)(void *, tagSYMBOL *));
};

static void __fastcall EmitSymbol(void *context, tagSYMBOL *sym);

namespace DebugInfoClasses {

struct Relocation {
    int kind;
    unsigned offset;
    tagSYMBOL *symbol, *target;
};

// A growable buffer with its storage inside the object (dbg/buffer.h).
template <class T, int N>
class Array {
public:
    T *data;                   // +0
    unsigned length;           // +4
    unsigned size;             // +8
    unsigned char ownsBuffer;  // +0xc
    unsigned char field_d[3];
    T storage[N];              // +0x10
    unsigned count;            // +0x10 + N*sizeof(T)
    __forceinline Array()
    {
        ownsBuffer = 0;
        length = 0;
        size = N * sizeof(T);
        data = storage;
        count = 0;
    }
    __forceinline ~Array()
    {
        if (ownsBuffer && data)
            ((PooledMemoryAllocatorFreelist *)data)[-1].used = 0;
    }
};

class DebugSSubsection {
public:
    int kind;                              // 0x04 (the vtable pointer is at 0)
    Array<unsigned char, 0x400> bytes;      // 0x08
    Array<Relocation, 16> relocations;      // 0x41c
    __forceinline DebugSSubsection(int type) : kind(type) {}
    __forceinline ~DebugSSubsection() {}
};

class DebugSSymbols : public DebugSSubsection {
public:
    __forceinline DebugSSymbols() : DebugSSubsection(0xf1) {}
    __forceinline ~DebugSSymbols() {}
    virtual void db_inlineSiteEnd();
    void db_symbol(tagSYMBOL *sym, bool flag);
};

class DebugSOptimizedCodeSymbols : public DebugSSymbols {
public:
    int field_530;                         // 0x530 not set here
    __forceinline DebugSOptimizedCodeSymbols() {}
    __forceinline ~DebugSOptimizedCodeSymbols() {}
};

class DebugSSectionWriter {
public:
    unsigned long EmitSection();
};

class V7DebugSSectionWriter : public DebugSSectionWriter {
    friend void __fastcall ::EmitSymbol(void *context, tagSYMBOL *sym);
private:
    void PadLastSubsection();
public:
    tagSYMBOL *section;                    // +0
    unsigned long AddSubsection(DebugSSubsection &subsection);
    void Reset(tagSYMBOL *section);
};

}  // namespace DebugInfoClasses

extern "C" tagSYMBOL *__fastcall DbgGetDebugSSectionForSymbol(tagSYMBOL *, int);

typedef void (__fastcall *Visitor)(void *, tagSYMBOL *);


// ---------------------------------------------------------------------------
// wpatd.obj: the top-down whole-program pass.

struct tagBV;

struct tagSYMLIST {
    tagSYMLIST *next;         // 0x00
    tagSYMBOL *sym;           // 0x04
};

struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;   // 0x00
    tagSYMBOL *symbol;        // 0x04
    tagSYMBOL *field_8;        // 0x08
    char field_c[0x1c];
    void *field_28;           // 0x28
    void *field_2c;           // 0x2c
    void *field_30;           // 0x30
    void *field_34;           // 0x34
    char field_38[0xc4];
    unsigned flags;           // 0xfc
};

class ValidateNoWorkerWrite;
class ValidateNoWorkerAccess;
class ValidateNoWorkerRead;

extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass, WpaTDPass, PogoMasterFlag, FWvmSafe;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Eentry_list;
extern AccessControlled<tagBV *, ValidateNoWorkerAccess> WpaInitializedTrackableGlobals, WpaDynInitializerSideEffect;
extern RaceToWrite<int, ValidateNoWorkerRead> FAnyGloboptEnabled;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;

char *__fastcall getmem(unsigned pool, unsigned size);
void __fastcall freemem(tagMEMPOOL pool);
void __fastcall WpaSbvMinusDestructive(tagBV **a, tagBV *b);
void __fastcall ResetContext();
void __fastcall startproc(tagSYMBOL *sym);
tagFUNC *__fastcall dop2_GetInitialTuples();
void __fastcall WpaTDProcessFunc(tagFUNC *func);
void __fastcall endproc();
void __fastcall PogoFunctionInit(tagSYMBOL *sym);
extern "C" __declspec(dllimport) void __stdcall PogoDbCloseFunction();
void __fastcall WpaCompressConstParamInfo(tagCALLGRAPHNODE *node);
void __fastcall WpaCompressConstGlobInfo(tagCALLGRAPHNODE *node);
void __fastcall WpaCompressRangeParamInfo(tagCALLGRAPHNODE *node);
void __fastcall WpaCompressMemRefAlignParamInfo(tagCALLGRAPHNODE *node);
void __fastcall PtInlDecision(tagCALLGRAPHNODE *node);
void __fastcall ECGFinalizeAfterWpaTopDown();
void __fastcall PogoCreateVCallTableSymbol(int key);

// By-value readers: the original loads these fields again at every use.
static __forceinline tagMOD *CurrentModule()
{
    tagMOD *module = tls_0.module;
    __assume(module != 0);
    return module;
}

static __forceinline tagSYMBOL *ReadField8(tagCALLGRAPHNODE *node)
{
    __assume(node != 0);
    return node->field_8;
}

static __forceinline unsigned FlagsAe(tagSYMBOL *sym)
{
    unsigned flags = sym->flags_ae;
    __assume(sym != 0);
    return flags;
}

// @ 0x1013b700 forced 0,1,2,3,14,15,16,17,18,4,5,11,12,39,40,43,45,47,55,56,48,49,50,52,54,13,6,7,8,20,22,23,24,25,26,28,30,31,32,34,21,27,29/53~,44,46,51,9,10,41,42,35,36,37,38,19,33; frame align pad; counts entry=1000 bi@9.0=0:0:0 fill; speed off
void __fastcall WpaTopDown(tagSYMLIST *list)
{
    tagCALLGRAPHNODE *node;
    tagSYMBOL *sym;
    tagMOD *module;
    tagFUNC *func;
    int count = 0;
    int saved;
    int saved18, saved1c;
    tagMOD *savedModule;
    NoCodeGenPass.value = 1;
    WpaTDPass.value = 1;
    savedModule = tls_0.module;
    for (node = CGnodes.value; node; node = node->next)
        node->flags &= ~0xc;
    if (PogoMasterFlag.value == 0) {
        for (sym = Eentry_list.value; sym; sym = sym->nextEentry) {
            module = sym->module;
            if (!(module->field_388 & 4)) {
                tagSYMLIST *item = (tagSYMLIST *)getmem(0x12, 8);
                item->next = list;
                item->sym = sym;
                list = item;
                sym->node->flags &= ~0xc;
            }
        }
    }
    WpaSbvMinusDestructive(&WpaInitializedTrackableGlobals.value, WpaDynInitializerSideEffect.value);
    for (;;) {
        ResetContext();
        if (!list)
            break;
        sym = list->sym;
        tls_0.field_dd24 = sym;
        tls_0.module = sym->module;
        tls_0.field_854 = tls_0.module->field_4;
        saved18 = CurrentModule()->field_18;
        saved1c = CurrentModule()->field_1c;
        if ((sym->flags_5c & 0x20) && !(CurrentModule()->field_388 & 4)) {
            if (PogoMasterFlag.value != 1 || !(sym->flags_ae & 0x400)) {
                startproc(sym);
                if (PogoMasterFlag.value) {
                    PogoFunctionInit((tagSYMBOL *)tls_0.field_dd24);
                    saved = tls_0.field_1073c;
                }
                func = dop2_GetInitialTuples();
                if (PogoMasterFlag.value)
                    tls_0.field_1073c = saved;
                if (tls_0.field_dcf4 && !FWvmSafe.value)
                    FAnyGloboptEnabled.value = 1;
                if (func)
                    WpaTDProcessFunc(func);
                if (PogoMasterFlag.value == 2)
                    PogoDbCloseFunction();
                tls_0.field_1073c = PogoMasterFlag.value;
                tls_0.module->field_18 = 0;
                tls_0.module->field_1c = 0;
                endproc();
                sym->module->field_18 = saved18;
                sym->module->field_1c = saved1c;
                tls_0.field_dd24 = 0;
            }
        }
        list = list->next;
    }
    for (node = CGnodes.value; node; node = node->next) {
        if (PogoMasterFlag.value == 1) {
            sym = node->symbol;
            unsigned flags = FlagsAe(sym);
            if (!(flags & 0x80) || (flags & 0x60) == 0x20) {
                if (ReadField8(node))
                    sym = ReadField8(node);
                if (sym->flags & 0x2000)
                    count++;
            }
        }
        if (node->field_28)
            WpaCompressConstParamInfo(node);
        if (node->field_2c)
            WpaCompressConstGlobInfo(node);
        if (node->field_34)
            WpaCompressRangeParamInfo(node);
        if (node->field_30)
            WpaCompressMemRefAlignParamInfo(node);
        if (node->flags & 0x100)
            PtInlDecision(node);
        node->flags &= ~0xc;
    }
    tls_0.module = savedModule;
    if (PogoMasterFlag.value == 1)
        PogoCreateVCallTableSymbol(count);
    freemem((tagMEMPOOL)0x14);
    ECGFinalizeAfterWpaTopDown();
    WpaTDPass.value = 0;
    NoCodeGenPass.value = 0;
}
#pragma optimize("t", on)  // walk_syms_with_context matches best with speed optimization

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// foreach_ssr (0x1005f920) after its first call; the profile inlined it here.
static __forceinline tagSYMBOL *NextSymbol(tagSYMTAB *table, tagSYMBOL *previous)
{
    tagSYMBOL *result = 0;
    if (tls_0.symCur != previous || tls_0.symTab != table)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2symtab.c", 0x1873);
    if (previous->next)
        result = tls_0.symCur = previous->next;
    else {
        ++tls_0.symIndex;
        // Keep the first increment in memory and reload the index for the bucket.
        _ReadWriteBarrier();
        for (; tls_0.symIndex < 0x400; ++tls_0.symIndex) {
            _ReadWriteBarrier();
            if (table->buckets[tls_0.symIndex]) {
                result = tls_0.symCur = table->buckets[tls_0.symIndex];
                break;
            }
            _ReadWriteBarrier();
        }
    }
    return result;
}

static __forceinline tagMOD *ModuleOf(tagSYMBOL *sym)
{
    __assume(sym != 0);
    return sym->module;
}

static __forceinline unsigned IsFlagged41(tagSYMBOL *sym)
{
    unsigned flag = sym->flags_41 & 1;
    __assume(sym != 0);
    return flag;
}

// The assertion keeps the byte widened, and the two tests of it apart.
static __forceinline unsigned Kind(tagSYMBOL *sym)
{
    unsigned kind = sym->field_34;
    __assume(kind < 256);
    return kind;
}

// Writes the debug symbols of one symbol, each section's in a subsection of its own.
static __forceinline void EmitSymbol(void *context, tagSYMBOL *sym)
{
    using namespace DebugInfoClasses;
    if ((Kind(sym) == 1 && IsFlagged41(sym)) || Kind(sym) == 3)
        return;
    tls_0.pool0.field_0 = 0;
    tls_0.pool0.next = 0;
    tagMOD *module = sym->module;
    tls_0.module = module;
    if (!module || !(ModuleOf(sym)->flags_394 & 0x1000))
        return;
    DebugSOptimizedCodeSymbols symbols;
    symbols.db_symbol(sym, false);
    if (symbols.bytes.count) {
        if (!context)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\emit.cpp", 0x3c7);
        tagSYMBOL *section = DbgGetDebugSSectionForSymbol(sym, 0);
        V7DebugSSectionWriter *writer = (V7DebugSSectionWriter *)context;
        if (section != writer->section) {
            if (writer->section) {
                writer->PadLastSubsection();
                writer->EmitSection();
            }
            writer->Reset(section);
        }
        writer->AddSubsection(symbols);
    }
}

// @ 0x1005e990 forced 0,1,3,6,8,9,10,11,12,13,19,20,39,43,45,46,47,50,51,14,15,16,17,18,21,23,24,25,26,33,36,40,41,42,44,22~,4,5,2,7,27,28,32,29,30,31/34,35,37,38,48,49; prio _table$1 first; reg _table$1 edi; prio _context$GSCopy$1 last; reg _state$1 eax; reg _result$1#1 eax; reg _result$1#2 eax; reg t691 ecx; spill _result$1#3; conv @DbgGetDebugSSectionForSymbol@8 dead=1
void __fastcall walk_syms_with_context(int all, void *context, Visitor visit)
{
    int global;
    if (all != 0) {
        global = 0;
        _ReadWriteBarrier();
    } else {
        global = 1;
    }
    if (Ltcg.value && all == 0) {
        ModWalkL2SymsWithContext(context, visit);
        return;
    }
    tagSYMTAB *table;
    if (global) {
        table = &Symtab0;
    } else {
        Tls8 *state = &tls_8;
        __assume(state != 0);
        table = state->symtab;
    }
    if (!table)
        return;
    tagSYMBOL *next;
    for (tagSYMBOL *sym = foreach_ssr(table, 0); sym; sym = next) {
        next = NextSymbol(table, sym);
        if (visit == sub_1005ee40) {
            EmitSymbol(context, sym);
        } else if (visit == StackPack::unallocHelper) {
            if (sym->field_34 == 1 && (sym->storageFlags & 0xe) == 2)
                sym->flags &= ~0x800;
        } else if (visit == sub_1005efc0) {
            ((void (__fastcall *)(tagSYMBOL *))context)(sym);
        } else {
            visit(context, sym);
        }
    }
}
