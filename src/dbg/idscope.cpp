// IdScopeManager methods from dbg.obj.
#include <map>
#include "pool.h"

struct tagSYMBOL;
struct tagMOD;
typedef std::pair<unsigned long, unsigned long> FileLine;

class IdScopeManager {
    tagMOD *module;
    char field_4[0x30];
    std::map<tagSYMBOL *, FileLine, std::less<tagSYMBOL *>,
             UTCPoolAllocator<4, std::pair<tagSYMBOL *, FileLine> > > sourceLines;          // 0x34
public:
    bool IsIdCrossScope(tagMOD *, unsigned long);
    void SetFuncSourceFileLine(tagSYMBOL *, unsigned long, unsigned long);
};

struct TypeScope {
    char field_0[0x50];
    unsigned long firstLocalId;
    tagMOD *importedModule;
};
struct tagMOD {
    char field_0[0x2c8];
    TypeScope *scope;
};

// @ 0x1018bae0 forced 0,5,6,1,2,3,4
bool IdScopeManager::IsIdCrossScope(tagMOD *source, unsigned long id)
{
    if (id < 0x1000 || module == source)
        return false;
    if (id < source->scope->firstLocalId)
        source = source->scope->importedModule;
    // The explicit cast keeps the result in al without clearing all of eax.
    return static_cast<bool>(source != module);
}

// @ 0x101beb00 exact
void IdScopeManager::SetFuncSourceFileLine(tagSYMBOL *sym, unsigned long line1, unsigned long line2)
{
    sourceLines.insert(std::make_pair(sym, std::make_pair(line1, line2)));
}
