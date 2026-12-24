// build: /GS
// GetWarnLevel (error.obj): the level a #pragma warning gave a warning number in the current module.
#define _HAS_EXCEPTIONS 0
#include "pool.h"
#include <map>
#include <string.h>
#include <utility>

struct tagMOD;
struct WarningEntry {
    short number;                       // 0x00
    short level;                        // 0x02
};
class WARNING_TABLE {
public:
    WarningEntry entries[631];
    WARNING_TABLE() { memset(this, 0, sizeof(*this)); }
};
typedef std::map<tagMOD *, WARNING_TABLE, std::less<tagMOD *>,
    UTCPoolAllocator<48, std::pair<tagMOD *, WARNING_TABLE> > > WarningMap;

typedef std::_Tree<std::_Tmap_traits<tagMOD *, WARNING_TABLE, std::less<tagMOD *>,
    UTCPoolAllocator<48, std::pair<tagMOD *, WARNING_TABLE> >, false> > WarningTree;

// Only declared: /GS guards the pair because its address leaves for a function that is not known here.
template<> template<>
WarningTree::iterator WarningTree::insert<std::pair<tagMOD *, WARNING_TABLE> >(
    const_iterator, std::pair<tagMOD *, WARNING_TABLE> &&);

typedef std::pair<tagMOD *, WARNING_TABLE> NewEntry;
typedef std::_Tree_node<std::pair<tagMOD *const, WARNING_TABLE>, void *> WarningNode;

// operator[], which the original has inlined into the loop and calls for the hit.
class WarningLookup : public WarningMap {
public:
    // The assumption keeps the two reads of the end node apart, as they are in the original.
    static __forceinline WarningNode *end_node(const WarningLookup *tables)
    {
        WarningNode *node = tables->_Myhead;
        __assume(node != 0);
        return node;
    }

    static __forceinline WARNING_TABLE &find_or_insert(WarningLookup *const &tables, tagMOD *const &module)
    {
        WarningNode *found = tables->_Myhead;
        WarningNode *node = found->_Parent;
        while (!_Isnil(node)) {
            if (node->_Myval.first < module) {
                node = _Right(node);
            } else {
                found = node;
                node = _Left(node);
            }
        }
        iterator where(found, tables);
        if (where._Mynode() == end_node(tables) || module < where->first)
            where = tables->insert(where, NewEntry(module, WARNING_TABLE()));
        return where->second;
    }
};

// The compiler's thread state, named by its offset in the thread's block.
extern __declspec(thread) WarningMap *tls_6b0;  // the warning tables of all modules
extern __declspec(thread) tagMOD *tls_850;      // the current module
extern __declspec(thread) unsigned tls_11560;   // the number of entries in use

// @ 0x100fa550 forced 0,1,2,3,4,6,7,8,9,10,12,13,14,16,15,17,5/11; frame align on
int GetWarnLevel(int number)
{
    for (unsigned i = 0; i < tls_11560; i++)
        if (WarningLookup::find_or_insert((WarningLookup *const &)tls_6b0, tls_850).entries[i].number == number)
            return (*tls_6b0)[tls_850].entries[i].level;
    return 0;
}
