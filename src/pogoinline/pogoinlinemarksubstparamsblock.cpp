// Marks the parameters that a block uses and the ones it changes.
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
    static bool EquivType(const TupleType &a, const TupleType &b);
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
struct TLSTYPES { char field_0[0xdc98]; TupleType type; };
extern __declspec(thread) unsigned tls_8[];
static __forceinline const TupleType &PointerType()
{
    TLSTYPES *types = (TLSTYPES *)tls_8;
    __assume(types != 0);
    return types->type;
}
int PogoInlineGetSymParamNumber(Tuple *, tagSYM *, tagSYM *);
int PogoInlineGetParamNumber(Tuple *, Tuple *, tagSYM *);
void SbvSetBit(tagBV *, unsigned long);
// @ 0x10210d60 forced frame align pad
void PogoInlineMarkSubstParamsBlock(tagBLOCK *block, tagSYM *result, Tuple *entry, tagBV *used, tagBV *changed, int hot)
{
    for (Tuple *t = block->first->next; t != block->last; t = t->next) {
        if (!(t->flags & 1))
            continue;
        for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
            if ((leaf->kind == 2 || leaf->kind == 3) && leaf->sym->kind == 5) {
                int number = PogoInlineGetSymParamNumber(entry, leaf->sym, result);
                if (hot)
                    SbvSetBit(used, number);
                if (leaf->kind == 3 || (leaf->leafFlags & 0x100) ||
                    !TupleType::EquivType(leaf->type, PointerType()))
                    SbvSetBit(changed, number);
            } else if (leaf->kind == 6 && leaf->src->sym->kind == 5) {
                int number = PogoInlineGetParamNumber(entry, leaf->src, result);
                if (hot)
                    SbvSetBit(used, number);
                if (leaf->leafFlags & 0x100)
                    SbvSetBit(changed, number);
            }
        }
        if (t->opcode == 0x53d)
            continue;
        for (Tuple *leaf = t->dst; leaf; leaf = leaf->next)
            if (leaf->kind == 2 && leaf->sym->kind == 5)
                SbvSetBit(changed, PogoInlineGetParamNumber(entry, leaf, result));
    }
}
