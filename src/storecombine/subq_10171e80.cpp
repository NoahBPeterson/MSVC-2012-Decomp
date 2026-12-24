// build: /GS
// @ 0x10171e80 forced 0,8,9,17,18,19,20,21,22,23,24,25,26,27,28,29,10,11,12,13,14,15,16/1,2,3,4,5,6,7; conv ?MscIsTupCopy@@YIHPAVTuple@@H@Z dead=1; frame align pad; reg _size$1 eax; prio _i$1 last
// Whether a store chain can be turned into a broadcast: every use of the first store's
// definition has to be a copy of a single element or a compare against a float constant.
#include <string.h>

struct tagSYM;
class TupleType {
    void Init(int, unsigned short, int);
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short size() const { return (unsigned short)bits & 0xfff; }
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    unsigned long opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char field_f;
    TupleType type;                 // 0x10
    unsigned defFlags : 2;          // 0x14
    unsigned defNo : 30;
    Tuple *def;                     // 0x18
    unsigned field_1c_lo : 4;       // 0x1c
    unsigned field_1c_hi : 28;
    unsigned short line;            // 0x20
    short field_22;
    tagSYM *sym;                    // 0x24
    union { tagSYM *reg; unsigned pas; };   // 0x28
    tagSYM *indirect;               // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    long field_38;
    unsigned char field_3c;
};
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
    char field_9[3];
    tagSYM *base;                   // 0x0c
    char field_10[0x10];
    unsigned number;                // 0x20
};
struct Chaintbl {
    int rows;
    int cols;
    Tuple *chain[4][10];            // 0x08
    TupleType type;                 // 0xa8
    int total;                      // 0xac
    int elemSize;                   // 0xb0
    int row;                        // 0xb4
    int field_b8;
    Tuple *end[10];                 // 0xbc
    Tuple *last;                    // 0xe4
    int field_e8[9];
    Tuple *packed[10];              // 0x10c
    Tuple *result;                  // 0x134
};
struct SsaUse {
    Tuple **slot;
    Tuple *use;
};
struct SsaDefUses {
    unsigned count;
    unsigned capacity;
    SsaUse *list;
};
struct ThreadState {
    char pad_0[0x114cc];
    SsaDefUses *ssaDefUses;         // 0x114cc
};
extern __declspec(thread) ThreadState tls_0;
extern const unsigned long RegAttrib[];

int PpSsaIsBroadcast(Tuple *, int);
int MscIsTupCopy(Tuple *, int);
union tagYMMVALTYPE { unsigned char bytes[0x20]; __int64 quads[4]; };
int MscIsFloatOrVectorConstant(Tuple *, tagYMMVALTYPE *);

// Keeps the two halves of a range test apart, as the original has them.
static __forceinline int AtMost(unsigned value, unsigned limit)
{
    __assume(value != 0);
    return value <= limit;
}

int __fastcall PpSsaCanBroadcast(Tuple *t, Chaintbl &chain)
{
    Chaintbl *tbl = &chain;
    if (tbl->total >= 0x20) {
        Tuple *dst = t->dst;
        if (dst->kind == 1) {
            unsigned number = dst->reg->number;
            if ((number >= 0x70 && number <= 0x7f) || (number >= 0x90 && AtMost(number, 0x15f))) {
                if (RegAttrib[number] & 1)
                    return 0;
            }
        }
    }
    if (PpSsaIsBroadcast(t, tbl->total))
        return 1;
    if (MscIsTupCopy(t, 0)) {
        tagYMMVALTYPE value;
        int total = tbl->total;
        if (MscIsFloatOrVectorConstant(t->src, &value) >= total) {
            int elem;
            int size = tbl->elemSize;
            for (elem = tbl->elemSize; elem < total; elem += size) {
                if (memcmp(&value, &value.bytes[elem], size) != 0)
                    break;
            }
            if (elem == total)
                return 1;
        }
    }
    unsigned index = t->dst->defNo;
    unsigned i = 0;
    unsigned count = tls_0.ssaDefUses[index].count;
    if (count) {
        SsaUse *use = tls_0.ssaDefUses[index].list;
        do {
            Tuple *user = use->use;
            if (user->opcode == 0x52a)
                return 0;
            int size;
            if (MscIsTupCopy(user, 0) && user->dst->kind == 1 && user->src->kind == 1)
                size = user->type.size();
            else if (user->opcode == 0x529)
                continue;
            else
                size = (*use->slot)->type.size();
            if (size > tbl->elemSize)
                return 0;
        } while (i++, use++, i < count);
    }
    return 1;
}
