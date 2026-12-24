// ReachingNameAnalyzer::ReachingToMustOwnership (ReachingName.obj), with the map as the public names spell it:
// its allocator draws from pool 9.
// @ 0x101e1bf0 exact
#include <unordered_map>
#include "pool.h"

struct tagBV {
    void *head;
    unsigned char pool;                         // +4
};
struct tagSYM {
    char pad_0[0xc];
    tagSYM *base;                               // +0xc
    char pad_10[0x10];
    unsigned id;                                // +0x20
    char pad_24[0x14];
    tagBV *defs;                                // +0x38
};
class Tuple {
public:
    char pad_0[0x24];
    tagSYM *sym;                                // +0x24
    tagSYM *reg;                                // +0x28
};
enum tagMEMPOOL;

tagBV *BvAllocPbv(tagMEMPOOL pool);
void SbvCopy(tagBV *dst, tagBV *src);
void SbvAnd(tagBV *dst, tagBV *src);

namespace ReachingName {

struct ReachingNamingDefInfo {
    tagSYM *sym;                                // +0, the normalized symbol, as RecordOneGen stores it
    Tuple *operand;                             // +4, the operand that defines it
};

class ReachingNameAnalyzer {
    tagBV *ReachingToMustOwnership(ReachingNamingDefInfo *info);

public:
    class SymRegPairHash {
    public:
        size_t operator()(const std::pair<unsigned long, unsigned long> &p) const
        {
            return p.first + (p.second << 16);
        }
    };

    typedef std::pair<unsigned long, unsigned long> SymRegPair;
    typedef std::unordered_map<SymRegPair, tagBV *, SymRegPairHash, std::equal_to<SymRegPair>,
        UTCPoolAllocator<9, std::pair<SymRegPair, tagBV *> > > MustOwnershipMap;

private:

    MustOwnershipMap mustOwnership;             // +0
};

} // namespace ReachingName

// A call in the original: declared here without a body.
template<> bool ReachingName::ReachingNameAnalyzer::MustOwnershipMap::const_iterator::operator!=(
    const ReachingName::ReachingNameAnalyzer::MustOwnershipMap::const_iterator &) const;

namespace ReachingName {

// The definitions a symbol and the register it sits in have in common, computed once for each such pair.
// @ 0x101e1930 open 96% frame: shrinkwrap off leaves one byte, the frame size (0x18 in the original, 0x14 here). Adding frame align pad moves the live slots down four bytes and leaves eleven bytes different
tagBV *ReachingNameAnalyzer::ReachingToMustOwnership(ReachingNamingDefInfo *info)
{
    tagSYM *reg = info->operand->reg->base;
    tagSYM *name = info->operand->sym;
    SymRegPair key(name->id, reg->id);
    MustOwnershipMap::iterator it = mustOwnership.find(key);
    if (it != mustOwnership.end())
        return it->second;
    tagBV *result = BvAllocPbv((tagMEMPOOL)9);
    result->pool = 9;
    tagBV *defs = info->sym->defs;
    if (!defs)
        defs = name->defs;
    if (defs) {
        tagBV *regDefs = reg->defs;
        SbvCopy(result, defs);
        SbvAnd(result, regDefs);
    }
    mustOwnership[key] = result;
    return result;
}

} // namespace ReachingName
