// build: ltcg /Ob1
// Collects the parameters, this included, that would be restrict if the callers agree, and notes what each of them depends on.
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
    static Tuple *FindNext(Tuple *, unsigned char);
};
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    union { tagSYMLINK *owner; tagSYM *first; };
    tagSYM *next;
    int field_14;
    Tuple *def;
    int field_1c;
    int number;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    int field_38;
    Tuple *last;
};
struct tagCALLGRAPHNODE;
struct tagMOD {
    int field_0;
    int field_4;
    char field_8[0x10];
    int field_18;
    int field_1c;
    char field_20[0x368];
    unsigned char field_388;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0;
    const char *name;               // 0x04
    tagMOD *mod;                    // 0x08
    tagSYMBOL *segment;             // 0x0c
    char field_10[0x10];
    unsigned flags;                 // 0x20
    char field_24[0x10];
    unsigned char storage;          // 0x34
    char field_35[6];
    unsigned bits;                  // 0x3b
    char field_3f[0x19];
    tagCALLGRAPHNODE *entry;        // 0x58
    unsigned field_5c;              // 0x5c
    char field_60[0x20];
    tagSYMBOL *nextEntry;           // 0x80
    char field_84[0x2a];
    unsigned field_ae;              // 0xae
};
#pragma pack(pop)
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
struct tagGRAPHBLOCK {
    char field_0[0x1c];
    Tuple *marker;
};
struct tagGRAPH { tagGRAPHBLOCK *first; };
struct tagFUNC {
    tagSYMBOL *symbol;
    tagSYMBOL *thisSymbol;
    tagGRAPH *graph;
};
namespace InterProceduralRestrictAnalysis {
class RestrictnessNode {};
class FunctionRestrictnessNode : public RestrictnessNode {};
class ParameterPreservesRestrictnessNode : public RestrictnessNode {};
bool SymbolRestrictnessPending(tagSYMBOL *symbol);
RestrictnessNode *GetSymbolRestrictnessNode(tagSYMBOL *symbol);
void AddRestrictToRestrictDependencyEdge(tagCALLGRAPHNODE *node, RestrictnessNode *dependent, RestrictnessNode *source);
}
struct tagBV {
    int field_0;
    unsigned char words;
};
struct tagCALLGRAPHNODE {
    char field_0[0x3c];
    tagBV *almostRestrictParams;    // 0x3c
};
enum tagMEMPOOL { POOL_BITS = 5 };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg, Fcvtcil;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
template<int Pool, class T, class A, class B> T *Allocate(A &&a, B &&b);
namespace InterProceduralRestrictAnalysis {
// The real body, so that the callers know it leaves ecx alone.
__declspec(noinline) bool IsEnabled()
{
    return Ltcg.value && !Fcvtcil.value && CGnodes.value;
}
}
using namespace InterProceduralRestrictAnalysis;
int WpaSymIsRestrict(tagSYM *sym, int user);
tagSYM *SSGetBESym(tagSYMBOL *symbol);
tagBV *BvAllocPbv(tagMEMPOOL pool);
void SbvSetBit(tagBV *bits, unsigned long at);
static __forceinline tagBV *NewSet()
{
    tagBV *bits = BvAllocPbv(POOL_BITS);
    bits->words = 5;
    return bits;
}

// @ 0x10136ae0 forced frame align pad
void WpaBUCollectAlmostRestrictParams(tagFUNC *func)
{
    tagBV *params = 0;
    tagCALLGRAPHNODE *node = func->symbol->entry;
    unsigned char number;
    if (func->thisSymbol) {
        if (WpaSymIsRestrict(SSGetBESym(func->thisSymbol), 0)) {
            if (IsEnabled() && SymbolRestrictnessPending(func->thisSymbol)) {
                int at = 1;
                tagSYMBOL *function = func->symbol;
                InterProceduralRestrictAnalysis::RestrictnessNode *dependent = Allocate<45, ParameterPreservesRestrictnessNode>(function, at);
                AddRestrictToRestrictDependencyEdge(node, dependent, GetSymbolRestrictnessNode(func->thisSymbol));
            }
            params = NewSet();
            SbvSetBit(params, 1);
        }
        number = 2;
    } else {
        number = 1;
    }
    for (Tuple *param = (Tuple *)Tuple::FindNext(func->graph->first->marker, 0x17)->indirect; param; param = param->next) {
        if (WpaSymIsRestrict(param->sym, 0)) {
            tagSYMBOL *symbol = (tagSYMBOL *)param->sym->owner->field_4;
            if (IsEnabled() && SymbolRestrictnessPending(symbol)) {
                int at = number;
                tagSYMBOL *function = func->symbol;
                InterProceduralRestrictAnalysis::RestrictnessNode *dependent = Allocate<45, ParameterPreservesRestrictnessNode>(function, at);
                AddRestrictToRestrictDependencyEdge(node, dependent, GetSymbolRestrictnessNode(symbol));
            }
            if (!params)
                params = NewSet();
            SbvSetBit(params, number);
        }
        number++;
    }
    node->almostRestrictParams = params;
}
