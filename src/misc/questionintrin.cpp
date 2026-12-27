// Converts a ternary question tuple into an intrinsic call when enabled.
#include "context.h"
class Tuple;

class ValidateNoWorkerWrite {};

template <class T, class V>
class AccessControlled {
public:
    T value;
};

int __fastcall InDPStubProcessing();
int __fastcall MscQuestionToAbs(Tuple *t, int flag, Tuple **out);

extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

// @ 0x1018ece0 forced 0,1,2,3,5,4; conv ?MscQuestionToAbs@@YIHPAVTuple@@HPAPAV1@@Z dead=1; reg t129 ecx
int __fastcall MscQuestionToIntrinsic(Tuple *t, int flag, Tuple **out)
{
    if (!InDPStubProcessing() && tlsContext.optimizing && !FWvmSafe.value)
        return MscQuestionToAbs(t, flag, out) != 0;
    return 0;
}
