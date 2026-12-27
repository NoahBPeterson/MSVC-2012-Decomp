// Constructor calls whose `this` nothing else points to.
#include "context.h"

#pragma pack(push, 1)
struct tagCALLGRAPHNODE;
struct tagSYMBOL {                                  // a function
    char pad_0[0x20];
    unsigned flags;                                 // +0x20
    char pad_24[0x34 - 0x24];
    unsigned char kind;                             // +0x34
    char pad_35[0x3b - 0x35];
    unsigned attributes;                            // +0x3b
    char pad_3f[0x58 - 0x3f];
    tagCALLGRAPHNODE *node;                         // +0x58
    unsigned char field_5c_0 : 1;
    unsigned char hasBottomUpInformation : 1;       // +0x5c
};
#pragma pack(pop)

struct tagBV;
class BottomUpInformation {
public:
    tagBV *get_ipNotGlobalParamsBv();
};
struct tagCALLGRAPHNODE {
    char pad_0[0x50];
    BottomUpInformation bottomUp;                   // +0x50
};

class Tuple {
public:
    static tagSYMBOL *GetCallFeSym(Tuple *call);
};

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled {
public:
    T value;
    operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;

int WpaTupIsCtorCall(Tuple *call);
int WpaWpaParamIsRestrict(tagSYMBOL *function, unsigned char parameter);
unsigned char SbvTestBit(tagBV *bits, unsigned long bit);

// Whether the constructor that is called gets a `this` that nothing else points to; notes it in its symbol.
// @ 0x101ed2f0 exact
int WpaIsWvmRestrictCall(Tuple *call)
{
    if (!WpaTupIsCtorCall(call))
        return 0;
    tagSYMBOL *callee = Tuple::GetCallFeSym(call);
    if (!callee || callee->kind != 4 || !(callee->attributes & 0x8000))
        return 0;

    int isRestrict = 0;
    if (NoCodeGenPass) {
        isRestrict = WpaWpaParamIsRestrict(callee, 1);
    } else if (CGnodes && !tlsContext.tls_dd00 && callee != tlsContext.funcSymbol && callee->hasBottomUpInformation) {
        // Holding the node in a local before the member call keeps `lea ecx, [ecx + 0x50]` instead of `add ecx, 0x50`.
        tagCALLGRAPHNODE *node = callee->node;
        tagBV *notGlobal = node->bottomUp.get_ipNotGlobalParamsBv();
        isRestrict = notGlobal && SbvTestBit(notGlobal, 0);
    }
    if (isRestrict)
        callee->flags |= 0x4000000;
    return isRestrict;
}
