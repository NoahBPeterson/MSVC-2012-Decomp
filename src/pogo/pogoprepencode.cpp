// Puts the probe that counts entries at the start of an instrumented function.
#include "fesymbol.h"
#include "func.h"
#include "block.h"
#include "tuple.h"
struct tagSYM;
struct tagPROBEINFO;
struct tagMOD;
struct initil;
#pragma pack(push, 1)
#pragma pack(pop)
enum _pogo_probe_type { PROBE_ENTRY = 0xb };
struct tagPROBEINFO {
    char field_0[0x1c];
    int field_1c;
    int field_20;
    int field_24;
};
#pragma pack(push, 1)
struct tagFUNCINFO {
    char field_0[0xcb];
    int field_cb;
    char field_cf[0x2d];
    unsigned field_fc;
};
#pragma pack(pop)
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoNoMDSThunks;
tagPROBEINFO *PogoAllocProbeInfoFromPool(_pogo_probe_type, int);
void PogoMdInlinePathProbeThunk(tagFUNC *, Tuple *);
// @ 0x1011ac10 forced 0,4/1,2,3; conv ?PogoMdInlinePathProbeThunk@@YIXPAUtagFUNC@@PAVTuple@@@Z dead=0; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; frame align pad
void PogoPrepEncode(tagFUNC *func)
{
    if (PogoNoMDSThunks.value && PogoMasterFlag.value == 1 && (func->sym->info->field_fc & 0x1000)) {
        Tuple *entry = Tuple::FindNext((*func->blocks_block)->first, 0x17);
        Tuple *probe = Tuple::MakeProbeWithInfo(PogoAllocProbeInfoFromPool(PROBE_ENTRY, 0));
        probe->probe->field_1c = 1;
        probe->probe->field_24 = func->sym->info->field_cb;
        probe->probe->field_20 = 0;
        Tuple::InsertAfter(entry, probe);
        PogoMdInlinePathProbeThunk(func, probe);
        Tuple::Remove(probe, 0);
    }
}
