// build: ltcg
// Which calls of managed memory intrinsics keep the no-alias property of their pointer.
#include "tuple.h"

enum WPA_PHASE { WPAP_BEGIN };


class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

int WpaBUTupUsedInRestrictSafeContextOnly(Tuple *, int, int, WPA_PHASE);

// The body in misc/opcodes.cpp: it leaves the opcode and argument in their registers for the caller.
__declspec(noinline) int MscCorManagedMemAccessIntrin(unsigned short op)
{
    switch (op) {
    case 0x21a: case 0x21b: case 0x21c: case 0x21d: case 0x21e:
    case 0x608:
    case 0xba5: case 0xba6: case 0xba7:
    case 0xbad:
        return 1;
    default:
        return 0;
    }
}
// @ 0x101ed050 forced 0,2,3,4,5,6,7,8,1
int WpaTupIsWvmNoAliasIntrinsicCall(Tuple *t, int argument)
{
    if (!MscCorManagedMemAccessIntrin(t->intrinNum))
        return 0;
    if (t->intrinNum == 0xba5)
        return argument == 1;
    return argument == 1 && WpaBUTupUsedInRestrictSafeContextOnly(t, 1, 0, (WPA_PHASE)(NoCodeGenPass.value ? 0 : 2));
}
