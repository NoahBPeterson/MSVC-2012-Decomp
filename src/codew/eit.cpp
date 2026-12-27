// build: ltcg
// The exception table of a method that uses structured exception handling.
#include "context.h"
struct tagFUNC;
struct tagSYMBOL;
struct tagCILMETASCOPE;
struct DATABUF;

struct tagREGION;
class Tuple {
public:
    char field_0[0xc];
    unsigned char kind;                             // 0x0c
    char field_d[0xb];
    long offset;                                    // 0x18: a label's offset in the code
    char field_1c[8];
    Tuple *field_24;                                // 0x24
    char field_28[4];
    Tuple *field_2c;                                // 0x2c
};

// A guarded region of the function.
struct EitRegion {
    int field_0;
    int kind;                                       // 0x04: 1 has a filter
    char field_8[0x14];
    Tuple *handlerStart;                            // 0x1c
    char field_20[8];
    Tuple *filter;                                  // 0x28
    char field_2c[4];
    Tuple *handlerEnd;                              // 0x30
    char field_34[4];
    Tuple *tryStart;                                // 0x38
    char field_3c[0xc];
    unsigned char flags;                            // 0x48: 2 for a fault handler
    char field_49[0x57];
    Tuple *tryEnd;                                  // 0xa0
};

// One clause: a region, or three labels when separate is set.
struct tagEIT {
    union { EitRegion *region; Tuple *tryStart; };
    Tuple *handlerStart;
    Tuple *handlerEnd;
    int separate;
    tagEIT *next;
};

struct tagMOD {
    char field_0[0x2f4];
    char scope[4];                                  // 0x2f4: a tagCILMETASCOPE
};

unsigned long IMetaClassToken(tagCILMETASCOPE *scope, const unsigned short *name);
void WvmEmitEITHeader(unsigned count, DATABUF *buf);
void WvmEmitEITRecord(unsigned long kind, unsigned long tryStart, unsigned long tryEnd, unsigned long handlerStart,
                      unsigned long handlerEnd, unsigned long token, int, tagSYMBOL *, DATABUF *buf);

// As in labeloffset.cpp: the caller relies on edx being kept.
__declspec(noinline) long WvmCoGetLabelOffset(Tuple *tuple)
{
    Tuple *label;
    if (tuple->kind == 0x1a)
        label = tuple->field_2c;
    else
        label = tuple->field_24;
    return label->offset;
}

static __forceinline unsigned long ClassToken()
{
    return IMetaClassToken((tagCILMETASCOPE *)tlsContext.module->scope, (const unsigned short *)L"System.ClassReferenceNull");
}

// @ 0x101f2210 exact
void WvmEmitEITForSEH(tagFUNC *, long offset, DATABUF *buf)
{
    offset += 12;
    WvmEmitEITHeader(((unsigned &)tlsContext.tls_12424), buf);
    for (tagEIT *entry = tlsContext.tls_1241c; entry; entry = entry->next) {
        unsigned long kind, tryStart, tryEnd, handlerStart, handlerEnd, token;
        if (entry->separate) {
            kind = 4;
            tryStart = WvmCoGetLabelOffset(entry->tryStart) - offset;
            tryEnd = WvmCoGetLabelOffset(entry->handlerStart) - offset;
            handlerStart = tryEnd;
            handlerEnd = WvmCoGetLabelOffset(entry->handlerEnd) - offset;
            token = ClassToken();
        } else {
            EitRegion *region = entry->region;
            tryStart = WvmCoGetLabelOffset(region->tryStart) - offset;
            tryEnd = WvmCoGetLabelOffset(region->tryEnd) - offset;
            handlerStart = region->handlerStart->offset - offset;
            handlerEnd = region->handlerEnd->offset - offset;
            switch (region->kind) {
            default:
                token = ClassToken();
                kind = region->flags & 2 ? 4 : 2;
                break;
            case 1:
                token = region->filter->offset - offset;
                kind = 1;
                break;
            }
        }
        WvmEmitEITRecord(kind, tryStart, tryEnd, handlerStart, handlerEnd, token, 0, 0, buf);
    }
}
