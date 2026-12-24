// Save and restore locations of callee-saved registers around blocks (shrink-wrapping). From misc.obj.

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
class Tuple;
struct tagARC;
struct tagSHRINKLOC;
struct tagBV;

struct tagBLOCK {
    tagBLOCK *next;             // 0x00
    tagBLOCK *prev;             // 0x04
    tagARC *preds;              // 0x08
    tagARC *succs;              // 0x0c
    char field_10[0x14];
    unsigned long spIn;         // 0x24  the registers the block needs on entry
    char field_28[0x90];
    unsigned long number;       // 0xb8
};

struct tagARC {
    tagARC *next;               // 0x00
    tagARC *nextPred;           // 0x04
    tagBLOCK *source;           // 0x08
    tagBLOCK *target;           // 0x0c
};

struct tagGRAPH {
    tagBLOCK *first;            // 0x00
    tagBLOCK *last;             // 0x04
};

struct tagFUNC {
    char field_0[8];
    tagGRAPH *graph;            // 0x08
};

struct tagREGSYM {
    char field_0[0x2c];
    int field_2c;               // 0x2c
    char field_30[0x34];
};

enum SWLOC_ENUM { SWLOC_0 };

extern __declspec(thread) tagREGSYM *tls_113f4;         // the registers
extern const unsigned long RegAttrib[];

unsigned char __fastcall FbvTestBit(tagBV *bv, unsigned long bit);
void __fastcall MscAddSWLocToList(tagSHRINKLOC **list, int reg, tagBLOCK *block, tagARC *arc, SWLOC_ENUM kind,
                                  tagBV *excluded);
Tuple *__fastcall MscSWRestoreAtEndOfBlock(unsigned long reg, tagBLOCK *block);

// The register's bit in tagBLOCK::spIn. With the if statement c2 computes the offset again at each use, as the original
// does; the result of ?: would be shared.
static __forceinline unsigned long BitOf(int reg)
{
    int hi;
    if (reg <= 16)
        hi = 0;
    else
        hi = 16;
    return 1u << (tls_113f4[reg].field_2c + hi);
}

// The registers go from 1 to 16 and from 0x90 to 0x9f.
static __forceinline int NextReg(int reg)
{
    return reg == 16 ? 0x90 : reg + 1;
}

// Where each register has to be saved and restored: a block that needs it, with a predecessor (successor) that does not.
// @ 0x100b5d80 forced 0,1,2,3,4,5,6,7,8,9,11,12,13,14,15,16,17,18,19,20,21,22,23,25,26,32,33,27,28,29,30,31,10,24,36,37,38,39,40,41,42,43,59,45,57,58,54,34,35,44,46,47,48,49,50,51,55,60,53,52,56/61,62,63,64,65,66; counts entry=1000 @1=1000 @2=10000 @5=500 @6=9500 @9=9500 @10=13000 @17=10000 @18=320000 @21=200000 @22=120000 @29=190000 @30=10000 @37=8500 @38=1500 @45=500 @46=1000 @53=500 @54=1500 @61=700 @62=800 @65=10 @66=690 @69=300 @70=390 @77=150 @78=160 @89=1000 @90=9000 @93=9000 @94=13000 @97=990 @98=10 @105=5 @106=5 @113=9995 @114=319840 @117=200000 @118=119840 @125=190000 @126=10000 @133=8500 @134=1500 @141=500 @142=1000 @145=995 @146=5 @149=2 @150=3 @157=300 @158=697 @165=800 @166=1500 @173=700 @174=800 @177=695 @178=5 @181=2 @182=3 @185=1 @186=696 @189=396 @190=300 @197=100 @198=200 @205=240 @206=257 fill; shrinkwrap off; swap 16; conv ?MscAddSWLocToList@@YIXPAPAUtagSHRINKLOC@@HPAUtagBLOCK@@PAUtagARC@@W4SWLOC_ENUM@@PAUtagBV@@@Z dead=1,4
void __fastcall MscSWSaveRestoreLoc(tagFUNC *f, tagSHRINKLOC **saves, tagSHRINKLOC **restores, tagBV *exits)
{
    for (tagBLOCK *b = f->graph->first; b; b = b->next) {
        unsigned long any = 0;
        unsigned long all;
        tagARC *e = b->preds;
        if (e) {
            all = ~0u;
            for (; e; e = e->nextPred) {
                any |= e->source->spIn;
                all &= e->source->spIn;
            }
        } else {
            all = 0;
        }
        for (int reg = 1; reg <= 0x9f; reg = NextReg(reg)) {
            if ((RegAttrib[reg] & 3) != 1)
                continue;
            if ((b->spIn & BitOf(reg)) && !(all & BitOf(reg))) {
                if (!(any & BitOf(reg))) {
                    MscAddSWLocToList(&saves[reg], reg, b, 0, SWLOC_0, 0);
                } else {
                    for (tagARC *e = b->preds; e; e = e->nextPred) {
                        tagBLOCK *from = e->source;
                        if (from->spIn & BitOf(reg))
                            continue;
                        if (from->succs && !from->succs->next)
                            MscAddSWLocToList(&saves[reg], reg, from, 0, SWLOC_0, 0);
                        else if (from->number == e->target->number - 1)
                            MscAddSWLocToList(&saves[reg], reg, from, e, SWLOC_0, 0);
                        else
                            MscAddSWLocToList(&saves[reg], reg, 0, e, SWLOC_0, 0);
                    }
                }
            }
        }

        unsigned long anyOut = 0;
        unsigned long allOut;
        e = b->succs;
        if (e) {
            allOut = ~0u;
            for (; e; e = e->next) {
                anyOut |= e->target->spIn;
                allOut &= e->target->spIn;
            }
        } else if (exits && FbvTestBit(exits, b->number)) {
            continue;
        } else {
            allOut = 0;
        }
        for (int reg = 1; reg <= 0x9f; reg = NextReg(reg)) {
            if ((RegAttrib[reg] & 3) != 1)
                continue;
            if ((b->spIn & BitOf(reg)) && !(allOut & BitOf(reg))) {
                if (!(anyOut & BitOf(reg))) {
                    if (!b->succs && b != f->graph->last)
                        continue;
                    if (MscSWRestoreAtEndOfBlock(reg, b)) {
                        MscAddSWLocToList(&restores[reg], reg, b, 0, SWLOC_0, exits);
                        continue;
                    }
                }
                for (tagARC *e = b->succs; e; e = e->next) {
                    tagBLOCK *to = e->target;
                    if (to->spIn & BitOf(reg))
                        continue;
                    if (!to->succs && to != f->graph->last)
                        continue;
                    if (to->preds && !to->preds->nextPred && MscSWRestoreAtEndOfBlock(reg, to))
                        MscAddSWLocToList(&restores[reg], reg, e->target, 0, SWLOC_0, exits);
                    else if (e->source->number == e->target->number - 1)
                        MscAddSWLocToList(&restores[reg], reg, e->source, e, SWLOC_0, exits);
                    else
                        MscAddSWLocToList(&restores[reg], reg, 0, e, SWLOC_0, exits);
                }
            }
        }
    }
}
