// build: ltcg /Ob1
// Finds the symbols no block of each loop uses, and lists the loops with an indexed switch over such a symbol.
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
enum tagMEMPOOL { POOL_9 = 9 };
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;
    Tuple *last;
    char field_24[0x10];
    tagBV *field_34;
    char field_38[0x10];
    tagBV *field_48;
    tagBV *field_4c;
};
struct tagEXIT {
    tagBLOCK *block;
    tagEXIT *next;
};
struct tagLOOP {
    tagLOOP *next;
    tagLOOP *child;
    char field_8[0xc];
    tagBLOCK *head;
    tagBLOCK *tail;
    char field_1c[8];
    tagEXIT *exits;
    char field_28[8];
    tagLOOP *link;
    int field_34;
    tagBV *unused;
    char field_3c[0x10];
    unsigned char flags;
};
struct GRGSTATE {
    char field_0[0xdf24];
    tagLOOP *loops;
};
__declspec(thread) GRGSTATE tls_0;
tagBV *BvAllocPbv(tagMEMPOOL pool);
void SbvFree(tagBV *bv);
void SbvSetAll(tagBV *bv, unsigned long count);
void SbvCopy(tagBV *to, tagBV *from);
void SbvAnd(tagBV *to, tagBV *from);
void SbvMinus(tagBV *to, tagBV *from);
extern const unsigned __int64 BIT_masks[64];
// The node that holds the bit, or 0.
static __forceinline tagSBV *GetNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    for (tagSBV *node = bv->head; node; node = node->next)
        if (node->firstBit >= first) {
            if (node->firstBit != first)
                return 0;
            return node;
        }
    return 0;
}
// bitvect.obj's test (0x100d3900), here so that the link knows it writes no memory.
__declspec(noinline) unsigned char SbvTestBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = GetNode(bv, bit);
    if (!node)
        return 0;
    return (node->bits & BIT_masks[bit & 63]) != 0;
}
int LoopSharesExits(tagLOOP *loop);
int LoopTailsBadFlow(tagLOOP *loop);
static __forceinline tagBV *NewSet()
{
    tagBV *bv = BvAllocPbv(POOL_9);
    bv->pool = 9;
    return bv;
}
// @ 0x1016ae80 forced 0,25,26,1,2,3,4,5,6,7,24,8,9,10,11,12,19,20,22,23,13,14,15,16,18,17,21; frame align on; reg _head$1 eax
void InitLoopRefdSyms(tagLOOP *loop, unsigned long count)
{
    tagBV *refd = NewSet();
    for (; loop; loop = loop->next) {
        tagBV *unused = NewSet();
        loop->unused = unused;
        SbvSetAll(unused, count);
        if (!(loop->flags & 1) && !LoopSharesExits(loop) && !LoopTailsBadFlow(loop)) {
            SbvCopy(refd, loop->head->field_48);
            for (tagEXIT *exit = loop->exits; exit; exit = exit->next)
                SbvAnd(refd, exit->block->field_4c);
            SbvMinus(unused, refd);
            tagBLOCK *head = loop->head;
            if (head == loop->tail) {
                Tuple *last = head->last;
                Tuple *t;
                for (t = head->first; t != last; t = t->next) {
                    Tuple *dst;
                    if ((t->flags & 1) && (dst = t->dst) && dst->kind == 6 && dst->opcode == 0x4fe) {
                        Tuple *index = dst->src;
                        if (index->reg && index->reg->kind == 2) {
                            unsigned long bit = *(unsigned long *)index->sym->field_38;
                            if (!SbvTestBit(head->field_34, bit) && SbvTestBit(head->field_48, bit))
                                break;
                        }
                    }
                }
                if (t != last) {
                    loop->link = tls_0.loops;
                    tls_0.loops = loop;
                }
            }
        }
        InitLoopRefdSyms(loop->child, count);
    }
    SbvFree(refd);
}
