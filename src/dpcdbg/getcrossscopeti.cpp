#include "fesymbol.h"
#include "accessors.h"
CHECKED_READ(info)
// The type index of a symbol, encoded across scopes when the block was inlined from another module.
struct tagMOD;
class IdScopeManager {
public:
    unsigned long EncodeIdCrossScope(tagMOD *, bool, unsigned long);
};
struct ModInfo { char field_0[0x2c8]; IdScopeManager *ids; };
struct FuncHead { int field_0; int field_4; ModInfo *info; };
struct tagFUNC { FuncHead *head; };
struct InlineSource { int field_0; int field_4; tagMOD *mod; };
struct InlineSite { int field_0; InlineSource *source; };
struct tagLOCBLK { char field_0[0x10]; InlineSite *site; };
namespace DebugInfoClasses {
class CDPCDbgInfoGenerator {
    char field_0[0x14];
    tagFUNC *func;
    unsigned long GetCrossScopeTI(tagSYMBOL *, tagLOCBLK *);
};
// @ 0x1023f8b0 forced frame align pad
unsigned long CDPCDbgInfoGenerator::GetCrossScopeTI(tagSYMBOL *sym, tagLOCBLK *blk)
{
    unsigned long type = sym->type_2c;
    if (InlineSite *site = blk->site) {
        tagMOD *mod = site->source->mod;
        type = Read_info(func->head)->ids->EncodeIdCrossScope(mod, false, type);
    }
    return type;
}
}
