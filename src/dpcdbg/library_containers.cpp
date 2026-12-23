// @ 0x1023d990 forced frame align pad
// @ 0x1023d970 forced frame align pad
// @ 0x1023c6b0 forced frame align pad
// @ 0x1023c930 exact
// @ 0x1023ccc0 exact
// @ 0x10240cf0 exact
// @ 0x1023c950 exact
// @ 0x1023cba0 exact
// @ 0x10240cc0 exact
// Library container members from dpcdbg.obj.
#include "pool.h"
#include <map>
#include <set>
#include <vector>
#include <string>

struct DEFRANGESYMHLSL;
typedef std::vector<const DEFRANGESYMHLSL *, UTCPoolAllocator<8, const DEFRANGESYMHLSL *> > DefRangeVec;
struct LocalSymInfo {
    unsigned field_0;
    DefRangeVec ranges;
    LocalSymInfo();
    LocalSymInfo(const LocalSymInfo &);
};
class CompareUTFStrings {
public:
    bool operator()(const unsigned char *left, const unsigned char *right);
};
namespace DebugInfoClasses {
struct BytecodeRange { unsigned int a, b; bool operator<(const BytecodeRange &) const; };
struct CDPCDbgInfoGenerator {
    struct TupleBytecodeInfo { unsigned int a, b, c; bool operator<(const TupleBytecodeInfo &) const; };
};
}
typedef std::map<const unsigned char *, LocalSymInfo, CompareUTFStrings, UTCPoolAllocator<8, std::pair<const unsigned char *, LocalSymInfo> > > LocalSymMap;
typedef std::map<unsigned int, long, std::less<unsigned int>, UTCPoolAllocator<8, std::pair<unsigned int, long> > > SymTagMap;
typedef std::set<DebugInfoClasses::CDPCDbgInfoGenerator::TupleBytecodeInfo, std::less<DebugInfoClasses::CDPCDbgInfoGenerator::TupleBytecodeInfo>, UTCPoolAllocator<8, DebugInfoClasses::CDPCDbgInfoGenerator::TupleBytecodeInfo> > TbiSet;
typedef std::set<DebugInfoClasses::BytecodeRange, std::less<DebugInfoClasses::BytecodeRange>, UTCPoolAllocator<8, DebugInfoClasses::BytecodeRange> > RangeSet;
template class std::map<const unsigned char *, LocalSymInfo, CompareUTFStrings, UTCPoolAllocator<8, std::pair<const unsigned char *, LocalSymInfo> > >;
template class std::map<unsigned int, long, std::less<unsigned int>, UTCPoolAllocator<8, std::pair<unsigned int, long> > >;
template class std::set<DebugInfoClasses::CDPCDbgInfoGenerator::TupleBytecodeInfo, std::less<DebugInfoClasses::CDPCDbgInfoGenerator::TupleBytecodeInfo>, UTCPoolAllocator<8, DebugInfoClasses::CDPCDbgInfoGenerator::TupleBytecodeInfo> >;
template class std::set<DebugInfoClasses::BytecodeRange, std::less<DebugInfoClasses::BytecodeRange>, UTCPoolAllocator<8, DebugInfoClasses::BytecodeRange> >;
template class std::basic_string<char, std::char_traits<char>, std::allocator<char> >;
