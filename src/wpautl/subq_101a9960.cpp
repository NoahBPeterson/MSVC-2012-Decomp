// @ 0x101a9960 forced inline ?_Erase@?$_Tree@V?$_Tmap_traits@PAUtagMOD@@VWARNING_TABLE@@U?$less@PAUtagMOD@@@std@@V?$UTCPoolAllocator@$0DA@U?$pair@PAUtagMOD@@VWARNING_TABLE@@@std@@@@$0A@@std@@@std@@IAEXPAU?$_Tree_node@U?$pair@QAUtagMOD@@VWARNING_TABLE@@@std@@PAX@2@@Z#1/??$destroy@U?$pair@QAUtagMOD@@VWARNING_TABLE@@@std@@@?$_Wrap_alloc@V?$UTCPoolAllocator@$0DA@U?$_Tree_node@U?$pair@QAUtagMOD@@VWARNING_TABLE@@@std@@PAX@std@@@@@std@@QAEXPAU?$pair@QAUtagMOD@@VWARNING_TABLE@@@1@@Z#1/??$destroy@U?$pair@QAUtagMOD@@VWARNING_TABLE@@@std@@@?$allocator_traits@V?$UTCPoolAllocator@$0DA@U?$_Tree_node@U?$pair@QAUtagMOD@@VWARNING_TABLE@@@std@@PAX@std@@@@@std@@SIXAAV?$UTCPoolAllocator@$0DA@U?$_Tree_node@U?$pair@QAUtagMOD@@VWARNING_TABLE@@@std@@PAX@std@@@@PAU?$pair@QAUtagMOD@@VWARNING_TABLE@@@1@@Z#1/??0_Wrap_int@std@@QAE@H@Z#1 no
// build: /D_HAS_EXCEPTIONS=0
// Library tree member from wpautl.obj: _Tree::_Copy_nodes for the
// tagMOD -> WARNING_TABLE map (copy construction of the map).
#include "pool.h"
#include <map>

struct tagMOD;
class WARNING_TABLE { public: int data[631]; };
typedef std::pair<tagMOD *, WARNING_TABLE> ModWarning;
typedef std::map<tagMOD *, WARNING_TABLE, std::less<tagMOD *>, UTCPoolAllocator<48, ModWarning> > WarningMap;

WarningMap *CopyWarningMap(const WarningMap *m)
{
    return new WarningMap(*m);
}
