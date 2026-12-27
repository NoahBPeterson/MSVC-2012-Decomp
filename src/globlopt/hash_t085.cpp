// Scalar replacement's symbol tests and its hash table.
#include "globopt.h"
#include "context.h"

unsigned char LoptIsInductionVariable(Tuple *t);

// The node hanging off tagSYM::field_1c that describes a scalar-replacement use.
struct tagSRUse {
    int field_0;
    unsigned field_4;
    int field_8;
    Tuple *field_c;
};

// @ 0x1019d0f0 forced 0,1,3,5,6,2,4
int LoptSymHasSRBlockingHshDefs(tagSYM *sym)
{
    tagSRUse *use = *(tagSRUse **)((char *)sym + 0x1c);
    unsigned kind = use->field_4;
    return kind >= 0x52c && (kind <= 0x52d || kind == 0x53a)
        && !LoptIsInductionVariable(use->field_c);
}

struct tagHASHENTRY {
    Tuple *field_0;
    void *field_4;
    tagHASHENTRY *field_8;
};

// @ 0x101b4160 forced 0,3,4,1,5,2,6,7
tagHASHENTRY *LoptSearchScalarReplaceHash(tagSYM *sym)
{
    Tuple *t = (Tuple *)sym->field_c;
    // the hash is the whole dword at 0x20, of which Tuple::line is only the low half
    unsigned hash = *(unsigned *)((char *)t + 0x20) & 0x1f;
    tagHASHENTRY *e = tlsContext.tls_de80[hash];
    for (;;) {
        if (!e)
            break;
        if (e->field_0 == t)
            return (tagHASHENTRY *)e->field_4;
        e = e->field_8;
    }
    return 0;
}
