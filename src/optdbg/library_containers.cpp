// @ 0x100fcbc0 exact
// @ 0x101dab00 exact
// @ 0x101dd140 exact
// @ 0x101dd180 exact
// @ 0x101dd200 exact
// @ 0x101e1cb0 exact
// @ 0x101e6d70 exact
// Library container members from optdbg.obj.
#include "pool.h"
#include <vector>
#include <list>
#include <unordered_map>
#include <utility>
struct InlinedFrame;
struct tagBV;
namespace ReachingName {
class ReachingNameAnalyzer {
public:
    class SymRegPairHash {
    public:
        size_t operator()(const std::pair<unsigned long, unsigned long> &) const;
    };
};
}
typedef std::vector<unsigned char, UTCPoolAllocator<8, unsigned char> > ByteVec;
typedef std::list<InlinedFrame *, UTCPoolAllocator<8, InlinedFrame *> > FrameList;
typedef std::_Umap_traits<std::pair<unsigned long, unsigned long>, tagBV *, std::_Uhash_compare<std::pair<unsigned long, unsigned long>, ReachingName::ReachingNameAnalyzer::SymRegPairHash, std::equal_to<std::pair<unsigned long, unsigned long> > >, UTCPoolAllocator<9, std::pair<std::pair<unsigned long, unsigned long>, tagBV *> >, false> BvTraits;
template class std::vector<unsigned char, UTCPoolAllocator<8, unsigned char> >;
template class std::list<InlinedFrame *, UTCPoolAllocator<8, InlinedFrame *> >;
template class std::_Hash<BvTraits>;
