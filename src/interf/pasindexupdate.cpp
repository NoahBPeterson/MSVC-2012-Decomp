// interf.obj: update the PAS index recorded on a tuple.
// build: /Oy
#include "internal.h"
#include "context.h"

struct PasWord { unsigned lo, hi; };                    // map table is walked two words to an entry

unsigned ItfNewPAS(unsigned pas, long delta, unsigned baseType);

// superseded by src/interf/itfupdatepasindex.cpp (writes its own marker for 0x10172440)
void __fastcall ItfUpdatePasIndex(Tuple *t, unsigned pas)
{
    if (pas >= tlsContext.tls_ec48) {
        unsigned short kind = (unsigned short)t->type.bits & 0xfff;
        unsigned slot = (unsigned)t->field_28 - tlsContext.tls_ec48;
        slot += slot;
        unsigned delta = ((PasWord *&)tlsContext.pasMap)[slot + 1].hi;
        unsigned other = (pas - tlsContext.tls_ec48) * 2;
        delta -= ((PasWord *&)tlsContext.pasMap)[other + 1].hi;
        t->field_28 = (int)ItfNewPAS(pas, delta, kind);
    }
}
