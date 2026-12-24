// build: ltcg /Ob1 /EHs-c-
// IdScopeManager::RecordExtraFile from dbg.obj: remembers another source file that a function symbol has lines from.
#include <map>
#include <vector>
#include "pool.h"

struct tagMOD;
struct tagSYMBOL;
typedef std::vector<unsigned long, std::allocator<unsigned long> > FileIds;
typedef std::map<tagSYMBOL *, FileIds, std::less<tagSYMBOL *>,
                 UTCPoolAllocator<4, std::pair<tagSYMBOL *, FileIds> > > ExtraFileMap;

template <> __declspec(noinline) void FileIds::_Tidy();
typedef std::_Tree_val<std::_Tree_simple_types<std::pair<tagSYMBOL *const, FileIds> > > ExtraFileVal;
typedef std::_Vector_val<std::_Simple_types<unsigned long> > FileIdsVal;

namespace std {
template <> __declspec(noinline) bool _Tree_const_iterator<ExtraFileVal>::operator==(const _Tree_const_iterator<ExtraFileVal> &right) const { return this->_Ptr == right._Ptr; }
template <> __declspec(noinline) bool _Tree_const_iterator<ExtraFileVal>::operator!=(const _Tree_const_iterator<ExtraFileVal> &right) const { return this->_Ptr != right._Ptr; }
template <> __declspec(noinline) bool _Vector_const_iterator<FileIdsVal>::operator==(const _Vector_const_iterator<FileIdsVal> &right) const { return this->_Ptr == right._Ptr; }
template <> __declspec(noinline) bool _Vector_const_iterator<FileIdsVal>::operator<(const _Vector_const_iterator<FileIdsVal> &right) const { return this->_Ptr < right._Ptr; }
}

class IdScopeManager {
public:
    void RecordExtraFile(tagSYMBOL *sym, unsigned long file);

    tagMOD *module;
    unsigned char field_4[0x38];
    ExtraFileMap extraFiles;    // 0x3c
    bool field_44;
};

// @ 0x101bea10 open
void IdScopeManager::RecordExtraFile(tagSYMBOL *sym, unsigned long file)
{
    ExtraFileMap::iterator it = extraFiles.find(sym);
    if (it != extraFiles.end()) {
        FileIds &files = it->second;
        FileIds::iterator i = files.begin(), end = files.end();
        while (i < end && *i != file)
            ++i;
        if (i == end)
            files.push_back(file);
    } else {
        extraFiles.insert(std::make_pair(sym, FileIds()));
        extraFiles.find(sym)->second.push_back(file);
    }
    field_44 = true;
}
