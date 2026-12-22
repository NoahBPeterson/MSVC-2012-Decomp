// Marks the parameters that are not restrict, then processes the definitions and uses of every instruction of a function.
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
enum WPA_PHASE { WPAP_BEGIN, WPAP_BOTTOMUP = 2 };
struct ReturnList {
    ReturnList *next;
    Tuple *ret;
};
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
void WpaBUEnterFunc(tagFUNC *func, WPA_PHASE phase);
int WpaIsRestrictByDesignParam(tagFUNC *func, tagSYM *sym);
int WpaCodeGenParamIsRestrict(tagFUNC *func, tagSYMBOL *symbol);
unsigned SSSetIsWpaNoRestrict(tagSYMBOL *symbol, unsigned value);
void WpaBUProcessDefinitions(Tuple *t, WPA_PHASE phase, int);
void WpaBUProcessUses(tagFUNC *func, Tuple *t, WPA_PHASE phase, int);
void WpaBUTryMakeFuncRestrict(tagFUNC *func);
char *getmem(unsigned pool, unsigned size);

// @ 0x1010daf0 forced 0,1,2,3,4,5,6,7,14,8,9~,15,13,17,16/10,11,12
void WpaBottomUpLocalProcessFunc(tagFUNC *func)
{
    ReturnList *returns = 0;
    WpaBUEnterFunc(func, WPAP_BOTTOMUP);
    for (Tuple *param = (Tuple *)Tuple::FindNext(func->graph->first->marker, 0x17)->indirect; param; param = param->next) {
        tagSYM *sym = param->sym;
        if (!WpaIsRestrictByDesignParam(func, sym)) {
            tagSYMBOL *symbol = (tagSYMBOL *)sym->owner->field_4;
            if (!WpaCodeGenParamIsRestrict(func, symbol) && symbol->storage == 1)
                SSSetIsWpaNoRestrict(symbol, 1);
        }
    }
    for (Tuple *t = func->graph->first->marker;; t = t->next) {
        if (!t)
            break;
        if (t->flags & 1) {
            WpaBUProcessDefinitions(t, WPAP_BOTTOMUP, 0);
            WpaBUProcessUses(func, t, WPAP_BOTTOMUP, 0);
            if (!Ltcg.value && t->kind == 0xf && t->src) {
                ReturnList *entry = (ReturnList *)getmem(0x13, sizeof(ReturnList));
                entry->next = returns;
                entry->ret = t;
                returns = entry;
            }
        }
    }
    if (!Ltcg.value)
        WpaBUTryMakeFuncRestrict(func);
}
