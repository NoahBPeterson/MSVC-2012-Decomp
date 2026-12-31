// Gives the memory-location index an intrinsic reads, or asks the target code for other tuples.
#include "tuple.h"
#include "context.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
unsigned MscGetSrcPasIndex(Tuple *);
static __forceinline int IsKind(unsigned char kind, int wanted)
{
    return kind == wanted;
}
// @ 0x101ac950 forced 0,1,2,4,3,7,8,5,6
unsigned CgiGetSrcPasIndex(Tuple *t)
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    if (!state->optimizing || FWvmSafe.value)
        return 0;
    unsigned char kind = t->kind;
    if (kind != 0x12)
        return MscGetSrcPasIndex(t);
    int number = kind == 0x12 ? t->intrinNum : 0;
    if (number < 0xb6a)
        return MscGetSrcPasIndex(t);
    if (number > 0xb73)
        return MscGetSrcPasIndex(t);
    return 1;
}
