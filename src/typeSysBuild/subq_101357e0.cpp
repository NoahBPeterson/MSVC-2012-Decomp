// build: ltcg
#include "module.h"
#include "pool.h"
#include <unordered_map>
#include <utility>

struct tagBV;

namespace TypeSystem {
class LookupContext;

typedef std::unordered_map<unsigned int, unsigned int, std::hash<unsigned int>,
    std::equal_to<unsigned int>, UTCPoolAllocator<38, std::pair<unsigned int, unsigned int> > > Uu38;
typedef std::unordered_map<unsigned int, unsigned int, std::hash<unsigned int>,
    std::equal_to<unsigned int>, UTCPoolAllocator<35, std::pair<unsigned int, unsigned int> > > Uu35;

class TRP {
public:
    virtual void slot_0() = 0;
    virtual void Begin() = 0;
    virtual void slot_8() = 0;
    virtual void End() = 0;
    int field_4;
    tagBV *indices;
    int field_c;
};

class Builder;

class Merger {
public:
    int field_0;            // 0x00
    LookupContext *field_4; // 0x04
    void MergeTypes(tagBV *, unsigned int, Uu38 *, TRP *, tagMOD *);
};

class Builder {
public:
    int field_0;     // 0x00
    Merger *field_4; // 0x04
    void MergeAndCreateTypes(Uu38 *, Uu35 *, tagBV *, TRP *, tagMOD *);
    void CreateLocalTI2TypeMap(tagBV *, LookupContext *, TRP *, Uu35 *);
};

class TransitiveClosure {
public:
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    unsigned int field_14;
    int field_18;
    friend class Builder;
private:
    tagBV *ComputeTransitiveClosureCore(tagBV *, Uu38 *, TRP *);
};

// The original's MergeTypes does not read its module argument.
__declspec(noinline) void Merger::MergeTypes(tagBV *bv, unsigned int closure, Uu38 *m1, TRP *trp, tagMOD *)
{
    field_0 = (int)bv + closure / 3 + (int)m1 + (int)trp;
}

// @ 0x101357e0 forced frame align pad
void Builder::MergeAndCreateTypes(Uu38 *m1, Uu35 *m2, tagBV *bv, TRP *trp, tagMOD *mod)
{
    TransitiveClosure tc;
    tagBV *merged = tc.ComputeTransitiveClosureCore(bv, m1, trp);
    field_4->MergeTypes(merged, tc.field_14, m1, trp, (tagMOD *)&tc);
    ((Builder *)field_4)->CreateLocalTI2TypeMap(merged, field_4->field_4, trp, (Uu35 *)field_4);
    mod->field_3a0 = trp->field_c;
}
}
