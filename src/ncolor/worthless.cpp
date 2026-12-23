// build: /O2 /Oy-
// Weight each global register's loads and stores, then spill the
// unprofitable candidates and remove them from block liveness sets.
enum tagMEMPOOL { MP_0 = 0, MP_8 = 8 };
struct tagBV {
    void *head;
    signed char pool;
};
tagBV *BvAllocPbv(tagMEMPOOL);
void SbvSetBit(tagBV *, unsigned long);
void SbvMinus(tagBV *, tagBV *);
void SbvFree(tagBV *);

class Tuple;
struct tagBLOCK {
    tagBLOCK *next;
    char pad_4[0x14];
    unsigned flags;
    Tuple *first;
    char pad_20[0x28];
    tagBV *in;
    tagBV *out;
    char pad_50[0x6e];
    short depth;
};
struct tagFLOWGRAPH {
    tagBLOCK *head;
};
struct tagFUNC {
    char pad_0[8];
    tagFLOWGRAPH *graph;
    char pad_c[0xd8];
    unsigned flags;
};
struct tagSYM {
    int field_0;
    tagSYM *base;
    unsigned char kind;
    char pad_9[0x17];
    unsigned index;
    char pad_24[8];
    tagBLOCK *first;
    tagBLOCK *last;
    tagSYM *next;
    char pad_38[0xc];
    int benefit;
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    char pad_e[0x16];
    tagSYM *sym;
    union {
        tagBLOCK *block;
        tagSYM *reg;
    };
    int field_2c;
    Tuple *src;
    Tuple *dst;
};

struct CandidateTable {
    char pad_8[0xca18];
    tagSYM *bucket[1024];
    char pad_da20[0xdd08 - 0xda20];
    int speed;
};
extern __declspec(thread) CandidateTable tls_8;

// The original adds the table's offset to the thread's block first: it had a pointer to the table that is known
// not to be null.
static __forceinline CandidateTable *Candidates()
{
    CandidateTable *table = &tls_8;
    __assume(table != 0);
    return table;
}

int CmdLoadCost(tagSYM *);
int CmdStoreCost(tagSYM *);
int NColSpillGlobreg(tagFUNC *, tagSYM *);
void ColRemoveGlobregFromHashTable(tagSYM *, int);

// @ 0x10055f10 forced 0,1,4,5,6,7,8,9,38,11,12,13,47,48,51,49,50,14,15,16,17,18,19,20,21,2,3,42,43,44,45,46,52,53,66,54,22,23,33,59,25,26,60,61,34,35,29,30,31,32,65,10,39,40,41,36,62,37/55,56,57,58,63,64,24,27,28; counts entry=1000 fill L6#1=4/6 L7#1=4/6 L8#1=6/4 L8#2=1/99 L11#1=2/8 L13#1=9/1 L15#2=3/7 L22#1=1/9 L23#1=99/1 L26#1=1/99 L26#2=1/0 L28#1=9/1 L31#1=1/9 L40#1=7/3 L42#1=8/2 L45#1=2/8 L55#1=1/99 L57#1=6/4 L59#1=1/9 L60#1=6/4 L63#1=99/1 L68#1=8/2 L76#1=6/4; reg _reg$1#2 ebx
void NColHandleWorthlessCandidates(tagFUNC *func)
{
    unsigned char hasHandler = 0;
    int weight = 1;
    tagBLOCK *block = 0;
    int bias;                                       // set at every block's first tuple
    for (Tuple *t = func->graph->head->first; t; t = t->next) {
        if (!(t->flags & 1)) {
            if (t->kind == 0x19 && t->block) {
                block = t->block;
                bias = 0;
                if (Candidates()->speed) {
                    // Five nested loops at most. The original reads the depth twice, by both names of the block.
                    weight = 1 << (t->block->depth >= 5 ? 5 : block->depth);
                } else if ((func->flags & 0x4000000) &&
                           ((block->flags & 0x200) || (t->next && t->next->opcode == 0x572))) {
                    hasHandler = 1;
                    bias = -10;
                }
            }
            continue;
        }
        for (Tuple *s = t->src; s; s = s->next) {
            if (s->kind != 1)
                continue;
            tagSYM *reg = s->reg;
            if (!reg || reg->kind != 2)
                continue;
            if (!reg->first)
                reg->first = block;
            reg->last = block;
            if (t->opcode == 0x519)
                reg->benefit += bias - CmdStoreCost(s->sym) * weight;
            else
                reg->benefit += CmdLoadCost(s->sym) * weight;
        }
        for (Tuple *d = t->dst; d; d = d->next) {
            if (d->kind != 1)
                continue;
            tagSYM *reg = d->reg;
            if (!reg || reg->kind != 2)
                continue;
            if (!reg->first)
                reg->first = block;
            reg->last = block;
            if (t->opcode == 0x518)
                reg->benefit += bias - CmdLoadCost(d->sym) * weight;
            else
                reg->benefit += CmdStoreCost(d->sym) * weight;
        }
    }

    // With a handler, discard only negative-benefit candidates spanning
    // distinct blocks. Without one, also consider a zero in a single block.
    tagBV *removed = 0;
    for (int i = 0; i < 1024; ++i) {
        tagSYM *next;
        for (tagSYM *reg = Candidates()->bucket[i]; reg; reg = next) {
            next = reg->next;
            if (hasHandler) {
                if (reg->benefit >= 0 || reg->first == reg->last || reg->base->kind == 0xd)
                    continue;
            } else {
                if ((reg->benefit >= 0 && (reg->benefit || reg->first != reg->last)) || reg->base->kind == 0xd)
                    continue;
            }
            if (!NColSpillGlobreg(func, reg))
                continue;
            if (!removed) {
                removed = BvAllocPbv(MP_8);
                removed->pool = MP_8;
            }
            SbvSetBit(removed, reg->index);
            ColRemoveGlobregFromHashTable(reg, 0);
        }
    }
    if (removed) {
        for (tagBLOCK *b = func->graph->head; b; b = b->next) {
            SbvMinus(b->in, removed);
            SbvMinus(b->out, removed);
        }
        SbvFree(removed);
    }
}
