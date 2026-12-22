// Runs the warning analyses that need a flow graph.
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    int line;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
};
struct tagBV { unsigned __int64 *words; unsigned char pool; };
struct tagNATURALLOOP;
struct tagMOD { char field_0[0x388]; unsigned char flags_388; };
struct tagEDGE { int field_0; tagEDGE *next; tagBLOCK *block; char field_c[4]; unsigned flags; };
struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    int field_4;
    tagEDGE *preds;                 // 0x08
    char field_c[0xc];
    unsigned flags;                 // 0x18
    Tuple *marker, *last;           // 0x1c
    char field_24[0x24];
    tagBV *field_48;                // 0x48
    char field_4c[0x50];
    tagBV *field_9c;                // 0x9c
    char field_a0[8];
    tagBV *field_a8;                // 0xa8
    int field_ac;
    tagNATURALLOOP *loop;           // 0xb0
    int field_b4;
    unsigned number;                // 0xb8
};
struct tagFLOWGRAPH { tagBLOCK *first, *last; };
struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    tagFLOWGRAPH *graph;
    char field_c[0xd8];
    unsigned short flags_e4;
    unsigned char flags_e6, flags_e7;
    unsigned flags_e8;
};
struct TLSSTATE {
    char field_0[0x848];
    tagMOD *module;                 // 0x848
    char field_84c[0x10d08];
    int field_11554;                // 0x11554
};
extern __declspec(thread) TLSSTATE tls_8;
void FgFreeExistingGraph(tagFUNC *);
void WrnCanonicalizeWarnPragmas(tagFUNC *);
void FgBuildFlowGraphMinimal(tagFUNC *, bool);
int FgNumberBlocksHelper(tagFLOWGRAPH *, tagSYMBOL *, int);
void WrnPrepareFlowGraph(tagFUNC *);
void WrnUnreachable(tagFUNC *);
void WrnVirtualConstantFoldCompare(tagFUNC *);
void WrnReturn(tagFUNC *);
void WrnUninitSyms(tagFUNC *);
int FuncHasScopeExitFlow(tagFUNC *);
void FgNaturalLoopRecog(tagFUNC *);
void WrnFixExitGotoArcs(tagFUNC *);
void WrnRemoveWarnPragmas(tagFUNC *);
enum tagMEMPOOL;
void freemem(tagMEMPOOL);
extern __declspec(thread) unsigned tls_dc50;
extern __declspec(thread) int tls_123f4;
// @ 0x10065850 forced 0,1,3,4,5,8,9,11,6,7/2,10; conv ?FgBuildFlowGraphMinimal@@YIXPAUtagFUNC@@_N@Z dead=1
void WrnEmitWarnings(tagFUNC *func)
{
    if (func->flags_e6 & 1)
        return;
    tls_8.field_11554 = 0;
    if ((tls_8.module->flags_388 & 4) && (func->flags_e8 & 0x4000))
        return;
    FgFreeExistingGraph(func);
    WrnCanonicalizeWarnPragmas(func);
    FgBuildFlowGraphMinimal(func, false);
    if (FgNumberBlocksHelper(func->graph, func->symbol, 0) && tls_dc50 < 32000) {
        WrnPrepareFlowGraph(func);
        WrnUnreachable(func);
        WrnVirtualConstantFoldCompare(func);
        WrnReturn(func);
        if (tls_123f4 && FuncHasScopeExitFlow(func)) {
            FgNaturalLoopRecog(func);
            WrnFixExitGotoArcs(func);
            WrnVirtualConstantFoldCompare(func);
        }
        WrnUninitSyms(func);
    }
    FgFreeExistingGraph(func);
    WrnRemoveWarnPragmas(func);
    freemem((tagMEMPOOL)8);
    freemem((tagMEMPOOL)9);
}
