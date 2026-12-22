// Finds the uses of automatic variables that no definition reaches and warns about them.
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
    unsigned flags_e4;
    unsigned flags_e8;
};
struct TLSSTATE { char field_0[0x848]; tagMOD *module; };
extern __declspec(thread) TLSSTATE tls_8;
unsigned long EnumerateAutomatics();
char *getmem(unsigned pool, unsigned size);
void WrnUninitGenKill(tagFUNC *, unsigned long);
void PropagateLoopFilter(tagFUNC *);
void PropagateSetsBackwards(tagBLOCK *);
void PropagateSetsForwards(tagBLOCK *, int);
tagBV *SbvCreateFrom(tagBV *);
void ComputeMinimalSets(tagBLOCK *);
void LgFindReachableGraph(tagFLOWGRAPH *);
void EmitUninitWarnings(tagFUNC *, tagBV *, unsigned long, int);
void SbvFree(tagBV *);
void LgFreeReachInfoGraph(tagFLOWGRAPH *);
void WrnFixWVMEhFlow(tagFUNC *);
extern __declspec(thread) tagSYM **tls_11558;
extern __declspec(thread) int tls_123f4;
// @ 0x10103f90 forced 0,2,5,8,9,6,7,3,4/1; conv ?PropagateSetsForwards@@YIXPAUtagBLOCK@@H@Z dead=1; conv ?EmitUninitWarnings@@YIXPAUtagFUNC@@PAUtagBV@@KH@Z dead=3
void WrnUninitSyms(tagFUNC *func)
{
    if ((tls_8.module->flags_388 & 4) && (func->flags_e8 & 0x4000))
        return;
    if (tls_123f4 && (func->flags_e4 & 0x4800000))
        WrnFixWVMEhFlow(func);
    unsigned long count = EnumerateAutomatics();
    if (!count)
        return;
    tls_11558 = (tagSYM **)getmem(8, (count + 1) * 4);
    WrnUninitGenKill(func, count);
    PropagateLoopFilter(func);
    PropagateSetsBackwards(func->graph->last);
    if (!func->graph->first->field_48->words)
        return;
    PropagateSetsForwards(func->graph->first, 0);
    tagBV *uninit = SbvCreateFrom(func->graph->first->field_48);
    ComputeMinimalSets(func->graph->first);
    LgFindReachableGraph(func->graph);
    EmitUninitWarnings(func, uninit, count, 0);
    SbvFree(uninit);
    LgFreeReachInfoGraph(func->graph);
}
