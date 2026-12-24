// @ 0x10155280 forced 0,3,4,7,8,9,10,12,13,14,15,23,24,5,6,16,17,21,18,19,20,11/1,2,22; frame align pad; conv ?CgiBlkInitOrMovToCall@@YIPAVTuple@@PAV1@EQAPAV1@@Z dead=2
// CgiBlockIntrin: expands a block memory intrinsic (copy or fill) the way CgiBestBlockIntrinExpansionMethod picks.
#include "tuple.h"

struct tagGLOBALSTATE {
    char field_0[0x394];
    unsigned long flags_394;
    unsigned char flags_398;
};
struct tagSYMBOL {
    char field_0[4];
    const char *name;
};
extern __declspec(thread) tagGLOBALSTATE *tls_850;
extern __declspec(thread) int tls_dd08;             // the function is compiled for size
extern __declspec(thread) tagSYMBOL *tls_dd24;      // the function being compiled

extern const char g_1001b2b0[];
extern const char g_1001b2b8[];

extern "C" int __cdecl memcmp(const void *, const void *, unsigned);
void MscMemCpyWarning(Tuple *, Tuple *, int);
int CgiBestBlockIntrinExpansionMethod(Tuple *, Tuple **const args, int);
Tuple *CgiUnrollBlockIntrin(Tuple *, Tuple **const args);
Tuple *CgiUnrollXMMBlockIntrin(Tuple *, Tuple **const args);
Tuple *CgiEmitStringInstrForBlockIntrin(Tuple *, unsigned char, Tuple **const args);
Tuple *CgiLoopForBlockIntrin(Tuple *, Tuple **const args);
Tuple *CgiBlkInitOrMovToCall(Tuple *, unsigned char, Tuple **const args);

static __forceinline unsigned short IntrinsicOf(Tuple *t)
{
    unsigned short n = t->intrinNum;
    __assume(t != 0);
    return n;
}

// The size of the elements that a counted copy or fill counts: read unsigned, then extended.
static __forceinline int ElementSize(Tuple *instr)
{
    unsigned short size = (unsigned short)instr->field_40;
    __assume(instr != 0);
    return (short)size;
}

Tuple *CgiBlockIntrin(Tuple *instr, Tuple **const args, int *isCall)
{
    MscMemCpyWarning(args[0], args[2], ElementSize(instr));
    *isCall = 0;
    int check = (tls_850->flags_394 & 0x40000) || !(tls_850->flags_398 & 2);
    int fill;
    switch (IntrinsicOf(instr) - 0x96) {            // the original subtracts before it tests
    case 0:
        fill = 0;
        check = check && memcmp(tls_dd24->name, g_1001b2b8, 7) != 0;
        break;
    default:
        fill = 1;
        check = check && memcmp(tls_dd24->name, g_1001b2b0, 7) != 0;
        break;
    }
    if (IntrinsicOf(instr) == 0x97 && ((unsigned char *)&instr->field_4a)[1] != 0)
        if (tls_dd08)
            check = 0;
    switch (CgiBestBlockIntrinExpansionMethod(instr, args, check)) {
    case 0:
        return CgiUnrollBlockIntrin(instr, args);
    case 1:
        return CgiUnrollXMMBlockIntrin(instr, args);
    case 3:
        return CgiEmitStringInstrForBlockIntrin(instr, fill, args);
    case 4:
        *isCall = 1;
        return CgiBlkInitOrMovToCall(instr, fill, args);
    default:
        return CgiLoopForBlockIntrin(instr, args);
    }
}
