// build: ltcg
// Source positions (line, then column) against ranges of them, and the search of
// the bytecode ranges of a source range (dpcdbg.obj).
#include "pool.h"

// @ 0x1023faf0 exact
// Where a position lies: -1 before the range, 0 inside it, 1 behind it.
__declspec(noinline) int sub_1023faf0(unsigned line, unsigned column, unsigned firstLine, unsigned firstColumn,
                                      unsigned lastLine, unsigned lastColumn)
{
    if (line < firstLine || (line == firstLine && column < firstColumn))
        return -1;
    if (line > lastLine || (line == lastLine && column > lastColumn))
        return 1;
    return 0;
}

// @ 0x1023e560 exact
// Whether two ranges have a position in common.
__declspec(noinline) bool sub_1023e560(unsigned firstLine, unsigned firstColumn, unsigned lastLine, unsigned lastColumn,
                 unsigned otherFirstLine, unsigned otherFirstColumn, unsigned otherLastLine, unsigned otherLastColumn)
{
    return sub_1023faf0(firstLine, firstColumn, otherFirstLine, otherFirstColumn, otherLastLine, otherLastColumn) == 0
        || sub_1023faf0(lastLine, lastColumn, otherFirstLine, otherFirstColumn, otherLastLine, otherLastColumn) == 0
        || sub_1023faf0(otherFirstLine, otherFirstColumn, firstLine, firstColumn, lastLine, lastColumn) == 0
        || sub_1023faf0(otherLastLine, otherLastColumn, firstLine, firstColumn, lastLine, lastColumn) == 0;
}

// The set member that the original calls, declared but not defined here so the
// call stays out of line.
namespace std {

template <class Vt>
struct _Tree_simple_types { typedef Vt value_type; };

template <class Ty>
class _Tree_val {
public:
    typedef typename Ty::value_type value_type;
    void *_Myhead;
    unsigned _Mysize;
};

template <class Mytree>
class _Tree_const_iterator {
public:
    Mytree *_Ptr;
};

template <class K, class Pr, class A>
class set {
public:
    typedef _Tree_const_iterator<_Tree_val<_Tree_simple_types<K> > > iterator;
    pair<iterator, bool> insert(const K &);
};

} // namespace std

// A search key: one source position.
struct HLSLCodeLoc {
    unsigned a, b;
    static int __fastcall Compare(const HLSLCodeLoc &, const HLSLCodeLoc &);
};

namespace DebugInfoClasses {

struct BytecodeRange {
    unsigned int first;
    unsigned int last;
    bool operator<(const BytecodeRange &) const;
};

typedef std::set<BytecodeRange, std::less<BytecodeRange>,
                 UTCPoolAllocator<8, BytecodeRange> > BytecodeRangeSet;

// One code-segment location: source offset of the segment and its packed
// bytecode position (start in the low 24 bits, length in bits 24..30).
struct HLSLCodeSegLoc {
    unsigned int offset;                            // 0
    unsigned int packed;                            // 4
};

// The source position pair of a code-segment location.
struct HLSLSourceLoc {
    unsigned short first;                           // 0
    unsigned short last;                            // 2
};

class HLSLDbgInfo {
public:
    unsigned int count;                             // 0
    HLSLCodeSegLoc *locs;                           // 4
    HLSLSourceLoc *sourceLocs;                      // 8
    unsigned int *order;                            // 0xc
    HLSLCodeLoc *keys;                               // 0x10
    unsigned int offsetBase;                        // 0x14
    unsigned int endOffset;                         // 0x18
    void *field_1c;                                 // 0x1c
    void *localSymbols;                             // 0x20
    void *globalSymbols;                            // 0x24
    void GetBytecodeRangesForHLSLSourceRange(unsigned, unsigned, unsigned, unsigned,
                                             BytecodeRangeSet *);
};

} // namespace DebugInfoClasses

using namespace DebugInfoClasses;

// The lines of code-segment location k: the first in the low 24 bits, the
// count of further lines in bits 24..30.
#define LOC_FIRST_LINE(k) (locs[k].packed & 0xffffff)
#define LOC_LAST_LINE(k) (LOC_FIRST_LINE(k) + (locs[k].packed >> 24 & 0x7f))

// @ 0x1023f700 open 99% frame: one byte left, 4 unused bytes at the bottom of the frame (sub esp, 0x30; ours 0x2c). frame align pad gives the size but moves every slot down by 4; no unused or by-reference local that was tried leaves a slot; frame align pad+callee, pad-callee and on, slot and csplit on each of the 13 elements do not give it either. The three 8-byte objects and esp are all 8-aligned with the 4 bytes at the bottom, so it looks like padding below the frame, not a variable
// HLSLDbgInfo::GetBytecodeRangesForHLSLSourceRange: adds the bytecode ranges of the
// code-segment locations that overlap a source range.
void HLSLDbgInfo::GetBytecodeRangesForHLSLSourceRange(
    unsigned beginLine, unsigned beginCol, unsigned endLine, unsigned endCol,
    BytecodeRangeSet *ranges)
{
    HLSLCodeLoc key;
    key.a = beginLine;
    key.b = beginCol;
    const HLSLCodeLoc *keys = this->keys;

    // Binary search for the first key not below the start position.
    unsigned i;
    if (HLSLCodeLoc::Compare(key, keys[0]) <= 0) {
        i = 0;
    } else {
        unsigned n = count;
        if (HLSLCodeLoc::Compare(key, keys[n - 1]) > 0) {
            i = n;
        } else {
            i = 0;
            unsigned hi = n - 1;
            while (i < hi) {
                unsigned mid = (i + hi) / 2;
                if (HLSLCodeLoc::Compare(key, keys[mid]) <= 0)
                    hi = mid;
                else
                    i = mid + 1;
            }
        }
    }

    if (i == count)
        return;

    // Walk back to the first location that the start position is not behind.
    for (; i != 0; i--) {
        unsigned k = order[i - 1];
        if (sub_1023faf0(beginLine, beginCol, LOC_FIRST_LINE(k), sourceLocs[k].first,
                         LOC_LAST_LINE(k), sourceLocs[k].last) > 0)
            break;
    }

    for (; i < count; i++) {
        unsigned k = order[i];
        if (sub_1023faf0(endLine, endCol, LOC_FIRST_LINE(k), sourceLocs[k].first,
                         LOC_LAST_LINE(k), sourceLocs[k].last) < 0)
            return;
        if (!sub_1023e560(beginLine, beginCol, endLine, endCol, LOC_FIRST_LINE(k), sourceLocs[k].first,
                          LOC_LAST_LINE(k), sourceLocs[k].last))
            continue;
        unsigned first = locs[k].offset + offsetBase;
        unsigned last = k == count - 1 ? endOffset : locs[k + 1].offset + offsetBase;
        if (first == last)
            continue;
        BytecodeRange range;
        range.first = first;
        range.last = last;
        ranges->insert(range);
    }
}

// The order of two source positions (the body of code_loc.cpp; the caller above
// was compiled knowing what it does to its arguments, not which registers it keeps).
__declspec(noinline) int __fastcall HLSLCodeLoc::Compare(const HLSLCodeLoc &x, const HLSLCodeLoc &y)
{
    if (x.a == y.a && x.b == y.b) return 0;
    if (x.a > y.a || (x.a == y.a && x.b > y.b)) return 1;
    return -1;
}

// The order of the keys is also handed out as a function.
int (__fastcall *HLSLCodeLocOrder)(const HLSLCodeLoc &, const HLSLCodeLoc &) = HLSLCodeLoc::Compare;
