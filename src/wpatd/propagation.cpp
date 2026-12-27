// Top-down SSA constant propagation and alignment information.
#include "tuple.h"

struct tagBV;
struct tagSYM {
    unsigned field_0;
    tagSYMBOL *symbol;
    char field_8[0x10];
    unsigned field_18;
};
struct tagWPACONSTINFO {
    unsigned char kind;
    char field_1[15];
};
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagWPACONSTINFO *, ValidateNoWorkerWrite> g_103f985c;
extern __declspec(thread) unsigned tls_114dc; // highest SSA number
char *getmem(unsigned, unsigned);
int WpaTDLeafHasMemRefAlignInfoExtended(Tuple *, __int64 *);
unsigned char WpaAnalyzeConstInfo(Tuple *, tagWPACONSTINFO *, int);
void WpaSSAConstPropOptOnFly(unsigned);
void WpaTDCollectSSABasedInfo(tagFUNC *, int, int, int, int);
void WpaTDGenMemRefAlignInfoUseAux(tagFUNC *);
tagBV *WpaEntryRestrictParamInfo(tagSYMBOL *);
tagBV *WpaEntryAlmostRestrictParamInfo(tagSYMBOL *);
int WpaEntryIsTrackable(tagSYMBOL *);
int MscCanReorderParams(tagSYMBOL *);
void SbvAnd(tagBV *, tagBV *);

static __forceinline unsigned SsaNumber(Tuple *t)
{
    return (unsigned)t->field_14 >> 2;
}

// @ 0x1007b1a0 exact
void WpaTDPrepareFuncForConstPropAnalysis(tagFUNC *)
{
    g_103f985c.value = (tagWPACONSTINFO *)getmem(18, (tls_114dc + 1) * sizeof(tagWPACONSTINFO));
}

// @ 0x100797c0 forced 0,4,1,3,5,7,8,2,6; speed off
int WpaSSAConstPropConstArgs(Tuple *instr)
{
    for (Tuple *arg = instr->src; arg; arg = arg->next)
        if (arg->kind != 7 && arg->kind != 8)
            return 0;
    return 1;
}

// @ 0x101a5580 forced 0,7,8,1,2,3,6,10,11,4,5,9
int WpaFindSSAGlobArgInCall(Tuple *call, tagSYMBOL *symbol, unsigned *number)
{
    for (Tuple *arg = call->src->next; arg; arg = arg->next) {
        if ((arg->operandFlags & 0x20000) && arg->kind == 2 && symbol == arg->sym->symbol) {
            Tuple *def = arg->ud_link;
            if (!def)
                continue;
            unsigned id = SsaNumber(def);
            if (id) {
                *number = id;
                return 1;
            }
        }
    }
    return 0;
}

// @ 0x101abef0 forced reg arg eax; prio arg first
int WpaTDIsOptionalAlignmentArg(Tuple *arg)
{
    if (!arg || !((1u << arg->kind) & 6) || !arg->sym->field_18)
        return 0;
    return 1;
}

// @ 0x10079ca0 forced 0,1,3,2
int WpaTDLeafHasMemRefAlignInfo(Tuple *leaf, unsigned char *alignment)
{
    __int64 value;
    if (WpaTDLeafHasMemRefAlignInfoExtended(leaf, &value)) {
        *alignment = (unsigned char)value;
        return 1;
    }
    return 0;
}

// Alignment is encoded as one plus the exponent, with zero for unknown.
// @ 0x1007ad00 forced 0,1,2,5,6,3,4,7,9,8
unsigned char WpaTDConvertIntValToAlign(__int64 value)
{
    unsigned bits = 0;
    for (unsigned limit = 32; limit; limit >>= 1)
        ++bits;
    for (unsigned char alignment = (unsigned char)(bits + 1); alignment > 1; --alignment) {
        unsigned char exponent = alignment - 1;
        if (value % ((__int64)1 << exponent) == 0)
            return alignment;
    }
    return 0;
}

// @ 0x1007a2c0 forced 0,4,1,3,2; frame align pad
int WpaTDCollectSSAConstInfoInstr(Tuple *instr, int mode)
{
    int changed = WpaAnalyzeConstInfo(instr, g_103f985c.value, mode);
    if (changed) {
        unsigned id = SsaNumber(instr->dst);
        unsigned char kind = g_103f985c.value[id].kind;
        if (kind == 1 || kind == 2)
            WpaSSAConstPropOptOnFly(id);
    }
    return changed;
}

// @ 0x101b3a80 forced conv ?WpaTDCollectSSABasedInfo@@YIXPAUtagFUNC@@HHHH@Z dead=1,3
void WpaGlobOpt(tagFUNC *func)
{
    WpaTDCollectSSABasedInfo(func, 0, 0, 0, 0);
    WpaTDGenMemRefAlignInfoUseAux(func);
}
