#include <map>
#include "pool.h"

class Tuple {
public:
    char pad_0[0xd];
    unsigned char flags;  // 0xd: bit 0 = is an instruction
};

struct HLSLCodeSegLoc {
    int file;                 // 0
    unsigned short line;      // 4
    char pad_6[2];
    int offset;               // 8
    short seg;                // 0xc
    char pad_e[2];
    HLSLCodeSegLoc *next;     // 0x10
    static bool __fastcall AreCodeSegsAdjacent(HLSLCodeSegLoc &a, const HLSLCodeSegLoc &b);
};

template <int N, class T, class U> T *__fastcall Allocate(U);

typedef std::map<unsigned, long, std::less<unsigned>,
                 UTCPoolAllocator<0, std::pair<const unsigned, long> > > LocationMap;

// Out-of-line compare, as in the original (not inlined).
template <>
bool LocationMap::const_iterator::operator==(const LocationMap::const_iterator &) const;

class TupleToHLSLCodeSegLocMap {
public:
    Tuple *curTuple;        // 0x0
    Tuple *otherTuple;      // 0x4
    unsigned field_8;
    unsigned short field_c;
    short field_e;
    LocationMap *locations; // 0x10
    void __thiscall EndTuple(Tuple *, unsigned, short);
};

// @ 0x1022d1b0 open 94% frame: same size now; original has sub esp,0x28 (one extra 4-byte slot), saves esi in the prologue, loads field_c with movzx, and holds the found node in esi / p in ebx (build swaps them). Map value is long (mangles IJ).
void __thiscall TupleToHLSLCodeSegLocMap::EndTuple(Tuple *t, unsigned end, short endSeg)
{
    if (!t || !(t->flags & 1) || t != curTuple)
        return;
    if (field_8 <= end && !(field_8 == end && (short)field_c > endSeg)) {
        HLSLCodeSegLoc loc;
        loc.next = 0;
        loc.line = field_c;
        loc.seg = endSeg;
        loc.file = field_8;
        loc.offset = end;
        LocationMap *map = locations;
        LocationMap::iterator found = map->find(reinterpret_cast<const unsigned &>(t));
        if (found == map->end()) {
            std::pair<unsigned, unsigned> entry((unsigned)t, 0);
            entry.second = (unsigned)Allocate<0, HLSLCodeSegLoc, HLSLCodeSegLoc &>(loc);
            locations->insert(std::move(entry));
        } else {
            LocationMap::value_type &head = *found;
            HLSLCodeSegLoc *p = (HLSLCodeSegLoc *)head.second;
            do {
                if (HLSLCodeSegLoc::AreCodeSegsAdjacent(*p, loc)) {
                    curTuple = 0;
                    return;
                }
                p = p->next;
            } while (p);
            {
                p = (HLSLCodeSegLoc *)head.second;
                while (p->next)
                    p = p->next;
                p->next = Allocate<0, HLSLCodeSegLoc, HLSLCodeSegLoc &>(loc);
            }
        }
    }
    curTuple = 0;
}
