#include "pool.h"
#include <unordered_map>
struct tagRICHTYPE;
typedef std::unordered_map<unsigned, tagRICHTYPE *, std::hash<unsigned>,
    std::equal_to<unsigned>, UTCPoolAllocator<34, std::pair<unsigned, tagRICHTYPE *> > > TypeMap;
struct tagMOD {
    char field_0[0x3a0];
    TypeMap *types;
};

namespace TypeSystem {
// @ 0x10135190 forced 0,1,2,3,5,6,8,9,10,12,14,15,16,13,11,7,4; inline ?lower_bound@?$_Hash@V?$_Umap_traits@IPAUtagRICHTYPE@@V?$_Uhash_compare@IU?$hash@I@std@@U?$equal_to@I@2@@std@@V?$UTCPoolAllocator@$0CC@U?$pair@IPAUtagRICHTYPE@@@std@@@@$0A@@std@@@std@@QAE?AV?$_List_iterator@V?$_List_val@U?$_List_simple_types@U?$pair@$$CBIPAUtagRICHTYPE@@@std@@@std@@@std@@@2@ABI@Z yes; inline ?_Hashval@?$_Hash@V?$_Umap_traits@IPAUtagRICHTYPE@@V?$_Uhash_compare@IU?$hash@I@std@@U?$equal_to@I@2@@std@@V?$UTCPoolAllocator@$0CC@U?$pair@IPAUtagRICHTYPE@@@std@@@@$0A@@std@@@std@@IBEIABI@Z yes; reg result esi; reg __Val$1 ebx; reg __Num$1 edi
tagRICHTYPE *GetType(tagMOD *module, unsigned id)
{
    tagRICHTYPE *result = 0;
    TypeMap *types = module->types;
    if (types) {
        TypeMap::iterator it = types->lower_bound(id);
        if (it != types->end())
            result = it->second;
    }
    return result;
}
}
