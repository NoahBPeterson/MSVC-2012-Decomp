// Reads how a partly inlined function was split and rebuilds the list of entries to the rest.
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
struct BlockNumbers;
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
    union { tagBLOCK *block; unsigned leafFlags; };
    int line;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; BlockNumbers *numbers; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static Tuple *FindNextOpcode(Tuple *, unsigned long);
};
enum tagMEMPOOL { MEMPOOL_0 };
typedef unsigned long BVWORD;
struct tagBV {
    void *words;
    unsigned char pool;
};
struct tagPROBEINFO;
struct BlockNumbers {
    int field_0;
    int field_4;
    unsigned first;
    char field_c[8];
    unsigned char number;
};
struct tagEDGE;
struct tagCALLGRAPHNODE;
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x3b];
    unsigned bits;
    char field_3f[0x19];
    tagCALLGRAPHNODE *node;
    char field_5c[0x52];
    unsigned field_ae;
};
#pragma pack(pop)
struct tagSYM {
    char field_0[4];
    tagSYMBOL *symbol;
    unsigned char kind;
    char field_9[3];
    tagSYM *owner;
};
struct BlockEnd {
    char field_0[8];
    BlockNumbers *numbers;
    char field_c[0xc];
    int kind;
};
struct tagEDGE {
    tagEDGE *next;
    int field_4;
    int field_8;
    tagBLOCK *to;
    int field_10;
    int field_14;
    __int64 count;
};
struct tagBLOCK {
    tagBLOCK *next;
    int field_4;
    int field_8;
    tagEDGE *successors;
    int field_10;
    int field_14;
    unsigned flags;
    Tuple *first;
    Tuple *last;
    BlockEnd *end;
    char field_28[0x80];
    tagBV *dominators;
    char field_ac[0xc];
    unsigned long number;
    char field_bc[0x14];
    __int64 count;
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    tagSYMBOL *sym;
    tagSYMBOL *result;
    tagFLOWGRAPH *blocks;
};
struct tagBLOCKLIST {
    tagBLOCK *block;
    tagBLOCKLIST *next;
    int weight;
};
enum POGOCALLPROBETYPES { CALLPROBE_0 };
struct TLSSTATE { char field_0[0xdc48]; unsigned long blocks; };
extern __declspec(thread) TLSSTATE tls_8;
struct ProbeSite {
    char field_0[0x14];
    unsigned long id;
};
struct tagPROBEINFO { ProbeSite *site; };
struct PartialEntry {
    unsigned branch;
    long count;
};
struct tagPGDPARTIALINLINEESRECORD {
    int field_0;
    int field_4;
    PartialEntry entries[1];
};
tagBV *FbvCreate(tagMEMPOOL, unsigned long);
void BvFreePbv(tagBV *);
int PogoGetCallInfoCount(tagPROBEINFO *, POGOCALLPROBETYPES, __int64 *);
tagPGDPARTIALINLINEESRECORD *PogoInlineReadPartialInlinee(tagSYMBOL *, unsigned long);
tagBLOCK *PogoInlineEntryBlockFromBranchNum(tagBLOCK *, unsigned);
tagBLOCKLIST *PogoInlineAddEntryBlock(tagBLOCKLIST *, tagBV *, tagBLOCK *, long, unsigned long *);
void PtInlDoInlineeClosure(tagFUNC *, tagBLOCK *);
void PtInlDoRemainderClosure(tagFUNC *, tagBLOCKLIST *);
// @ 0x10210480 forced 0,1,2,3,4,5,6,7,9,8,10,11,12,13,14,15,16,17,18,19; frame align pad; order 0 22 < 20
int PogoInlineDecodeInlineeShape(tagFUNC *func, tagPROBEINFO *probe, tagBLOCKLIST **out, unsigned long *count)
{
    tagSYMBOL *sym = func->sym;
    TLSSTATE *state = &tls_8;
    __assume(state != 0);
    tagBV *seen = FbvCreate((tagMEMPOOL)9, state->blocks);
    tagBLOCKLIST *list = 0;
    Tuple *t = func->blocks->first->first;
    *count = 0;
    int done = 0;
    unsigned long own = probe->site->id;
    unsigned long id;
    do {
        t = Tuple::FindNextOpcode(t, 0x58f);
        if (t)
            id = t->probe->site->id;
        else {
            done = 1;
            id = own;
        }
    } while (id == own && !done);
    tagPGDPARTIALINLINEESRECORD *record = PogoInlineReadPartialInlinee(sym, id);
    tagBLOCK *first = func->blocks->first;
    if (!record) {
        tagBLOCK *entry = PogoInlineEntryBlockFromBranchNum(first, 0);
        __int64 calls;
        long weight;
        if (PogoGetCallInfoCount(probe, CALLPROBE_0, &calls))
            weight = (long)calls;
        else {
            weight = -1;
            ((long *)&calls)[1] = -1;
        }
        list = PogoInlineAddEntryBlock(0, seen, entry, weight, count);
        func->blocks->first->flags |= 1;
        for (tagBLOCK *block = func->blocks->first->next; block; block = block->next)
            block->flags |= 2;
    } else {
        for (int i = 0; record->entries[i].branch != -1; i++) {
            tagBLOCK *entry = PogoInlineEntryBlockFromBranchNum(first, record->entries[i].branch);
            list = PogoInlineAddEntryBlock(list, seen, entry, record->entries[i].count, count);
        }
        PtInlDoInlineeClosure(func, func->blocks->first);
        PtInlDoRemainderClosure(func, list);
    }
    *out = list;
    BvFreePbv(seen);
    return 1;
}
