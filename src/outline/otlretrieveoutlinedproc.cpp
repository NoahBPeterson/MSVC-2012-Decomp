// Makes the function of an outlined procedure the current one, with the options it was saved with.
#include "context.h"
struct tagSYMBOL;
struct warning_struct;
struct tagFUNC { char field_0[0x18]; int field_18; int field_1c; int field_20; warning_struct *warnings; };
struct OutlineOptions { int field_0; int field_4; int field_8; int field_c; int field_10; int field_14; int field_18; int field_1c; int field_20; };
// What is kept of an outlined procedure until it is compiled.
struct OutlinedProc {
    tagFUNC *func;                          // 0x00
    int symbolTable;                        // 0x04
    OutlineOptions *options;                // 0x08
    tagSYMBOL *symbol;                      // 0x0c
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    int field_24;
    int field_28;
    int field_2c;
    int field_30[2];
    int field_38;
    int field_3c;
    unsigned char field_40;
    unsigned char field_41;
};
#pragma pack(push, 1)
struct tagSYMBOL { char field_0[0xb2]; OutlinedProc *outlined; };
#pragma pack(pop)
class MTDependencyGraph { public: void MarkCalleesBottomupSafe(tagSYMBOL *); };
struct tagCALLGRAPHNODE;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern AccessControlled<MTDependencyGraph *, ValidateNoWorkerWrite> g_MTDependencyGraph;
void SymReset();
bool CompileTargetsClr();
void MscProcessPragstat(tagFUNC *);
void MscProcessWarnings(warning_struct *);
void OtlReallocLocals(void *, tagSYMBOL *);
void walk_syms_with_context(int, void *, void (*)(void *, tagSYMBOL *));
bool SSGetIsOutlined(tagSYMBOL *);
void SSMarkIsBottomUpSafe(tagSYMBOL *);
static __forceinline void SetTable(int table) { __assume(table != 1); ((int &)tlsContext.symtab) = table; }
// @ 0x101df240 forced conv ?MarkCalleesBottomupSafe@MTDependencyGraph@@QAEXPAUtagSYMBOL@@@Z dead=0
tagFUNC *OtlRetrieveOutlinedProc(tagSYMBOL *symbol)
{
    SetTable(symbol->outlined->symbolTable);
    SymReset();
    tagFUNC *func = symbol->outlined->func;
    tlsContext.tls_dcd0 = func;
    ((int &)tlsContext.funcSymtab) = func->field_18;
    tlsContext.tls_dd34 = symbol->outlined->field_40;
    tlsContext.optLevel = symbol->outlined->field_41;
    ((int &)tlsContext.freeRanges) = symbol->outlined->field_1c;
    ((int &)tlsContext.firstRange) = symbol->outlined->field_20;
    ((int &)tlsContext.highestVirtualLine) = symbol->outlined->field_24;
    tlsContext.tls_dcac = symbol->outlined->field_28;
    ((int &)tlsContext.tls_dcc4) = symbol->outlined->field_2c;
    ((int &)tlsContext.pointerType) = symbol->outlined->field_38;
    ((int &)tlsContext.referenceType) = symbol->outlined->field_3c;
    ((int &)tlsContext.firstDeferred) = symbol->outlined->field_10;
    ((int &)tlsContext.lastDeferred) = symbol->outlined->field_14;
    OutlineOptions *options = symbol->outlined->options;
    tlsContext.managed = options->field_0;
    tlsContext.tls_123f8 = options->field_4;
    tlsContext.tls_123fc = options->field_8;
    tlsContext.tls_12404 = options->field_c;
    tlsContext.tls_12408 = options->field_10;
    tlsContext.hasExplicitAlignment = options->field_14;
    tlsContext.tls_12414 = options->field_18;
    tlsContext.tls_12418 = options->field_1c;
    tlsContext.tls_12410 = options->field_20;
    if (CompileTargetsClr()) {
        tlsContext.tls_dd00 = 1;
        tlsContext.optimizing = 0;
    } else {
        MscProcessPragstat(func);
    }
    MscProcessWarnings(func->warnings);
    walk_syms_with_context(1, func, OtlReallocLocals);
    if (CGnodes.value && SSGetIsOutlined(symbol)) {
        g_MTDependencyGraph.value->MarkCalleesBottomupSafe(symbol->outlined->symbol);
        SSMarkIsBottomUpSafe(symbol);
    }
    return func;
}
