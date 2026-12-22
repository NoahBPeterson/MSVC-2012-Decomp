// build: ltcg /Ob1
// Records the range of each constant argument of a call to a trackable function, or clears what cannot be tracked.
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
struct tagBLOCK {
    tagBLOCK *next;
    char field_4[0x18];
    Tuple *first;
    Tuple *last;
    char field_24[0x94];
    unsigned number;
};
struct tagFUNCINFO {
    char field_0[0x2c];
    void *field_2c;
    int field_30;
    int field_34;
    char field_38[0x7a];
    unsigned char field_b2;
    char field_b3[0x49];
    unsigned field_fc;
};
struct tagSYMBOL {
    char field_0[0x58];
    tagFUNCINFO *info;
};
struct tagFUNC {
    tagSYMBOL *sym;
    int field_4;
    tagBLOCK *entry;
    char field_c[0xdc];
    unsigned field_e8;
};
extern const unsigned long g_10001a40[];
static __forceinline int IsFixedReg(Tuple *leaf)
{
    tagSYM *reg = leaf->reg;
    return reg && reg->kind == 1 && (g_10001a40[reg->number] & 4);
}
struct tagWPARANGEDESC;
struct tagWPACONSTINFO;
struct tagWPARANGEPARAMINFO { unsigned char count; };
extern int g_103fa1b0;
extern int g_103e78a4;
extern tagWPACONSTINFO *g_103f985c;
extern tagWPARANGEDESC **g_103f9860;
// Stand-ins for the callees: what they leave in ecx and edx decides this caller's registers.
__declspec(noinline) int WpaEntryMightBeTrackable(tagSYMBOL *sym)
{
    return sym->info != 0;
}
__declspec(noinline) int MscCanReorderParams(tagSYMBOL *sym)
{
    return sym->info->field_30;
}
int MscNumActualParameters(Tuple *);
int MscNumFormalParameters(tagSYMBOL *);
tagWPARANGEPARAMINFO *WpaEntryRangeParamInfo(tagSYMBOL *);
tagWPARANGEDESC *WpaGetRangeParameterInfo(tagWPARANGEPARAMINFO *, int);
int WpaGetSSARangeInfo(Tuple *, tagWPARANGEDESC *, tagWPACONSTINFO *, tagWPARANGEDESC **);
void WpaClearRangeParamInfo(unsigned char, tagWPARANGEPARAMINFO *);
// @ 0x10107aa0 forced 0,1,2,3,23,4,5,6,7,8,9,19,20,10,11,18,12,15,16,17,13,14,21,22; frame align pad; reg _info$1 ebx
void WpaCollectCallRangeParamInfo(tagFUNC *func, Tuple *call, tagSYMBOL *sym)
{
    unsigned char index = 1;
    if (g_103fa1b0 == 1 || !sym || !g_103e78a4 || !WpaEntryMightBeTrackable(sym) || !MscCanReorderParams(sym))
        return;
    if (MscNumActualParameters(call) != MscNumFormalParameters(sym) || (func->field_e8 & 0x800000)) {
        if (sym->info)
            sym->info->field_34 = 0;
        return;
    }
    tagWPARANGEPARAMINFO *info = WpaEntryRangeParamInfo(sym);
    if (!info || !info->count)
        return;
    for (Tuple *arg = call->src->next; arg; arg = arg->next) {
        if (!(1 << arg->kind & 6))
            continue;
        Tuple *def = arg->sym->def;
        if (!def || (def->opcode != 0x50d && def->opcode != 0x524))
            continue;
        if (def->opcode == 0x50d && !WpaGetSSARangeInfo(def->dst, WpaGetRangeParameterInfo(info, index), g_103f985c, g_103f9860))
            WpaClearRangeParamInfo(index, info);
        index++;
    }
}
