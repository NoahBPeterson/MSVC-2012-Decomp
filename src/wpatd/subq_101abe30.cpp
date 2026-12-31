// @ 0x101abe30 forced 0,1,28,2,3,4,6,7,8,9,10,11,12,14,5,13/15,16,17,18,19,20,21,22,23,24,27,25,26; prio _t$1 26
// WpaTDAddAlignToIntrinsic from wpatd.obj: adds the known alignment of a memory
// reference operand to an intrinsic's alignment argument, or builds the constant
// tuple for it.
#include "tuple.h"

struct tagSYMBOL;
struct tagCALLGRAPHNODE;
struct tagFUNC;
struct tagSYM;

class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };



struct tagCALLGRAPHNODE {
    char field_0[0xfc];
    unsigned flags;                 // +0xfc
};

struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;                 // +0x20
    char field_24[0x34];
    tagCALLGRAPHNODE *node;         // +0x58
};

struct tagFUNC {
    tagSYMBOL *symbol;
};

struct tagSYM {
    char field_0[0x18];
    Tuple *def;                     // +0x18
};

extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
extern TupleType g_103f9864;
extern TupleType g_103f9868;

int WpaTDLeafHasMemRefAlignInfo(Tuple *, unsigned char *);
unsigned char WpaTDRestrictAlignment(unsigned char, TupleType);
int WpaTDIsOptionalAlignmentArg(Tuple *);

// Alignment is stored as one plus the base-two logarithm.
static __forceinline unsigned char encodeAlignment(unsigned bytes)
{
    unsigned log = 0;
    while (bytes >>= 1)
        ++log;
    unsigned char encoded = (unsigned char)log;
    return ++encoded;
}

static __forceinline int OptionalMask(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline __int64 alignmentValue(unsigned char alignment, int decode)
{
    return decode ? (__int64)1 << (unsigned char)(alignment - 1) : alignment;
}

void __fastcall WpaTDAddAlignToIntrinsic(tagFUNC *func, Tuple *t, Tuple *mem, Tuple *arg,
                                         TupleType type, int flag)
{
    tagCALLGRAPHNODE *node = func->symbol->node;
    unsigned char alignment;
    if (!WpaTDLeafHasMemRefAlignInfo(mem, &alignment))
        return;
    if (NoCodeGenPass.value)
        return;
    unsigned char restricted = WpaTDRestrictAlignment(alignment, type);
    if (WpaTDIsOptionalAlignmentArg(arg)) {
        Tuple *value = arg->sym->def->src;
        unsigned char encoded = (unsigned char)value->ival;
        if (flag)
            encoded = encodeAlignment(encoded);
        if (encoded >= restricted)
            return;
        if (node)
            node->flags |= 2;
        value->ival = Tuple::FixIval(alignmentValue(restricted, flag), arg->type);
    } else {
        if (node)
            node->flags |= 2;
        unsigned char encoded = restricted;
        if (flag)
            encoded = (unsigned char)((__int64)1 << (unsigned char)(restricted - 1));
        Tuple *constant = Tuple::MakeIntConst(g_103f9868, encoded);
        Tuple *tmp = Tuple::MakeTmpUnary(0x50d, g_103f9868, constant, Tuple::InsertBefore, t);
        Tuple *p;
        for (p = t->src; p; p = p->next) {
            if (!OptionalMask(p->kind) || !p->sym->def)
                break;
        }
        if (!p)
            Tuple::AppendSrc(t, tmp->dst);
        else
            Tuple::InsertBeforeSrc(t, p, tmp->dst);
    }
}
