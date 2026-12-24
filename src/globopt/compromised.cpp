// Whether the value of an expression can no longer be trusted.
#include "tuple.h"

struct tagBV;
// One place of a value: the values of a class are linked.
struct ValueUse {
    ValueUse *next;
    struct tagSYM *sym;          // 4
};
struct HashNode {
    HashNode *next;
    unsigned opcode;             // 4
};
struct tagSYM {
    char pad_0[0x1c];
    HashNode *node;              // 0x1c
    unsigned id;                 // 0x20
    char pad_24[0x20];
    ValueUse *uses;              // 0x44
};
struct GloboptTls {
    char pad_0[0xde10];
    tagBV *candidates;           // 0xde10
    char pad_1[0xde58 - 0xde14];
    unsigned char localFlag;     // 0xde58
};
extern __declspec(thread) GloboptTls tls_0;
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
// The state is asked for anew at each use, as an accessor would.
static __forceinline GloboptTls *State()
{
    GloboptTls *state = &tls_0;
    __assume(state != 0);
    return state;
}

// An expression is compromised when a value of its class was defined by a store that the compiler marked as writing
// through a pointer. An address (0x510) does not count the use that is its own symbol.
// @ 0x100592b0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,19,20,18; speed off; counts entry=10000000 fill L3#1=2117092/7882908 L6#1=2112858/4234 L9#1=212894/1899964 L11#1=23589/189305 L11#3=188926/379 L11#2=378/188548 L14#1=194161/17976 L24#1=192442/20797 L23#1=173364/19078 L15#1=13946/4030 L19#1=13059/5428 L18#1=12226/4541 L19#2=3708/1720; prio t298 last; shrinkwrap off
bool __fastcall GoptIsCompromisedExpression(Tuple *t)
{
    tagSYM *sym = t->dst->sym;
    if (!State()->localFlag)
        return false;
    HashNode *node = sym->node;
    if (!node)
        return false;
    ValueUse *use = sym->uses;
    if (!use)
        return false;
    if (!use->next && (node->opcode == 0x510 || node->opcode == 0x51a))
        return false;
    bool marked = SbvTestBit(State()->candidates, sym->id) != 0;
    if (t->opcode == 0x510) {
        if (marked)
            return true;
        unsigned id = t->indirectSym->id;
        for (; use; use = use->next) {
            if (use->sym->id != id && SbvTestBit(State()->candidates, use->sym->id))
                return true;
        }
    } else {
        for (; use; use = use->next) {
            if (SbvTestBit(State()->candidates, use->sym->id))
                return true;
        }
    }
    return false;
}
