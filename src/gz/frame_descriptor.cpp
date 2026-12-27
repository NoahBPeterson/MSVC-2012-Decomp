#include "tuple.h"
#include "context.h"
struct tagSYMBOL {
    char field_0[0x28];
    unsigned long index;
};
struct RTCFRAMEDESC {
    tagSYMBOL *symbol;
    Tuple *name;
    int field_8;
    RTCFRAMEDESC *next;
};
struct tagBV {
    void *head;
    unsigned char pool;
};
enum tagMEMPOOL { framePool = 0 };
tagBV *BvAllocPbv(tagMEMPOOL);
unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);
tagSYMBOL *RtcEmitVarNameToInitIl(tagSYMBOL *);
tagSYM *SymMakeUserVar(tagSYMBOL *);
char *getmem(unsigned, unsigned);

// @ 0x10047f60 forced 0,8,9,10,1,7,2,3,4,5,6; reg _index$1 ebx; reg _desc$1#2 esi; shrinkwrap off
RTCFRAMEDESC *RtcFindOrCreateSymDesc(tagSYMBOL *sym)
{
    if (((tagBV * volatile&)tlsContext.tls_e0ac)) {
        unsigned long index = sym->index;
        if (SbvTestBit(((tagBV * volatile&)tlsContext.tls_e0ac), index)) {
            RTCFRAMEDESC *desc = tlsContext.frameDescriptors;
            while (desc && desc->symbol->index != index)
                desc = desc->next;
            return desc;
        }
    }
    if (!((tagBV * volatile&)tlsContext.tls_e0ac)) {
        tagBV *bits = BvAllocPbv(framePool);
        bits->pool = framePool;
        ((tagBV * volatile&)tlsContext.tls_e0ac) = bits;
    }
    SbvSetBit(((tagBV * volatile&)tlsContext.tls_e0ac), sym->index);
    RTCFRAMEDESC *desc = (RTCFRAMEDESC *)getmem(framePool, sizeof(RTCFRAMEDESC));
    desc->symbol = sym;
    desc->next = tlsContext.frameDescriptors;
    desc->name = Tuple::MakeDataAddr(0x4fd, SymMakeUserVar(RtcEmitVarNameToInitIl(sym)));
    tlsContext.frameDescriptors = desc;
    return desc;
}
