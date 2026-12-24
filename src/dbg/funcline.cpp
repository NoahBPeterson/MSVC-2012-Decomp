// IdScopeManager::GetFuncSourceFileLine from dbg.obj: looks up the two numbers recorded for a function symbol.
#include <map>
#include <utility>
#include "pool.h"

struct tagMOD;
struct tagSYMBOL;

typedef std::pair<unsigned long, unsigned long> FuncLine;
typedef std::_Tree_val<std::_Tree_simple_types<std::pair<tagSYMBOL *const, FuncLine> > > FuncLineVal;

// The iterator comparison is a real call in the original: declared here, defined elsewhere.
namespace std {
template <> bool _Tree_const_iterator<FuncLineVal>::operator==(const _Tree_const_iterator<FuncLineVal> &right) const;
}

class IdScopeManager {
public:
    typedef std::map<tagSYMBOL *, FuncLine, std::less<tagSYMBOL *>,
        UTCPoolAllocator<4, std::pair<tagSYMBOL *, FuncLine> > > FuncLineMap;

    bool GetFuncSourceFileLine(tagSYMBOL *sym, unsigned long *file, unsigned long *line);

    tagMOD *module;
    unsigned char field_4[0x30];
    FuncLineMap funcLines;      // filled by SetFuncSourceFileLine
};

// @ 0x101be930 exact
bool IdScopeManager::GetFuncSourceFileLine(tagSYMBOL *sym, unsigned long *file, unsigned long *line)
{
    FuncLineMap::iterator it = funcLines.find(sym);
    if (it == funcLines.end())
        return false;
    *file = it->second.first;
    *line = it->second.second;
    return true;
}
