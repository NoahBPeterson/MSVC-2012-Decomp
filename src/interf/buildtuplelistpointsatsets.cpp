// Adds the symbols a list of instructions reads and writes to the points-to sets of an inline assembly block.
struct tagSYM;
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
    static Tuple *MakeSym(unsigned long, TupleType, tagSYM *);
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
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    unsigned __int64 bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
    unsigned char pool;
};
struct tagPAS {
    tagPAS *next;
    tagSYM *sym;
};
enum tagMEMPOOL { POOL_1 = 1, POOL_5 = 5, POOL_8 = 8 };
tagPAS *AddToPas(tagPAS *list, tagSYM *sym, int);
tagBV *BvAllocPbv(tagMEMPOOL pool);
void SbvSetBit(tagBV *bv, unsigned long bit);
struct tagASMINFO {
    int field_0;
    tagPAS *written;
    tagPAS *read;
    tagBV *indirs;
    int field_10[3];
    int flags;
};
static __forceinline bool IsKind(unsigned char kind, int wanted)
{
    unsigned char copy = kind;
    __assume(copy <= 0x7f);
    return copy == wanted;
}
extern const unsigned long SymExtractOpcode[];
void ProcessOprGoingGlobal(Tuple *t, tagBV *bv);
void AdjustAsmInfoForCall(Tuple *t, tagASMINFO *info);
// @ 0x101919b0 forced 0,3,4,47,5,12,46,13,14,15,16,17,18,22,23,24,25,26,27,28,19,20,21,48/1,2,6,7,8,9,10,11,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45; frame align pad
void BuildTupleListPointsAtSets(Tuple *first, Tuple *last, tagBV *global, int writes, int reads, tagASMINFO *info, bool indirs)
{
    int nested = last && last->kind == 0x1a;
    for (Tuple *t = first; t != last; t = t->next) {
        if (nested && IsKind(t->kind, 0x1a)) {
            Tuple *inner = t->dst;
            while (inner && inner != last)
                inner = inner->next;
            if (inner == last)
                return;
        }
        if (!(t->flags & 1))
            continue;
        if (reads)
            for (Tuple *src = t->src; src; src = src->next) {
                tagSYM *sym;
                unsigned char kind = src->kind;
                if (kind < 2)
                    continue;
                if (kind <= 3)
                    sym = src->sym;
                else if (kind <= 4)
                    continue;
                else if (src->kind > 6)
                    continue;
                else
                    sym = src->indirect;
                if (sym && sym->kind != 3) {
                    info->read = AddToPas(info->read, (tagSYM *)sym->owner, 0);
                    if (global)
                        ProcessOprGoingGlobal(Tuple::MakeSym(SymExtractOpcode[sym->kind], src->type, sym), global);
                }
            }
        if (writes) {
            if (t->kind == 0xe)
                AdjustAsmInfoForCall(t, info);
            for (Tuple *dst = t->dst; dst; dst = dst->next) {
                tagSYM *sym;
                switch (dst->kind) {
                case 2:
                    sym = dst->sym;
                    break;
                case 6:
                    sym = dst->indirect;
                    if (indirs && dst->field_28) {
                        if (!info->indirs) {
                            tagBV *bv = BvAllocPbv(POOL_8);
                            bv->pool = 8;
                            info->indirs = bv;
                        }
                        SbvSetBit(info->indirs, dst->field_28);
                    }
                    break;
                default:
                    continue;
                }
                if (sym && sym->kind != 3)
                    info->written = AddToPas(info->written, (tagSYM *)sym->owner, 0);
            }
        }
    }
}

