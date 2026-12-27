// Marks the parameters of a function that its hot part passes on unchanged.
#include "context.h"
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
    static Tuple *FindNext(Tuple *, unsigned char);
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
struct tagPOGODATASET {
    tagPOGODATASET *next;
    tagCALLGRAPHNODE *node;
    unsigned long id;
    char field_c[0x10];
    __int64 *counts;
    char field_20[0x20];
    tagBV *partial;
    int field_44;
    tagBV *params;
    int *remainders;
};
struct PogoNodeData {
    char field_0[8];
    tagPOGODATASET *first;
    int field_c;
    tagPOGODATASET *current;
    int field_14;
    unsigned callees;
    tagBV *indirect;
    char field_20[0x18];
    tagSYMBOL **symbols;
    char field_3c[0x1c];
    struct tagFLOWGRAPH *graph;
    unsigned size;
};
struct tagCALLGRAPHCALLSITE {
    tagCALLGRAPHCALLSITE *next;
    int field_4;
    int id;
    unsigned short number;
};
struct tagCALLGRAPHEDGE {
    tagCALLGRAPHEDGE *next;
    char field_4[0xc];
    tagCALLGRAPHCALLSITE *sites;
};
#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;
    char field_4[8];
    tagCALLGRAPHEDGE *callees;
    char field_10[0x8e];
    PogoNodeData *data;
    char field_a2[0x25];
    unsigned long id;
    char field_cb[8];
    int depth;
    char field_d7[0x25];
    union { unsigned flags; struct { unsigned char field_fc; unsigned char field_fd; unsigned char field_fe; }; };
};
#pragma pack(pop)
tagBV *BvAllocPbv(tagMEMPOOL);
static __forceinline tagBV *NewSet(int pool)
{
    tagBV *set = BvAllocPbv((tagMEMPOOL)pool);
    set->pool = pool;
    return set;
}
#include "accessors.h"
tagSYM *SSGetBESym(tagSYMBOL *);
void LgFindReachableGraph(tagFLOWGRAPH *);
unsigned char FbvAnyCommon(tagBV *, tagBV *);
void PogoInlineMarkSubstParamsBlock(tagBLOCK *, tagSYM *, Tuple *, tagBV *, tagBV *, int);
void SbvMinus(tagBV *, tagBV *);
void SbvFree(tagBV *);
CHECKED_READ(sym)
CHECKED_READ(owner)
CHECKED_READ(symbol)
CHECKED_READ(bits)
static __forceinline bool HasClass(Tuple *leaf, int wanted)
{
    tagSYM *owner = Read_owner(Read_sym(leaf));
    tagSYMBOL *symbol = Read_symbol(owner);
    int found = Read_bits(symbol) & 0x1f;
    return found == wanted && found == wanted;
}
// @ 0x10210af0 exact
void PogoInlineMarkDirectSubstParams(tagFUNC *func, tagPOGODATASET *data, tagBV *reach)
{
    Tuple *entry = Tuple::FindNext(func->blocks->first->first, 0x17);
    int params = 0;
    int extra = 0;
    for (Tuple *leaf = (Tuple *)entry->field_2c; leaf; leaf = leaf->next) {
        if (HasClass(leaf, 3) || HasClass(leaf, 4) || HasClass(leaf, 0xc))
            params++;
    }
    tagSYM *result;
    if (func->result && SSGetBESym(func->result)) {
        extra = 1;
        result = SSGetBESym(func->result);
    } else
        result = 0;
    if (params + extra == 0)
        return;
    tagBV *used = NewSet(0x14);
    tagBV *changed = NewSet(9);
    ((unsigned long &)tlsContext.blockCount) = func->blocks->last->number + 1;
    LgFindReachableGraph(func->blocks);
    for (tagBLOCK *block = func->blocks->first; block; block = block->next)
        PogoInlineMarkSubstParamsBlock(block, result, entry, used, changed, FbvAnyCommon(block->dominators, reach));
    SbvMinus(used, changed);
    data->params = used;
    SbvFree(changed);
}
