// Warns about paths that end a function without a return value.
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
struct tagMOD;
struct tagSYMBOL;
struct initil;
#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *link;                // 0x00
    int field_4;
    tagMOD *mod;                    // 0x08
    tagSYMBOL *segment;             // 0x0c
    int field_10;
    int field_14;
    int offset;                     // 0x18
    int size;                       // 0x1c
    unsigned flags;                 // 0x20
    int field_24[4];
    unsigned char storage;          // 0x34
    unsigned char field_35;
    unsigned char field_36;
    initil *init;                   // 0x37
    unsigned bits;                  // 0x3b
    unsigned char field_3f;
    unsigned char field_40;
    unsigned char field_41;
    unsigned char field_42;
    int alignment;                  // 0x43
    char field_47[13];
    tagSYMBOL **field_54;           // 0x54
    struct tagFUNCINFO *info;       // 0x58
    unsigned field_5c;
};
#pragma pack(pop)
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
enum tagMEMPOOL;
tagBV *BvAllocPbv(tagMEMPOOL);
tagBV *FbvInit(tagBV *, tagMEMPOOL, unsigned long);
int WrnMarkReturnBlocks(tagFUNC *, tagBV *);
void WrnReturnEmitWarning(tagFUNC *, int);
void WrnInjectReturn0(tagFUNC *, tagBLOCK *, int, tagBV *);
tagSYM *EntryHasReturnUDT(Tuple *);
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Wrn4715;
extern __declspec(thread) unsigned long tls_dc50;
extern __declspec(thread) int tls_dd34;
extern __declspec(thread) int tls_dd0c;
extern __declspec(thread) int tls_123f4;
// @ 0x10070cc0 forced 0,1,2,4,5,22,23,6,10,12,13,11,14,16,19,20,17,21,15,18/3,7,8,9
void WrnReturn(tagFUNC *func)
{
    if ((func->flags_e8 & 1) || !(func->graph->last->flags & 1))
        return;
    tagBV *visited = FbvInit(BvAllocPbv((tagMEMPOOL)9), (tagMEMPOOL)9, tls_dc50);
    int returns = WrnMarkReturnBlocks(func, visited);
    tagBLOCK *last = func->graph->last;
    unsigned ends = last->flags & 0x11;
    __assume(ends <= 0x11);
    if ((unsigned char)ends == 0x11)
        WrnReturnEmitWarning(func, 0x2cd);
    if (returns && (last->flags & 0x1000))
        return;
    if (tls_dd34) {
        if ((last->flags & 1) && !tls_123f4)
            WrnInjectReturn0(func, last, returns, visited);
        return;
    }
    unsigned kind = func->symbol->bits & 0x1f;
    __assume(kind <= 0x1f);
    if ((unsigned char)kind == 7 || tls_dd0c) {
        if (!tls_123f4 || !EntryHasReturnUDT(Tuple::FindNext(func->graph->first->marker, 0x17)))
            return;
    }
    if (!Wrn4715.value && returns)
        return;
    for (tagEDGE *pred = last->preds; pred; pred = pred->next) {
        if (!(pred->flags & 0x40)) {
            WrnReturnEmitWarning(func, returns ? 0x2cb : 0x2cc);
            return;
        }
    }
}
