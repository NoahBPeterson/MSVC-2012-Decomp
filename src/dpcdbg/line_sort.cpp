// build: ltcg
// std::sort of the line-number indices of a function, with a lambda as the predicate, and the
// helpers of <algorithm> that it needs. The lambda's name is a hash of the original file's text; it is declared under it.
#include <algorithm>

// CodeView's CV_Line_t and CV_Column_t.
struct LineEntry {
    unsigned offset;
    unsigned linenumStart : 24;
    unsigned deltaLineEnd : 7;
    unsigned fStatement : 1;
};
struct ColumnEntry {
    unsigned short offColumnStart;
    unsigned short offColumnEnd;
};
struct LineTable {
    unsigned field_0;
    LineEntry *lines;
    ColumnEntry *columns;
};

#pragma warning(disable:4483)
class __identifier("<lambda_53d39d4999d34b578cbad2d75efc5e04>") {
public:
    const LineTable *table;
    // The lambda's operator(), which has no public name.
    __declspec(noinline) bool sub_1023ddd0(unsigned a, unsigned b) const;
    __forceinline bool operator()(unsigned a, unsigned b) const { return sub_1023ddd0(a, b); }
};
typedef __identifier("<lambda_53d39d4999d34b578cbad2d75efc5e04>") LineOrder;

// Source order: first line, first column, last line, last column, then the code offset.
// @ 0x1023ddd0 exact
bool LineOrder::sub_1023ddd0(unsigned a, unsigned b) const
{
    const LineEntry *lines = table->lines;
    if (lines[a].linenumStart == lines[b].linenumStart)
    {
        const ColumnEntry *columns = table->columns;
        if (columns[a].offColumnStart == columns[b].offColumnStart)
        {
            // The sums stay in place: kept in locals, they change the registers of the whole function.
            if (lines[a].linenumStart + lines[a].deltaLineEnd == lines[b].linenumStart + lines[b].deltaLineEnd)
            {
                if (columns[a].offColumnEnd == columns[b].offColumnEnd)
                    return lines[a].offset < lines[b].offset;
                return columns[a].offColumnEnd < columns[b].offColumnEnd;
            }
            return lines[a].linenumStart + lines[a].deltaLineEnd < lines[b].linenumStart + lines[b].deltaLineEnd;
        }
        return columns[a].offColumnStart < columns[b].offColumnStart;
    }
    return lines[a].linenumStart < lines[b].linenumStart;
}

// The original keeps these steps of the sort as calls and inlines the small helpers. (Under a profile, c2 inlines only
// what is marked for it.)
template __forceinline unsigned &&std::_Move<unsigned &>(unsigned &);
template __forceinline std::_Scalar_ptr_iterator_tag std::_Ptr_cat<unsigned, unsigned>(unsigned *, unsigned *);
template __forceinline unsigned *std::_Move_backward<unsigned *, unsigned *>(unsigned *, unsigned *, unsigned *);
template __declspec(noinline) unsigned *std::_Move_backward<unsigned *, unsigned *>(unsigned *, unsigned *, unsigned *, std::_Scalar_ptr_iterator_tag);
template __declspec(noinline) void std::_Pop_heap<unsigned *, int, unsigned, LineOrder>(unsigned *, unsigned *, unsigned *, unsigned &&, LineOrder, int *);
template __declspec(noinline) void std::_Pop_heap_0<unsigned *, unsigned, LineOrder>(unsigned *, unsigned *, LineOrder, unsigned *);
template __declspec(noinline) void std::make_heap<unsigned *, LineOrder>(unsigned *, unsigned *, LineOrder);

// @ 0x1023c7e0 exact
// @ 0x1023d200 forced 0,1,5,9,6,7,8,11,10,2,3,4; counts entry=1000 bi@33.0=0:0:0 fill; speed off
// @ 0x1023d290 exact
// @ 0x1023d2d0 exact
// @ 0x1023d340 forced 0,1,3,2; counts entry=1000 fill; speed off
// @ 0x1023d400 exact
// @ 0x1023d430 exact
// @ 0x1023d450 exact
// @ 0x1023d4a0 forced shrinkwrap off
// @ 0x1023d570 exact
// @ 0x1023d5b0 exact
// @ 0x1023d910 exact
// @ 0x1023d930 forced frame align pad
template void std::sort<unsigned *, LineOrder>(unsigned *, unsigned *, LineOrder);
