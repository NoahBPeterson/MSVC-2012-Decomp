#include "pogopdb.h"
#include "context.h"

// @ 0x10217380 exact
tagPGDSIMPLEPROBERECORD * __fastcall PogoReadSimpleProbe(tagPGDSIMPLEPROBERECORD *probe, tagPGDSIMPLECOUNTRECORD **count)
{
    void *value;
    if (g_103fa254.value)
        value = (void *)g_103fa254.value;
    else if (tlsContext.dataSet)
        value = tlsContext.dataSet->field_4;
    else
        value = ((PogoDbState *)tlsContext.tls_10814)->field_28;
    return PogoDbReadSimpleProbeEx(probe, count, ((PogoDbState *&)tlsContext.tls_10814), value);
}

// @ 0x102173d0 exact
tagPGDVALUEPROBERECORD * __fastcall PogoReadValueProbe(tagPGDVALUEPROBERECORD *probe, tagPGDVALUECOUNTRECORD **count)
{
    void *value;
    if (g_103fa254.value)
        value = (void *)g_103fa254.value;
    else if (tlsContext.dataSet)
        value = tlsContext.dataSet->field_4;
    else
        value = ((PogoDbState *)tlsContext.tls_10814)->field_28;
    return PogoDbReadValueProbeEx(probe, count, ((PogoDbState *&)tlsContext.tls_10814), value);
}
