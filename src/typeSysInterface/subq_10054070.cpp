// @ 0x10054070 forced 0,15,16,26,2,3,9,10,11,5,6,7,8,12,13,14,4,19,20,21,27,28,23,24,25,17,18,1,22; counts entry=1000 bi@45.0=0:0:0 fill; frame align pad; speed off
// TypeSystem::OverriddenOrInheritSet from typeSysInterface.obj.
// Looks one slot up in a vftable, records which symbols other than `sym` the slot holds, and does the same for the
// derived vftables.

typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];

struct tagBV;
struct tagSYMBOL;
struct tagSYMBOL { char field_0[0x28]; unsigned long id; };
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit; // 0x00
    BitWord bits;           // 0x04
    tagSBV *next;           // 0x0c
};
#pragma pack(pop)
tagSBV *SbvGetOrAddNode(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);

template <int Pool, class T> class UTCPoolAllocator {
public:
    typedef T value_type;
    UTCPoolAllocator() {}
    template <class U> UTCPoolAllocator(const UTCPoolAllocator<Pool, U> &) {}
};

namespace std {
template <class T, class A> class vector {
public:
    T *_Myfirst, *_Mylast, *_Myend;
    __forceinline unsigned size() const { return _Mylast - _Myfirst; }
    __forceinline T &operator[](unsigned i) const { return _Myfirst[i]; }
    void push_back(const T &);
};
}

namespace TypeSystem {

struct Vftable;

struct VftableSym {
    tagSYMBOL *sym;  // 0x00
    VftableSym *next; // 0x04
};

struct Vftable {
    int field_0;
    std::vector<VftableSym *, UTCPoolAllocator<8, VftableSym *> > *entries;
    unsigned long *id;              // 0x08
    int field_c;
    std::vector<Vftable *, UTCPoolAllocator<8, Vftable *> > *derived;  // 0x10
};

typedef std::vector<Vftable *, UTCPoolAllocator<8, Vftable *> > VftableVec;

static __forceinline void SetBit(tagBV *set, unsigned long bit)
{
    tagSBV *node = SbvGetOrAddNode(set, bit);
    node->bits |= BIT_masks[bit & 63];
}

static __forceinline VftableSym *EntryAt(Vftable *vt, unsigned long idx)
{
    if (!vt->entries || idx >= vt->entries->size())
        return 0;
    return (*vt->entries)[idx];
}

void __fastcall OverriddenOrInheritSet(Vftable *vt, unsigned long idx, tagSYMBOL *sym,
    tagBV *overriding, VftableVec *inheriting, tagBV *owners)
{
    Vftable *self = vt;  // only this copy has its address taken; vt stays in a register
    VftableSym *entry = EntryAt(vt, idx);
    int found = 0;
    int other = 0;
    do {
        tagSYMBOL *s = entry->sym;
        if (s == sym) {
            found = 1;
        } else if (overriding) {
            other = 1;
            SetBit(overriding, s->id);
        }
        entry = entry->next;
    } while (entry);

    if (!owners) {
        if (other) {
            inheriting->push_back(self);
            vt = self;
        }
    } else {
        if (!found)
            return;
        SbvSetBit(owners, *vt->id);
    }

    if (!vt->derived)
        return;
    for (Vftable **p = vt->derived->_Myfirst; p != vt->derived->_Mylast; ++p) {
        if (EntryAt(*p, idx))
            OverriddenOrInheritSet(*p, idx, sym, overriding, inheriting, owners);
    }
}

} // namespace TypeSystem
