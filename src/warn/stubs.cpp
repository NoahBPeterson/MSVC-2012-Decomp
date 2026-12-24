// Warning passes (warn.obj): the search for uses of a symbol after an instruction, and the recursive use search (still a stub).
// The declarations are written out here, as far as these functions use them.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
enum tagMEMPOOL { };

struct tagBV {
    char field_0[4];
    unsigned char pool;                                 // 0x04
};

struct tagSYM {
    char pad_0[0x0c];
    tagSYM *base;                                       // 0x0c: the symbol this one is a part of
    char pad_10[8];
    int field_18;                                       // 0x18
    char pad_1c[8];
    int size;                                           // 0x24
    int offset;                                         // 0x28
};

class Tuple;

// One edge of the flow graph.
struct tagBLOCKLIST {
    tagBLOCKLIST *next;                                 // 0x00
    char pad_4[8];
    struct tagBLOCK *block;                             // 0x0c
};

struct tagBLOCK {
    tagBLOCK *next;                                     // 0x00
    char pad_4[8];
    tagBLOCKLIST *succs;                                // 0x0c
    char pad_10[0x0c];
    Tuple *first;                                       // 0x1c
    Tuple *last;                                        // 0x20
    char pad_24[0xb8 - 0x24];
    unsigned long number;                               // 0xb8
};

class Tuple {
public:
    void *vtable;                                       // 0x00
    Tuple *next;                                        // 0x04
    int opcode;                                         // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char flags;                                // 0x0d
    char pad_e[0x24 - 0x0e];
    tagSYM *sym;                                        // 0x24
    char pad_28[0x34 - 0x28];
    Tuple *dst;                                         // 0x34

    static tagBLOCK *FindBlock(Tuple *t);
    static Tuple *FindSrcSym(Tuple *t, tagSYM *sym);
    static Tuple *FindDstSym(Tuple *t, tagSYM *sym);
    static Tuple *FindUse(Tuple *t, Tuple **use);
};

struct tagTUPLELIST {
    Tuple *tup;                                         // 0x00
    tagTUPLELIST *next;                                 // 0x04
};

enum { TUPLE_IS_INSTR = 1 };
enum { OP_ASSIGN_ADDR = 0x510 };

#define KIND_BIT(t) (1 << (t)->kind)

char *getmem(unsigned pool, unsigned size);
tagBV *BvAllocPbv(tagMEMPOOL pool);
void SbvSetBit(tagBV *bv, unsigned long bit);
unsigned char SbvTestBit(tagBV *bv, unsigned long bit);

// The walk of WarnFindMultipleUse; a use it cannot follow ends it with 0.
static __forceinline int FindMultipleUse(Tuple *t, tagSYM *sym, tagTUPLELIST **list)
{
    int found = 0;
    *list = 0;
    Tuple *start = t->next;
    tagBLOCK *block = Tuple::FindBlock(t);
    tagBV *killed = BvAllocPbv((tagMEMPOOL)8);
    killed->pool = 8;
    tagBV *reached = BvAllocPbv((tagMEMPOOL)8);
    reached->pool = 8;
    SbvSetBit(reached, block->number);
    do {
        unsigned long number = block->number;
        if (!SbvTestBit(killed, number) || SbvTestBit(reached, number)) {
            for (Tuple *tup = block->first->next; tup != block->last; tup = tup->next) {
                if (!tup)
                    break;
                if (start) {
                    if (start != tup)
                        continue;
                    start = 0;
                }
                if (tup->flags & TUPLE_IS_INSTR) {
                    if (Tuple::FindSrcSym(tup, sym)) {
                        Tuple *use = tup;
                        if (tup->opcode == OP_ASSIGN_ADDR) {
                            Tuple *dst = tup->dst;
                            if (!(KIND_BIT(dst) & 6) || !dst->sym->field_18)
                                return 0;
                            use = Tuple::FindUse(tup, 0);
                        }
                        if (use) {
                            tagTUPLELIST *entry = (tagTUPLELIST *)getmem(8, 8);
                            entry->next = *list;
                            entry->tup = use;
                            *list = entry;
                            found = 1;
                        }
                    }
                    if (Tuple::FindDstSym(tup, sym)) {
                        SbvSetBit(killed, number);
                        break;
                    }
                } else if (KIND_BIT(tup) & 0xffe && KIND_BIT(tup) & 6) {
                    tagSYM *other = tup->sym;
                    if (other == sym
                        || other->base == sym->base && other->offset < sym->size + sym->offset
                            && sym->offset < other->size + other->offset) {
                        SbvSetBit(killed, number);
                        break;
                    }
                }
            }
        }
        bool fromReached = SbvTestBit(reached, number) != 0;
        for (tagBLOCKLIST *succ = block->succs; succ; succ = succ->next)
            if (!fromReached)
                SbvSetBit(killed, succ->block->number);
            else
                SbvSetBit(reached, succ->block->number);
        block = block->next;
    } while (block);
    return found;
}

// @ 0x101ec340 forced reg t386 eax; frame align pad; order 0 5 < 1 < 4
int WarnFindMultipleUse(Tuple *t, tagSYM *sym, tagTUPLELIST **list)
{
    int found = FindMultipleUse(t, sym, list);
    _ReadWriteBarrier();
    if (!found)
        *list = 0;
    return found;
}

struct tagFUNC;

// @ 0x101ebf70 open other: recursive use search with nesting depth, not byte-exact
int RecursivelyFindUseWithoutDef(tagFUNC *f, tagBLOCK *b, unsigned long x)
{
    return 0;
}
