// @ 0x1014f120 forced 0,1,7,8,9,13,14,10,12,2,4,3,5,6,15,17,19,21,22,23,24,25,26,16~,11,20,18/27,28; counts entry=1000 bi@9.0=0:0:0 fill; speed off; reg _t$1 edi; reg _result$1 esi
// Whether every use of a tuple's definition is a compare against zero.

struct tagSYM;
struct tagBLOCK;

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(unsigned b) : bits(b) {}
};

class Tuple {
public:
    void *vtable;                 // 0x00
    Tuple *next;                  // 0x04
    int opcode;                   // 0x08
    unsigned char kind;           // 0x0c
    unsigned char flags;          // 0x0d
    unsigned char field_e;        // 0x0e
    unsigned char condition;      // 0x0f
    TupleType type;               // 0x10
    int field_14;                 // 0x14
    Tuple *prev;                  // 0x18
    union { tagBLOCK *block; unsigned operandFlags; };  // 0x1c
    unsigned short line;          // 0x20
    unsigned short field_22;      // 0x22
    union { int field_24; tagSYM *sym; };               // 0x24
    __int64 value;                // 0x28
    Tuple *src;                   // 0x30
    Tuple *dst;                   // 0x34

    static Tuple *FindUse(Tuple *t, Tuple **out);
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;           // 0x08
    char field_9[3];
    tagSYM *field_c;              // 0x0c
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                 // 0x1c
};

struct tagFLOWGRAPH {
    tagBLOCK *entry;
};

struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;          // 0x08
};

// The thread's state from offset 8 on; tls_dccc at 0xdccc of the thread's block.
struct ThreadState {
    char pad_0[0xdcc4];
    tagFUNC *func;                // 0xdccc
};
extern __declspec(thread) unsigned char tls_0[0xdcd0];

unsigned char CCPTupCondcode(Tuple *);

static __forceinline int KindMask(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

int CgiAllUsesCompareWithZero(Tuple *tuple, int checkAll, int *allZero)
{
    tagSYM *sym = tuple->dst->sym->field_c;
    ThreadState *state = (ThreadState *)&tls_0[8];
    __assume(state != 0);
    Tuple *t = state->func->graph->entry->first;
    int result = 1;
    unsigned uses = 0;
    while (t) {
        if (t->flags & 1) {
            for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
                if (!KindMask(leaf->kind))
                    continue;
                if (leaf->sym->kind != 3 || leaf->sym->field_c != sym)
                    continue;
                if (++uses > 1 && checkAll)
                    return 0;
                if (leaf->operandFlags & 0x80)
                    return 0;
                if (t->opcode != 0x32 && t->opcode != 0x53d)
                    return 0;
                Tuple *other = t->src;
                if (other == leaf)
                    other = other->next;
                if (other->kind != 7 || other->value != 0)
                    return 0;
                if (allZero) {
                    unsigned char cc = CCPTupCondcode(Tuple::FindUse(t, 0));
                    if (cc != 1 && cc != 2)
                        result = 0;
                }
            }
        }
        t = t->next;
    }
    if (allZero)
        *allZero = result;
    return 1;
}
