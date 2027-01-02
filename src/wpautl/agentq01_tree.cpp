// The original has no exception machinery, so the library's try/catch is compiled out.
#define _HAS_EXCEPTIONS 0
// Library tree member from wpautl.obj.
#include "pool.h"
#include <map>
#include "warningtable.h"

struct tagMOD;
// Its size (0x9dc bytes) is read from the 0x9f0-byte node allocation and the 0x278-dword pair copy.
typedef std::pair<tagMOD *, WARNING_TABLE> ModWarning;

// The copy constructor with an allocator, which copies a warning table node by node.
// @ 0x10136460 forced inline ??0?$_Tree_comp@$0A@V?$_Tmap_traits@PAUtagMOD@@VWARNING_TABLE@@U?$less@PAUtagMOD@@@std@@V?$UTCPoolAllocator@$0DA@U?$pair@PAUtagMOD@@VWARNING_TABLE@@@std@@@@$0A@@std@@@std@@QAE@ABU?$less@PAUtagMOD@@@1@ABV?$UTCPoolAllocator@$0DA@U?$pair@PAUtagMOD@@VWARNING_TABLE@@@std@@@@@Z#1/??0?$_Tree_buy@U?$pair@QAUtagMOD@@VWARNING_TABLE@@@std@@V?$UTCPoolAllocator@$0DA@U?$pair@PAUtagMOD@@VWARNING_TABLE@@@std@@@@@std@@QAE@ABV?$UTCPoolAllocator@$0DA@U?$pair@PAUtagMOD@@VWARNING_TABLE@@@std@@@@@Z#1/??0?$_Tree_alloc@$0A@U?$_Tree_base_types@U?$pair@QAUtagMOD@@VWARNING_TABLE@@@std@@V?$UTCPoolAllocator@$0DA@U?$pair@PAUtagMOD@@VWARNING_TABLE@@@std@@@@@std@@@std@@QAE@ABV?$UTCPoolAllocator@$0DA@U?$pair@PAUtagMOD@@VWARNING_TABLE@@@std@@@@@Z no; conv ??0?$_Tree_alloc@$0A@U?$_Tree_base_types@U?$pair@QAUtagMOD@@VWARNING_TABLE@@@std@@V?$UTCPoolAllocator@$0DA@U?$pair@PAUtagMOD@@VWARNING_TABLE@@@std@@@@@std@@@std@@QAE@ABV?$UTCPoolAllocator@$0DA@U?$pair@PAUtagMOD@@VWARNING_TABLE@@@std@@@@@Z dead=1
template class std::map<tagMOD *, WARNING_TABLE, std::less<tagMOD *>, UTCPoolAllocator<48, ModWarning> >;
