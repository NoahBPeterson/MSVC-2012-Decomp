// build: ltcg /GS
#include "guid.h"
extern "C" bool operator!=(const _GUID &, const _GUID &);
class PDB {
public:
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual unsigned QueryAge() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void slot12() = 0;
    virtual void slot13() = 0;
    virtual void slot14() = 0;
    virtual void slot15() = 0;
    virtual void slot16() = 0;
    virtual void slot17() = 0;
    virtual void slot18() = 0;
    virtual void slot19() = 0;
    virtual void slot20() = 0;
    virtual int QuerySignature2(_GUID *) = 0;
};
namespace TypeSystem {
class PdbTRP {
    char field_0[0x14];
    PDB *pdb;
public:
    int Validate(_GUID, unsigned);
};

// @ 0x101b3f10 forced 0,3,4,2/1; counts entry=1000 fill; speed off; frame align pad
int PdbTRP::Validate(_GUID signature, unsigned age)
{
    _GUID actual;
    if (!pdb->QuerySignature2(&actual))
        return 0;
    _GUID expected = signature;
    if (expected != actual)
        return 0;
    return pdb->QueryAge() >= age;
}
}
