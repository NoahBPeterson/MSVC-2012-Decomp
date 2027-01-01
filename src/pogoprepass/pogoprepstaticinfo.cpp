// Counts the instructions and probes of a function and lists the functions it calls and the ranges of its probes.
#include "fesymbol.h"
struct tagBLOCK;
struct tagBV;
struct tagCALLGRAPHNODE;
struct tagFLOWGRAPH;
#pragma pack(push, 1)
struct PgdInfo {
    __int64 count;                  // 0x00
    int hasBody;
    int field_c[3];
    unsigned symbolCount;           // 0x18
    tagBV *symbolUses;
    int field_20[3];
    int probeCount;                 // 0x2c
    struct ProbeRange *probes;
    unsigned short simpleCount;     // 0x34
    unsigned short valueCount;
    tagSYMBOL **symbols;            // 0x38
    int field_3c[7];
    tagFLOWGRAPH *graph;            // 0x58
    unsigned staticInstructions;    // 0x5c
    __int64 dynamicInstructions;    // 0x60
    unsigned index;                 // 0x68
};
struct tagCALLGRAPHNODE {
    int field_0;
    tagSYMBOL *symbol;
    char field_8[0x96];
    PgdInfo *pgd;                   // 0x9e
    char field_a2[0x5a];
    unsigned flags;                 // 0xfc
};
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
struct tagBLOCK {
    tagBLOCK *next;
    int field_4[8];
    BlockProbes *probes;            // 0x24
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
        instructions += block->probes->instructions;
        for (ProbeLink *link = block->probes->calls; link; link = link->next)
            if (link->probe->site != ~0u && link->probe->site > last)
                last = link->probe->site;
        switch (block->probes->kind) {
        case 0:
            if (block->probes->probe->flags & 0x800)
                probes++;
            break;
        case 2:
            if (block->probes->probe->valueFlags & 1)
                probes++;
            break;
        }
    }
    node->pgd->probeCount = probes;
    if (probes)
        node->pgd->probes = (ProbeRange *)getmem(0x14, probes * sizeof(ProbeRange));
    else
        node->pgd->probes = 0;
    unsigned symbols = node->symbol->field_ae & 0x800 ? 0 : last;
    node->pgd->symbolCount = symbols;
    if (symbols) {
        node->pgd->symbols = (tagSYMBOL **)getmem(0x14, symbols * sizeof(tagSYMBOL *));
        node->pgd->symbolUses = FbvCreate(MP_POGO, symbols);
    }
    if (probes || symbols) {
        int at = 0;
        for (tagBLOCK *block = graph->first; block; block = block->next) {
            if (symbols)
                for (ProbeLink *link = block->probes->calls; link; link = link->next)
                    if (!(link->flags & 1)) {
                        unsigned site = link->probe->site;
                        if (link->callee) {
                            tagSYMBOL *callee = PogoCgMapPogoSymIdToSsr(link->callee);
                            if (callee)
                                node->pgd->symbols[site - 1] = callee;
                        }
                    }
            switch (block->probes->kind) {
            case 0: {
                tagPROBEINFO *probe = block->probes->probe;
                if (probe->flags & 0x800) {
                    node->pgd->probes[at].first = probe->first;
                    node->pgd->probes[at].count = probe->count;
                    at++;
                }
                break;
            }
            case 2: {
                tagPROBEINFO *probe = block->probes->probe;
                if (probe->valueFlags & 1) {
                    node->pgd->probes[at].first = probe->first;
                    node->pgd->probes[at].count = -1;
                    at++;
                }
                break;
            }
            }
        }
    }
    node->pgd->staticInstructions = instructions;
    PogoPrepTotalStaInst += instructions;
}
