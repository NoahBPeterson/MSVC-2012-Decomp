#include "tuple.h"
#include "context.h"
class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled {
public:
    T value;
};
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
struct tagSYMBOL {
    char field_0[0x5c];
    unsigned flags;
};
struct InlineInfo {
    char field_0[0x4a];
    unsigned char flags;
};
void InlCreateWarning(unsigned, int, tagSYMBOL *);

// @ 0x10196350 forced 0,4,6,7,8,9,5/1,2,3; frame align pad; reg _sym$1 edi
void WarnForFailedInline(tagSYMBOL *sym, Tuple *t)
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    if (state->profileMode == 2 && t->field_28 && (((InlineInfo *)t->field_28)->flags & 2)) {
        t->field_28 = 0;
        return;
    }
    int required = (sym->flags & 0x2040) == 0x2040;
    if (PogoMasterFlag.value == 1)
        required = 0;
    int warning;
    if (required)
        warning = 0x2ca;
    else if (sym->flags & 0x80)
        warning = 0x2c6;
    else
        return;
    InlCreateWarning(required ? 4 : 6, warning, sym);
}
