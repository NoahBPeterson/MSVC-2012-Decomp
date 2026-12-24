// Decides whether the ?: in t is worth lowering without jumps.
class Tuple;
struct tagSYM {
    char field_0[8];
    unsigned char kind;                         // 8
    char field_9[0xf];
    Tuple *def;                                 // 18
};
class Tuple {
public:
    int field_0;                                // 0
    Tuple *next;                                // 4
    int opcode;                                 // 8
    unsigned char kind;                         // c
    unsigned char marks;                        // d
    char field_e[2];
    unsigned type;                              // 10
    char field_14[4];
    Tuple *prev;                                // 18
    unsigned flags;                             // 1c
    char field_20[4];
    tagSYM *sym;                                // 24
    char field_28[8];
    Tuple *src;                                 // 30
    Tuple *dst;                                 // 34
    char field_38[4];
    unsigned char field_3c;                     // 3c
};

struct ThreadState {
    char pad_0[0xdcf4];
    unsigned field_dcf4;                        // dcf4
    char pad_1[0x10];
    unsigned field_dd08;                        // dd08
    char pad_2[0x123f4 - 0xdd0c];
    unsigned field_123f4;                       // 123f4
};
extern __declspec(thread) ThreadState tls_0;

class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
    T value;
public:
    __forceinline operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern unsigned char g_10006140[];
typedef Tuple *(*Pattern)(Tuple *, unsigned *, int);
extern Pattern const g_100060c4[3];

int __fastcall LoIsAlignedLoadCandidate(Tuple *t);

// Written out at every test, not kept in a local: the original tests the mask twice.
static __forceinline int IsInt(unsigned bits)
{
    return (1 << (bits >> 12 & 0x1f)) & 0x1e;
}

// A register or variable leaf that has a definition of its own.
static __forceinline int IsDefinedLeaf(Tuple *t)
{
    return t->kind != 7 && ((1 << t->kind) & 6) && t->sym->def;
}

// @ 0x10045050 forced 0,1,2,5,7,8,9,10,11,14,17,18,21,23,19,20,22,15,16~,12,13~,3,4~,6~
int __fastcall QuesNoJumpsNeeded(Tuple *t)
{
    Tuple *l;
    Tuple *d;

    if (tls_0.field_dcf4 == 0 || FWvmSafe != 0)
        return 0;
    if (!IsInt(t->src->sym->def->type) && (t->field_3c == 1 || t->field_3c == 2))
        return 0;
    if (!IsInt(t->src->sym->def->type) && tls_0.field_123f4 != 0)
        return 0;
    if (!IsInt(t->dst->type))
        return 0;
    l = t->src->next;
    d = l->next;
    if (LoIsAlignedLoadCandidate(l) || LoIsAlignedLoadCandidate(d))
        return 0;
    if (tls_0.field_dd08 != 0 && (IsDefinedLeaf(l) || IsDefinedLeaf(d)))
        return 0;
    for (unsigned i = 0; i < 3; ++i) {
        unsigned cost;
        unsigned limit;
        g_100060c4[i](t, &cost, 0);
        limit = g_10006140[tls_0.field_dd08 == 0];
        if (cost < limit)
            return 1;
    }
    return 0;
}
