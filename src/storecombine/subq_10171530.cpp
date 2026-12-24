// Follow a store's SSA operands until the chain reaches memory or a broadcast.
#include "tuple.h"

struct Chaintbl {
    int chains, length;
    Tuple *entries[4][10];
    TupleType vectorType;
    int width, elementSize;
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[0x20 - 9];
    unsigned number;
};

struct UseList {
    int count;
    int field_4;
    void *uses;
};

extern const __int64 Opcode_dope[];
extern const char Opcode_oprnum[];
extern const unsigned long RegAttrib[];
extern __declspec(thread) UseList *tls_114cc;

unsigned long PpSsaGetPackedOpcode(Tuple *, int);
Tuple *PpSsaHasMemLeaf(Tuple *, long *);
int PpSsaAddTupleToChaintbl(Chaintbl &, Tuple *, int, int);
int PpSsaCanBroadcast(Tuple *, Chaintbl &);

static __forceinline bool HasRegisterDef(Tuple *leaf)
{
    return leaf->kind == KIND_REG && leaf->reg && leaf->reg->kind == 1 &&
           !(RegAttrib[leaf->reg->number] & 4) && leaf->ud_link;
}

static __forceinline int Uses(Tuple *def)
{
    return tls_114cc[(unsigned)def->field_14 >> 2].count;
}

// @ 0x10171530 forced 0,29,1,2,3,4,5,6,8,17,7,18,19,20,21,22,23,24,25,26,27,28,31,32,33,35,9,10,11,12,13,14,15,16,30,34; frame align pad; conv ?PpSsaHasMemLeaf@@YIPAVTuple@@PAV1@PAJ@Z dead=1; reg t424 ecx; reg t436 eax
int PpSsaFindChainFromStoreHelper(Chaintbl &chain, Tuple *t, int row, int index)
{
    for (;;) {
        if (chain.entries[row][0]->field_2c != t->field_2c)
            return 0;
        if (PpSsaGetPackedOpcode(t, chain.width) == 0x4f6)
            return 0;
        Tuple *mem = PpSsaHasMemLeaf(t, 0);
        if (mem && ((mem->operandFlags & 0x100) ||
                    ((unsigned short)mem->type.bits & 0xfff) != chain.elementSize))
            return 0;

        if (!(Opcode_dope[t->opcode] & 0x800) || Opcode_oprnum[t->opcode] != 2) {
            Tuple *other = t->src->next;
            if (HasRegisterDef(other)) {
                Tuple *def = other->ud_link;
                if (Uses(def) * chain.elementSize < chain.width)
                    return 0;
                if (row == 0 && !PpSsaCanBroadcast(def->prev, chain))
                    return 0;
            } else if (mem != other)
                return 0;
        }

        Tuple *first = t->src;
        if (mem != first) {
            if (!HasRegisterDef(first))
                return 0;
            int count = Uses(first->ud_link);
            if (count * chain.elementSize < chain.width) {
                // Continue through a single use. Adding a tuple may change its links.
                if (count != 1 || !PpSsaAddTupleToChaintbl(chain, t, row, index))
                    return 0;
                t = first->ud_link->prev;
                ++index;
                continue;
            }
            if (row == 0 && !PpSsaCanBroadcast(first->ud_link->prev, chain))
                return 0;
        }
        return PpSsaAddTupleToChaintbl(chain, t, row, index);
    }
}
