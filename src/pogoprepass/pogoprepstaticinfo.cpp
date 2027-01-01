// Counts the instructions and probes of a function and lists the functions it calls and the ranges of its probes.
#include "callgraph.h"
#include "fesymbol.h"
#include "block.h"
struct tagBLOCK;
struct tagBV;
struct tagFLOWGRAPH;
#pragma pack(push, 1)
#pragma pack(pop)
enum tagMEMPOOL { MP_POGO = 0x14 };
struct ProbeRange {
    int first;
    int count;
};
struct tagPROBEINFO {
    int field_0[2];
    int first;                      // 0x08
    int field_c;
    unsigned site;                  // 0x10
    unsigned char count;
    unsigned char field_15;
    unsigned short flags;           // 0x16
    int field_18[3];
    unsigned char valueFlags;       // 0x24
};
struct ProbeLink {
    tagPROBEINFO *probe;
    unsigned long callee;
    ProbeLink *next;
    unsigned char flags;
};
struct BlockProbes {
    unsigned short instructions;
    ProbeLink *calls;
    tagPROBEINFO *probe;            // 0x08
    int field_c[3];
    int kind;                       // 0x18
};
struct tagFLOWGRAPH { tagBLOCK *first; };
template <class T, class V> struct AccessControlledBase {
    T value;
    const T operator+=(T);
};
template <class T, class V> class AccessControlled : public AccessControlledBase<T, V> {};
class ValidateNoWorkerWrite;
template <> const __int64 AccessControlledBase<__int64, ValidateNoWorkerWrite>::operator+=(__int64);
extern AccessControlled<__int64, ValidateNoWorkerWrite> PogoPrepTotalStaInst;
char *getmem(unsigned, unsigned);
tagBV *FbvCreate(tagMEMPOOL, unsigned long);
tagSYMBOL *PogoCgMapPogoSymIdToSsr(unsigned long);
// @ 0x1021a0f0 forced frame align on
void PogoPrepStaticInfo(tagCALLGRAPHNODE *node, tagFLOWGRAPH *graph)
{
    unsigned instructions = 0;
    int probes = 0;
    unsigned last = 0;
    for (tagBLOCK *block = graph->first; block; block = block->next) {
        instructions += ((BlockProbes *)block->trace)->instructions;
        for (ProbeLink *link = ((BlockProbes *)block->trace)->calls; link; link = link->next)
            if (link->probe->site != ~0u && link->probe->site > last)
                last = link->probe->site;
        switch (((BlockProbes *)block->trace)->kind) {
        case 0:
            if (((BlockProbes *)block->trace)->probe->flags & 0x800)
                probes++;
            break;
        case 2:
            if (((BlockProbes *)block->trace)->probe->valueFlags & 1)
                probes++;
            break;
        }
    }
    node->profile->probeCount = probes;
    if (probes)
        node->profile->probes = (ProbeRange *)getmem(0x14, probes * sizeof(ProbeRange));
    else
        node->profile->probes = 0;
    unsigned symbols = node->symbol->field_ae & 0x800 ? 0 : last;
    node->profile->symbolCount = symbols;
    if (symbols) {
        node->profile->symbols = (tagSYMBOL **)getmem(0x14, symbols * sizeof(tagSYMBOL *));
        node->profile->symbolUses = FbvCreate(MP_POGO, symbols);
    }
    if (probes || symbols) {
        int at = 0;
        for (tagBLOCK *block = graph->first; block; block = block->next) {
            if (symbols)
                for (ProbeLink *link = ((BlockProbes *)block->trace)->calls; link; link = link->next)
                    if (!(link->flags & 1)) {
                        unsigned site = link->probe->site;
                        if (link->callee) {
                            tagSYMBOL *callee = PogoCgMapPogoSymIdToSsr(link->callee);
                            if (callee)
                                node->profile->symbols[site - 1] = callee;
                        }
                    }
            switch (((BlockProbes *)block->trace)->kind) {
            case 0: {
                tagPROBEINFO *probe = ((BlockProbes *)block->trace)->probe;
                if (probe->flags & 0x800) {
                    node->profile->probes[at].first = probe->first;
                    node->profile->probes[at].count = probe->count;
                    at++;
                }
                break;
            }
            case 2: {
                tagPROBEINFO *probe = ((BlockProbes *)block->trace)->probe;
                if (probe->valueFlags & 1) {
                    node->profile->probes[at].first = probe->first;
                    node->profile->probes[at].count = -1;
                    at++;
                }
                break;
            }
            }
        }
    }
    node->profile->staticInstructions = instructions;
    PogoPrepTotalStaInst += instructions;
}
