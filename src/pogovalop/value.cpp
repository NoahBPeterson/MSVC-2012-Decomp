// Pogo value-profile probes: creation, collection, and lookup.
#include "fleet/pogovalop_s059.h"
#include "context.h"

char *getmem(unsigned pool, unsigned size);        // 0x10128440, memallo.obj

void __fastcall PogoSwExpandSwitches(tagFUNC *func);
void __fastcall SduUnnestTrees(tagFUNC *func);
void __fastcall PogoAnalyzeVCallProbe(tagFUNC *func, Tuple *tuple);
void __fastcall PogoAnalyzeValueProbe(tagFUNC *func, Tuple *tuple);

// @ 0x1021b270 forced frame align on; conv ?PogoAnalyzeValueProbe@@YIXPAUtagFUNC@@PAVTuple@@@Z dead=0
void __fastcall PogoExpandValueProbes(tagFUNC *func)
{
    PogoSwExpandSwitches(func);
    if (tlsContext.profileMode == 2) {
        tagPOGOVALUEPROBE *p = tlsContext.tls_107f0;
        while (p && p->field_28 != 0)
            p = p->next;
        if (p) {
            SduUnnestTrees(func);
            for (p = tlsContext.tls_107f0; p; p = p->next) {
                if (p->field_28 == 0) {
                    Tuple *t = p->tuple;
                    if (t->kind == 0xe)
                        PogoAnalyzeVCallProbe(func, t);
                    else
                        PogoAnalyzeValueProbe(func, t);
                }
            }
        }
        tlsContext.tls_107f0 = 0;
    }
}

// @ 0x1021b240 exact
void __fastcall PogoAppendValueProbe(tagPOGOVALUEPROBE *probe)
{
    tagPOGOVALUEPROBE *p = tlsContext.tls_107f0;
    if (!p) {
        tlsContext.tls_107f0 = probe;
        return;
    }
    while (p->next)
        p = p->next;
    p->next = probe;
}

// @ 0x1021ad00 forced shrinkwrap off
void __fastcall PogoAddValueProbe(Tuple *tuple, unsigned value)
{
    tagPOGOVALUEPROBE *probe = (tagPOGOVALUEPROBE *)getmem(0, 0x2c);
    probe->tuple = tuple;
    probe->value = value;
    PogoAppendValueProbe(probe);
}
