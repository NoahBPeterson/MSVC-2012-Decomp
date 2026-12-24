// @ 0x1007b060 forced 0,2,3,4,5,6,7,8,9,10,25,11,13,17,18,20,22,23,24,26,21,19/1,12,14,15,16; shrinkwrap off; copyprop L25#1 off; reg _param$1 esi; reg t408 edi; reg _alignment$1#1 al; reg _alignment$1#2 dl; corder _f$1 < _info$1 < _sym$1
// build: ltcg
// wpatd: prepare the per-SSA memory-reference alignment table of one function.
#include "tuple.h"

struct tagMEMREFALIGNPARAMINFO;
struct tagCALLGRAPHNODE {
    char field_0[0x30];
    tagMEMREFALIGNPARAMINFO *alignments;            // 0x30
};
struct tagSYMBOL {
    char field_0[0x58];
    tagCALLGRAPHNODE *cg;                           // 0x58
};
struct tagSYM;
class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };

struct tagMOD {
    char field_0[0x398];
    unsigned char flags;                            // 0x398
};

struct tagSYM {
    unsigned field_0;                               // 0x00
    tagSYMBOL *symbol;                              // 0x04
    unsigned char storage;                          // 0x08
    unsigned char field_9, field_a, flags;           // 0x09
    tagSYM *base;                                   // 0x0c
    char field_10[0x10];
    unsigned reg;                                   // 0x20
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                                   // 0x1c
};

struct tagFLOWGRAPH {
    tagBLOCK *first;                                // 0x00
    tagBLOCK *last;                                 // 0x04
};

struct tagFUNC {
    tagSYMBOL *sym;                                 // 0x00
    int field_4;                                    // 0x04
    tagFLOWGRAPH *graph;                            // 0x08
};

struct tagMEMREFALIGNPARAMINFO {
    unsigned char param;
    unsigned char alignment;
};

extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass, FWvmSafe, PogoMasterFlag;
extern const unsigned long RegAttrib[];

struct ThreadState {                                // the file's own link puts it at 0x70
    char field_70[0x850 - 0x70];
    tagMOD *mod;                                    // 0x850
    char field_854[0xdcf4 - 0x854];
    int field_dcf4;                                 // 0xdcf4
    char field_dcf8[0x114dc - 0xdcf8];
    int ssaDefOrdinal;                              // 0x114dc
    char field_114e0[0x11564 - 0x114e0];
    unsigned char *alignments;                      // 0x11564: by SSA name
    char field_11568[0x123f4 - 0x11568];
    int field_123f4;                                // 0x123f4
};
extern __declspec(thread) ThreadState tls_70;

char *__fastcall getmem(unsigned pool, unsigned size);
extern "C" void *__cdecl memset(void *, int, unsigned);
int WpaWpaParamHasKnownMemRefAlign(unsigned param, tagSYMBOL *sym, unsigned char *index);
int WpaCodeGenParamHasKnownMemRefAlign(tagFUNC *func, tagSYMBOL *sym, unsigned char *alignment);

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

// Its body tells the link which registers it leaves alone.
__declspec(noinline) tagMEMREFALIGNPARAMINFO *WpaEntryMemRefAlignParamInfo(tagSYMBOL *sym)
{
    return sym->cg ? sym->cg->alignments : 0;
}

// Whether the leaf's kind is in the set, as the bit of the kind.
static __forceinline int KindIn(unsigned char kind, int kinds)
{
    int mask = (1 << kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

void WpaTDPrepareFuncForMemRefAlignAnalysis(tagFUNC *f)
{
    if (tls_70.field_123f4 && (tls_70.mod->flags & 1))
        return;
    tls_70.alignments = (unsigned char *)getmem(0, tls_70.ssaDefOrdinal + 1);
    _ReadWriteBarrier();            // memset below reads the pointer again
    if (tls_70.field_dcf4 && !FWvmSafe.value && PogoMasterFlag.value != 1)
        memset(tls_70.alignments, 0xff, tls_70.ssaDefOrdinal + 1);

    Tuple *entry = f->graph->first->first;
    while (entry && entry->kind != 0x17)
        entry = entry->next;
    unsigned pos = f->field_4 ? 2 : 1;
    tagSYMBOL *sym = f->sym;
    tagMEMREFALIGNPARAMINFO *info = WpaEntryMemRefAlignParamInfo(sym);
    for (Tuple *param = entry->parameters; param; param = param->next, ++pos) {
        unsigned char kind = param->kind;
        if (!KindIn(kind, 6) && !KindIn(param->kind, 0x60))
            continue;
        if (kind == 1 && param->reg && param->reg->storage == 1 && (RegAttrib[param->reg->reg] & 4))
            continue;
        unsigned id = (unsigned)param->field_14 >> 2;
        if (!id)
            continue;
        unsigned char alignment = 0;
        unsigned char known = alignment;
        unsigned char index;
        if (!NoCodeGenPass.value) {
            WpaCodeGenParamHasKnownMemRefAlign(f, param->sym->base->symbol, &known);
            alignment = known;
        } else if (WpaWpaParamHasKnownMemRefAlign(pos, sym, &index)) {
            alignment = info[index].alignment;
        }
        tls_70.alignments[id] = alignment;
    }
}
