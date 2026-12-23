// build: ltcg
// @ 0x100fe900 exact
// @ 0x101dab40 exact
// ReachingNameAnalyzer constructors (optdbg.obj).
#include "fleet/optdbg_s038.h"
#include <unordered_map>

struct tagBV;

namespace ReachingName {

class ReachingNameAnalyzer {
public:
    class SymRegPairHash {
    public:
        unsigned operator()(const std::pair<unsigned long, unsigned long> &) const;
    };
private:
    typedef std::pair<unsigned long, unsigned long> Key;
    typedef UTCPoolAllocator<9, std::pair<Key, tagBV *> > Alloc;
    typedef std::unordered_map<Key, tagBV *, SymRegPairHash, std::equal_to<Key>, Alloc> Map;
    Map map;                                        // +0
    tagSYMBOL *symbol;                              // +0x20
    tagFUNC *func;                                  // +0x24
    OptDbg::CDbgInfoGenerator *gen;                 // +0x28
public:
    ReachingNameAnalyzer(tagFUNC *f, OptDbg::CDbgInfoGenerator *g);
};

unsigned ReachingNameAnalyzer::SymRegPairHash::operator()(
    const std::pair<unsigned long, unsigned long> &p) const
{
    return (unsigned)(p.first ^ p.second);
}

// @ 0x101dad00 forced frame align pad
ReachingNameAnalyzer::ReachingNameAnalyzer(tagFUNC *f, OptDbg::CDbgInfoGenerator *g)
    : func(f), gen(g)
{
}

} // namespace ReachingName
