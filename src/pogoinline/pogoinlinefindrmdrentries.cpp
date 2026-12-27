// build: ltcg /Ob1
// Lists the blocks where the part of a function that stays behind is entered.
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
};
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
struct tagSBVNEXTPOS { int field_0[3]; };
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagBLOCKLIST *, ValidateNoWorkerWrite> g_103fa220;
char *getmem(unsigned, unsigned);
unsigned long SbvCount(tagBV *);
tagBV *SbvCreateFrom(tagBV *);
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
void SbvClrBit(tagBV *, unsigned long);
void SbvFree(tagBV *);
unsigned char FbvTestAndSetBit(tagBV *, unsigned long);
static __forceinline unsigned Read_first(BlockNumbers *p) { __assume(p != 0); return p->first; }
static __forceinline unsigned char Read_number(BlockNumbers *p) { __assume(p != 0); return p->number; }
extern "C" void *__cdecl memset(void *, int, unsigned);
#pragma function(memset)
// Takes an item from the free list, or a new one from the pool.
template <class T> __declspec(noinline) T *MscListNew(int, T **freeList)
{
    T *item;
    if (freeList && *freeList) {
        item = *freeList;
        *freeList = item->next;
        memset(item, 0, sizeof(T));
    } else
        item = (T *)getmem(30, sizeof(T));
    return item;
}
// A second caller, so that the free list stays an argument.
tagBLOCKLIST *NewBlockItem(tagBLOCKLIST **freeList) { return MscListNew<tagBLOCKLIST>(8, freeList); }
// @ 0x10210890 forced 0,1,4,5,6,22,2,3,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,23; reg _item$1 ebx; reg _block$1 edi
tagBLOCKLIST *PogoInlineFindRmdrEntries(tagFLOWGRAPH *graph, tagPOGODATASET *data, tagBV *edges, tagBV *entries)
{
    data->remainders = (int *)getmem(0x14, SbvCount(edges) * 4);
    tagBLOCK *block = graph->first;
    tagBLOCKLIST *list = 0;
    tagBV *copy = SbvCreateFrom(edges);
    tagSBVNEXTPOS pos;
    int count = 0;
    unsigned long number;
    for (number = SbvNextEx(copy, &pos); number != -1; number = SbvNextEx(0, &pos)) {
        tagEDGE *arc;
        for (;;) {
            if (!block) {
                block = graph->first;
                continue;
            }
            BlockEnd *end = block->end;
            if (!end->kind) {
                BlockNumbers *numbers = end->numbers;
                unsigned first = Read_first(numbers) + Read_number(numbers) * 2;
                if (number == first + 1) {
                    arc = block->successors;
                    if (arc->to != block->next)
                        arc = arc->next;
                    break;
                }
                if (number == first) {
                    arc = block->successors;
                    if (arc->to == block->next)
                        arc = arc->next;
                    break;
                }
            }
            block = block->next;
        }
        if (arc->to->flags & 1) {
            SbvClrBit(edges, number);
            continue;
        }
        data->remainders[count++] = (int)arc->count;
        tagBLOCK *to = arc->to;
        tagBLOCKLIST *item;
        if (!FbvTestAndSetBit(entries, to->number)) {
            item = MscListNew<tagBLOCKLIST>(8, &g_103fa220.value);
            item->block = to;
            item->next = list;
            list = item;
        } else {
            for (item = list; item; item = item->next)
                if (item->block == to)
                    break;
        }
        item->weight += (int)(arc->count * 100000000 / block->count);
    }
    SbvFree(copy);
    return list;
}
