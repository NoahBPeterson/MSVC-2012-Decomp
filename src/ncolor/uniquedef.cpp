// build: ltcg
// The one definition of a lifetime that reaches a load.
#include "tuple.h"
#include "accessors.h"
CHECKED_READ(pos)
CHECKED_READ(defs)
CHECKED_READ(next)
CHECKED_READ(opcode)

struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned num;
};
struct tagNCOLLIFETIME {
    char pad_0[0x14];
    tagNCOLTUPNUMLIST *defs;
};
struct tagNCOLLOAD {
    char pad_0[0x14];
    unsigned pos;
    int field_18;
    unsigned char flags;
};
struct AllocatorState {
    char pad_0[0xf648];
    unsigned *blockOf;
    Tuple **tuples;
};
struct ThreadBlock {
    char pad_0[8];
    AllocatorState state;
};
__declspec(thread) ThreadBlock tls_0;
int NColPointReachesPoint(unsigned, unsigned);
// The matched text is in intervening.cpp; the body stands here again because the code below depends on the registers
// that it leaves alone.
__declspec(noinline) int NColInterveningDef(unsigned a, unsigned b, tagNCOLTUPNUMLIST *list)
{
    unsigned block = tls_0.state.blockOf[b];
    for (; list; list = list->next) {
        unsigned num = list->num;
        if (num == a || tls_0.state.blockOf[num] != block)
            continue;
        if (num < b ? (a < num || a >= b) : (a >= b && a < num))
            return 1;
    }
    return 0;
}

// The result is a single reaching definition, or zero. The optional list may
// still hold several definitions with matching opcodes and equivalent sources.
// @ 0x100c9ee0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,22,23,24,20,21,27,25,26; speed off; counts entry=10000000 fill @17=19124223 @18=570873 @29=3425035 @30=16268919 @37=32538 @38=16236381 @41=284869 @42=15952654 @45=6267114 @46=9685540 @57=5412508 @58=854606 @65=1709 @66=852897 @69=9952174 @70=19944 @77=9715096 @78=3714595
unsigned NColUniqueReachingDef(tagNCOLLIFETIME *life, tagNCOLLOAD *load, unsigned *base)
{
    unsigned pos = Read_pos(load);
    unsigned result = 0;
    int multiple = 0;
    Tuple *first = 0;
    if (base)
        *base = 0;
    tagNCOLTUPNUMLIST *p = Read_defs(life);
    if (p) {
        unsigned *defs = base;
        do {
            unsigned def = p->num;
            if ((def == pos && (load->flags & 1)) ||
                (NColPointReachesPoint(def, pos) && !NColInterveningDef(def, pos, life->defs))) {
                if (base) {
                    Tuple *instr = tls_0.state.tuples[def];
                    if (!first)
                        first = instr;
                    else if (Read_opcode(first) != Read_opcode(instr) ||
                             !Tuple::LeafListsAreEquivalent(first->src, instr->src)) {
                        *base = 0;
                        return 0;
                    }
                    *defs++ = def;
                    *defs = 0;
                }
                if (result)
                    multiple = 1;
                result = def;
            }
            p = Read_next(p);
        } while (p);
        if (multiple)
            return 0;
    }
    return result;
}
