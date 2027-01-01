// build: /Ob1
#include "module.h"
#include "type_builder.h"

struct tagFILEMAPLIST;
struct tagOBJMAPLIST;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg, P2IsCOM, Fcvtcil, PogoMasterFlag;
tagILMAP *ModGetILMap(tagILMAP *, tagFILEMAPLIST *, tagOBJMAPLIST *, int);
enum tagMEMPOOL { RecordPool = 38, SymbolPool = 39 };
void freemem(tagMEMPOOL);

namespace TypeSystem {
extern AccessControlled<int, ValidateNoWorkerWrite> fEasyDebugHelper;

// @ 0x10134fd0 forced 0,12,13,1,2,3,4,5,6,7,8,9,11,10
int Builder::ShouldBuildTypes(tagMOD *mod)
{
    if (!field_0 || !Ltcg.value || !P2IsCOM.value || Fcvtcil.value || PogoMasterFlag.value)
        return 0;
    if ((mod->flags_388_u & 4) || !mod->hasTypeIndex || (mod->flags_398_u8 & 3))
        return 0;
    if (!(mod->flags_388_u & 8) || (!mod->field_350 && !fEasyDebugHelper.value))
        return 0;
    return 1;
}

// @ 0x10134e80 forced 0,1,2,4,5,3; frame align pad
void Builder::BuildTypesForModule(tagMOD *mod)
{
    if (!field_0)
        return;
    if (ShouldBuildTypes(mod)) {
        tagILMAP *map = ModGetILMap(&mod->debugIL, mod->files, mod->objects, 4);
        char *saved = map->cursor;
        map->cursor = map->start;
        WalkRecordsInDebugIL(map, mod);
        map->cursor = saved;
        freemem(RecordPool);
    } else {
        DestroyTypes();
        freemem(SymbolPool);
    }
}
}
