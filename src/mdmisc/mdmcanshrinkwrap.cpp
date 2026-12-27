// Says whether the function's prolog may be shrink-wrapped.
#include "context.h"
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
struct tagFUNC {
    char field_0[0x5c];
    unsigned char field_5c;
    char field_5d[0xe4 - 0x5d];
    unsigned field_e4;
    unsigned field_e8;
};
// @ 0x10178310 forced 0,9,10,1,2,3,4,5,6,7,8; frame align pad; reg t200 edx
int MdmCanShrinkWrap(tagFUNC *func)
{
    if (!tlsContext.optimizing)
        return 0;
    if (FWvmSafe.value || !tlsContext.favorSpeed || (func->field_e4 & 0x4000000) || (func->field_e8 & 0x60100)
        || (func->field_e4 & 0xa81800) || (func->field_5c & 1) || tlsContext.profileMode == 1 || (func->field_e8 & 0x2000000))
        return 0;
    return 1;
}
