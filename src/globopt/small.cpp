// Small helpers of the global optimiser: list pool set-up, condition codes, whether a tuple can be CSEd.
#include "context.h"

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition : 5;                  // the condition code
    unsigned char : 3;
    char pad_10[0x1c];
    int field_2c;
    Tuple *src;
    Tuple *dst;
    int field_38;
    unsigned char field_3c;                       // on a kind 0x10 use: the condition code
    static Tuple *FindUse(Tuple *t, Tuple **def);
    static unsigned char QuerySideEffectHelper(Tuple *t, unsigned char flag);
};

enum tagMEMPOOL { POOL_GOPTLIST = 6 };
void freemem(tagMEMPOOL pool);

// @ 0x101ac530 exact
unsigned char GoptSetInstrBlock(Tuple *t, int *)
{
    t->field_2c = ((int &)tlsContext.instrBlock);
    return 0;
}

// @ 0x101aa750 exact
unsigned char GoptGetCondCode(Tuple *t)
{
    Tuple *def;
    Tuple *use = Tuple::FindUse(t, &def);
    if (use->kind != 0x10)
        return use->condition;
    return use->field_3c;
}

// @ 0x1009c210 exact
void GoptListInit()
{
    freemem(POOL_GOPTLIST);
    tlsContext.freeNodes = 0;
}

// @ 0x1009c230 exact
void GoptListTerm()
{
    freemem(POOL_GOPTLIST);
    ((int &)tlsContext.freeNodes) = -1;
}

// @ 0x10155b20 forced 0,2,3,1
int GoptCantCse(Tuple *t)
{
    if (Tuple::QuerySideEffectHelper(t, 1))
        return 1;
    else
        return t->dst->next != 0;
}
