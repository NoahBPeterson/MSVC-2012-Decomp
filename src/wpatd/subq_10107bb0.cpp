// @ 0x10107bb0 forced 0,2,3,4,5,33,73,6,7,9,10,32,11,12,13,16,30,31,17,18,19,20,22,23,24,25,26,34,35,36,37,38,41,42,43,44,46,47,49,50,51,52,72,48,53,71,54,55,56,58,59,60,61,62,64,65,66,68,69,70,39,40,27,29,14,15,57~,8,67,28/1,45,63,21; prio _def$1 first; reg _def$1#1 ebx; frame align pad; reg t739#1 ecx; reg _call$1#3 eax; reg t675 eax; reg t678 eax; reg t704 eax; corder _call$1 < tv741 < tv735 < _info$1; csplit tv686
// build: ltcg
// wpatd: what a call to a trackable function says about the memory-reference alignment of its parameters. The callee's
// list, when it has one, is lowered to what this call guarantees; else a new list is made from this call.
#include "tuple.h"

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };

struct tagMEMREFALIGNPARAMINFO {
    unsigned char param;                            // 0x00: counted from 1; 0 ends the list
    unsigned char alignment;                        // 0x01
};
struct tagCALLGRAPHNODE {
    char field_0[0x30];
    tagMEMREFALIGNPARAMINFO *alignments;            // 0x30
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;                                 // 0x20
    char field_24[0x10];
    unsigned char kind;                             // 0x34
    char field_35[6];
    unsigned attributes;                            // 0x3b
    char field_3f[0x19];
    tagCALLGRAPHNODE *entry;                        // 0x58
    char field_5c[0x4e];
    tagSYMBOL *original;                            // 0xaa
    unsigned flags_ae;                              // 0xae
};
#pragma pack(pop)
struct tagSYM {
    unsigned field_0;                               // 0x00
    tagSYMBOL *symbol;                              // 0x04
    unsigned char storage;                          // 0x08
    unsigned char field_9, field_a, flags;          // 0x09
    tagSYM *base;                                   // 0x0c
    char field_10[8];
    Tuple *def;                                     // 0x18
    int field_1c;
    unsigned reg;                                   // 0x20
};
struct tagMOD {
    char field_0[0x398];
    unsigned char flags;                            // 0x398
};
struct tagBV {
    void *head;                                     // 0x00
    unsigned char pool;                             // 0x04
};
enum tagMEMPOOL { MEMPOOL_9 = 9 };

struct ThreadState {                                // the file's own link puts it at 0xf0
    char field_f0[0x850 - 0xf0];
    tagMOD *mod;                                    // 0x850
    char field_854[0x11564 - 0x854];
    unsigned char *alignments;                      // 0x11564: by SSA name
    char field_11568[0x123f4 - 0x11568];
    int field_123f4;                                // 0x123f4
};
extern __declspec(thread) ThreadState tls_f0;

extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag, Ltcg;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103fa1b0;
extern const unsigned long RegAttrib[];

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

// The real bodies: what they leave in ecx and edx decides this caller's registers.
__declspec(noinline) int WpaEntryMightBeTrackable(tagSYMBOL *sym)
{
    if (!sym || sym->kind != 4 || !(sym->attributes & 0x8000))
        return 0;
    return !(sym->flags & 0x2400);
}
__declspec(noinline) int MscCanReorderParams(tagSYMBOL *sym)
{
    if (g_103fa1b0.value == 1 && (sym->flags_ae & 0x400))
        sym = sym->original;
    return !(sym->flags & 0x2440);
}
int MscNumActualParameters(Tuple *call);
int MscNumFormalParameters(tagSYMBOL *sym);
tagMEMREFALIGNPARAMINFO *WpaEntryMemRefAlignParamInfo(tagSYMBOL *sym);
int WpaWpaParamHasKnownMemRefAlign(unsigned param, tagSYMBOL *sym, unsigned char *index);
void WpaClearMemRefAlignParamInfo(unsigned char index, tagMEMREFALIGNPARAMINFO *info);
void WpaClearEntryMemRefAlignParamInfo(tagSYMBOL *sym);
tagBV *BvAllocPbv(tagMEMPOOL pool);
void SbvSetBit(tagBV *bv, unsigned long bit);
unsigned char SbvTestBit(tagBV *bv, unsigned long bit);
void SbvFree(tagBV *bv);
char *getmem(unsigned pool, unsigned size);

// Whether the leaf's kind is in the set, as the bit of the kind.
static __forceinline int KindIn(unsigned char kind, int kinds)
{
    return (1 << kind) & kinds;
}

// The leaf's SSA name; 0: it has none.
static __forceinline unsigned SsaName(Tuple *leaf)
{
    if (!KindIn(leaf->kind, 0x66))
        return 0;
    if (leaf->kind == 1 && leaf->reg && leaf->reg->storage == 1 && (RegAttrib[leaf->reg->reg] & 4))
        return 0;
    return (unsigned)leaf->field_14 >> 2;
}

void WpaCollectCallMemRefAlignParamInfo(Tuple *call, tagSYMBOL *sym)
{
    if (tls_f0.field_123f4 && (tls_f0.mod->flags & 1))
        return;
    if (PogoMasterFlag.value == 1 || !sym || !Ltcg.value)
        return;
    if (!WpaEntryMightBeTrackable(sym) || !MscCanReorderParams(sym))
        return;
    if (MscNumActualParameters(call) != MscNumFormalParameters(sym)) {
        WpaClearEntryMemRefAlignParamInfo(sym);
        return;
    }
    tagCALLGRAPHNODE *entry = sym->entry;
    tagMEMREFALIGNPARAMINFO *info = WpaEntryMemRefAlignParamInfo(sym);
    if (info) {
        unsigned char index = 0;
        for (Tuple *arg = call->src->next; arg; arg = arg->next) {
            if (!KindIn(arg->kind, 6))
                continue;
            Tuple *def = arg->sym->def;
            if (!def || (def->opcode != 0x50d && def->opcode != 0x524))
                continue;
            unsigned char known;
            if (def->opcode == 0x50d && WpaWpaParamHasKnownMemRefAlign(index + 1, sym, &known)) {
                unsigned name = SsaName(def->dst);
                if (name) {
                    unsigned char alignment = info[known].alignment;
                    if (alignment >= tls_f0.alignments[name])
                        alignment = tls_f0.alignments[name];
                    if (alignment)
                        info[known].alignment = alignment;
                    else
                        WpaClearMemRefAlignParamInfo(known, info);
                } else {
                    WpaClearMemRefAlignParamInfo(known, info);
                }
            }
            index++;
        }
        return;
    }
    tagBV *aligned = BvAllocPbv(MEMPOOL_9);
    aligned->pool = MEMPOOL_9;
    unsigned char count = 0;
    unsigned char pos = 0;
    for (Tuple *arg = call->src->next; arg; arg = arg->next) {
        if (!KindIn(arg->kind, 6))
            continue;
        Tuple *def = arg->sym->def;
        if (!def || (def->opcode != 0x50d && def->opcode != 0x524))
            continue;
        if (def->opcode == 0x50d) {
            unsigned name = SsaName(def->dst);
            if (name && tls_f0.alignments[name]) {
                count++;
                SbvSetBit(aligned, pos);
            }
        }
        if (++pos == 0xfe)
            break;
    }
    tagMEMREFALIGNPARAMINFO *list =
        (tagMEMREFALIGNPARAMINFO *)getmem(0x12, (count + 1) * sizeof(tagMEMREFALIGNPARAMINFO));
    entry->alignments = list;
    if (count) {
        unsigned char index = 0;
        unsigned char used = 0;
        for (Tuple *arg = call->src->next; arg; arg = arg->next) {
            if (!KindIn(arg->kind, 6))
                continue;
            Tuple *def = arg->sym->def;
            if (!def || (def->opcode != 0x50d && def->opcode != 0x524))
                continue;
            if (SbvTestBit(aligned, index)) {
                unsigned name = SsaName(def->dst);
                if (name && tls_f0.alignments[name]) {
                    list[used].param = index + 1;
                    _ReadWriteBarrier();            // the table is read again
                    list[used].alignment = tls_f0.alignments[name];
                    used++;
                }
                if (used == count)
                    break;
            }
            if (++index == 0xfe)
                break;
        }
    }
    SbvFree(aligned);
}
