// build: /O2
// Whether anything still reads or writes the home location of a register parameter.
struct tagSYM;
enum { KIND_REG = 1, TUPLE_IS_INSTR = 1 };
class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}       // inlined in the original's rare blocks too
};
class Tuple {
public:
    void *vtable;
    Tuple *next;                 // 0x04
    int opcode;
    unsigned char kind;          // 0x0c
    unsigned char flags;
    char field_e[2];
    TupleType type;              // 0x10
    char field_14[0x10];
    tagSYM *sym;                 // 0x24
    tagSYM *reg;
    union { int field_2c; tagSYM *indirectSym; };
    Tuple *src;                  // 0x30
    Tuple *dst;                  // 0x34
    int field_38;                // of an indirect leaf: its offset

    static Tuple *FindNext(Tuple *t, unsigned char kind);
    static void Remove(Tuple *t, int how);
};

struct tagFUNC;
struct MdmBlock {
    char field_0[0x1c];
    Tuple *first;
};
struct MdmBlockList {
    MdmBlock *head;
};
// An entry of the list at tagFUNC::regions.
struct MdmRegion {
    int field_0;
    int kind;
    char field_8[0x48 - 8];
    tagFUNC *func;               // the function of its own that some kinds have
};
struct MdmRegionList {
    MdmRegion *region;
    MdmRegionList *next;
};
struct tagFUNC {
    char field_0[8];
    MdmBlockList *blocks;
    char field_c[0x30 - 0xc];
    MdmRegionList *regions;
    char field_34[0x8c - 0x34];
    int homeCount;               // the number of parameters with a home location
};
struct tagSYM {
    char field_0[0xc];
    tagSYM *full;
    char field_10[0x10];
    int number;
};
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYM *sym;
};
extern __declspec(thread) char tls_8[];

tagSYMLIST *StkGetOverlayedSyms(tagSYM *sym);
unsigned long LoMoveOpcode(TupleType type);

static __forceinline int IsIndirect(unsigned char kind) { int mask = (1 << kind) & 0x60; if (!mask) return 0; return mask; }
static __forceinline unsigned char KindOf(Tuple *t) { unsigned char kind = t->kind; __assume(t != 0); return kind; }
static __forceinline Tuple *FirstTuple(tagFUNC *func) { return func->blocks->head->first; }
static __forceinline tagFUNC *FuncOf(MdmRegion *region, tagFUNC *func)
{
    int type = region->kind;
    if (type == 2)
        return func;
    if (type == 7 || type == 8 || type == 5 || type == 6)
        return region->func;
    return 0;
}
static __forceinline bool FullOf(Tuple *leaf, tagSYM **full)
{
    unsigned char kind = KindOf(leaf);
    if (kind != 3) {
        if (IsIndirect(kind)) {
            tagSYM *base = leaf->indirectSym;
            if (base) {
                *full = base->full;
                return true;
            }
        }
        if (kind != 2)
            return false;
    }
    *full = leaf->sym->full;
    return true;
}

static __forceinline unsigned long OpOf(Tuple *t) { __assume(t != 0); return t->opcode; }

// @ 0x1008fc00 forced 0,2,3,4,5,6,7,58,16,17,18,19,20,21,23,24,25,29,30,26,27,28,10,11,12,33,34,41,42,22,59,51,52,53,54,55,56,57,35,36,37,38,39,44,45,46,40~,8,9,47,48,49,50,13,14,15,31,32,60,61,43/1~; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; copyprop L61#2 off; reg _n$1 ebx; counts entry=1000 fill L11#1=1/9 L15#1=1/0 L21#1=1/99 L22#1=99/1 L31#1=0/1 L37#1=0/1 L37#3=1/0 L39#2=1/0 L4#2=99/1 L45#1=1/0 L48#1=1/9 L53#1=1/99 L62#1=1/0 L66#3=0/1 L66#4=99/1 L7#1=0/1 L17#1=1/1 L17#2=1/1 L17#3=1/1 L17#4=1/1 L68#2=1/0 L68#3=1/1
int MdmUsesOneParamHomeLocation(tagFUNC *func, tagSYM *sym, int n)
{
    char *state = tls_8;
    __assume(state != 0);
    if (*(int *)(state + 0x116b0) && n < func->homeCount)
        return 1;
    tagSYMLIST *overlayed = StkGetOverlayedSyms(sym);
    if (!overlayed && n >= func->homeCount)
        return 0;

    tagSYM *full = sym->full;
    for (MdmRegionList *entry = func->regions; entry; entry = entry->next) {
        MdmRegion *region = entry->region;
        int type = region->kind;
        tagFUNC *owner;
        if (type == 2)
            owner = func;
        else if (type == 7 || type == 8 || type == 5 || type == 6) {
            if ((owner = region->func) == 0)
                continue;
        } else continue;
        for (Tuple *t = FirstTuple(owner); t; t = t->next) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            Tuple *leaf = t->src;
            int pass = 0;
            for (;;) {
                if (!leaf) {
                    if (pass++)
                        break;
                    leaf = t->dst;
                    if (!leaf)
                        break;
                }
                do { tagSYM *base = 0;
                tagSYM *usedFull = 0;
                unsigned char kind = KindOf(leaf);
                if (kind != 3 && IsIndirect(kind) && (base = leaf->indirectSym) != 0) {
                    usedFull = base->full;
                } else if (kind == 3 || kind == 2) {
                    usedFull = leaf->sym->full;
                } else {
                    break;
                }

                if (usedFull == full)
                    return 1;
                tagSYMLIST *l = overlayed;
                if (overlayed) {
                    do {
                        if (l->sym->full == usedFull)
                            return 1;
                        l = l->next;
                    } while (l);
                } } while (0);
                leaf = leaf->next;
            }
        }
    }

    Tuple *first = FirstTuple(func);
    for (Tuple *instr = first; instr && instr->opcode != 0x595; instr = instr->next) {
        if (!(instr->flags & TUPLE_IS_INSTR))
            continue;
        for (Tuple *dst = instr->dst; dst; dst = dst->next) {
            if (dst->kind == 6 && dst->src && dst->src->kind == KIND_REG && dst->src->reg->number == 5
                && !dst->dst && !dst->field_2c && *(volatile int *)&n * 8 + 8 == dst->field_38) {
                Tuple *stop = Tuple::FindNext(first, 0x16);
                if (stop && (stop->opcode == 0x595 || stop->opcode == 0x596) && OpOf(instr) == LoMoveOpcode(dst->type)) {
                    Tuple::Remove(instr, 0);
                    return 0;
                }
                return 1;
            }
        }
    }
    return 0;
}
