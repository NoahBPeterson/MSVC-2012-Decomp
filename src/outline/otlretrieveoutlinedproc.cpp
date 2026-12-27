// Makes the function of an outlined procedure the current one, with the options it was saved with.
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
struct ThreadState {
    char pad_0[0xdbd8]; int field_dbd8; int field_dbdc; char pad_dbe0[0xc0];
    int field_dca0; int field_dca4; int field_dca8; int field_dcac; char pad_dcb0[0x14]; int field_dcc4; int field_dcc8[2];
    tagFUNC *func;                          // 0xdcd0
    char pad_dcd4[0x1c]; unsigned char field_dcf0; int field_dcf4; int field_dcf8[2]; int field_dd00; char pad_dd04[0x30]; int field_dd34;
    char pad_dd38[0x19cc]; int field_f704; char pad_f708[0x1e2c]; int symbolTable; int field_11538; int field_1153c; int field_11540[2]; int field_11548;
    char pad_1154c[0xea8]; int field_123f4; int field_123f8; int field_123fc; int field_12400; int field_12404; int field_12408; int field_1240c; int field_12410;
    int field_12414; int field_12418;
};
extern __declspec(thread) ThreadState tls_0;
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
static __forceinline void SetTable(int table) { __assume(table != 1); tls_0.symbolTable = table; }
// @ 0x101df240 forced conv ?MarkCalleesBottomupSafe@MTDependencyGraph@@QAEXPAUtagSYMBOL@@@Z dead=0
tagFUNC *OtlRetrieveOutlinedProc(tagSYMBOL *symbol)
{
    SetTable(symbol->outlined->symbolTable);
    SymReset();
    tagFUNC *func = symbol->outlined->func;
    tls_0.func = func;
    tls_0.field_f704 = func->field_18;
    tls_0.field_dd34 = symbol->outlined->field_40;
    tls_0.field_dcf0 = symbol->outlined->field_41;
    tls_0.field_11538 = symbol->outlined->field_1c;
    tls_0.field_1153c = symbol->outlined->field_20;
    tls_0.field_11548 = symbol->outlined->field_24;
    tls_0.field_dcac = symbol->outlined->field_28;
    tls_0.field_dcc4 = symbol->outlined->field_2c;
    tls_0.field_dca0 = symbol->outlined->field_38;
    tls_0.field_dca4 = symbol->outlined->field_3c;
    tls_0.field_dbd8 = symbol->outlined->field_10;
    tls_0.field_dbdc = symbol->outlined->field_14;
    OutlineOptions *options = symbol->outlined->options;
    tls_0.field_123f4 = options->field_0;
    tls_0.field_123f8 = options->field_4;
    tls_0.field_123fc = options->field_8;
    tls_0.field_12404 = options->field_c;
    tls_0.field_12408 = options->field_10;
    tls_0.field_1240c = options->field_14;
    tls_0.field_12414 = options->field_18;
    tls_0.field_12418 = options->field_1c;
    tls_0.field_12410 = options->field_20;
    if (CompileTargetsClr()) {
        tls_0.field_dd00 = 1;
        tls_0.field_dcf4 = 0;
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
