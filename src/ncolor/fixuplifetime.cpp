// build: /GS
// Decide which reloads can recompute their operands. After the decision,
// clone the selected definitions and find stores for any remaining loads.
#include <malloc.h>
#include "accessors.h"
CHECKED_READ(flags)
CHECKED_READ(kind)
CHECKED_READ(loads)
CHECKED_READ(next)
CHECKED_READ(regions)
CHECKED_READ(sym)

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled {
public:
    T value;
    __forceinline operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

enum tagMEMPOOL { MP_0 = 0, MP_8 = 8 };
struct tagBV {
    void *head;
    signed char pool;
};
tagBV *BvAllocPbv(tagMEMPOOL);

struct tagSYM {
    unsigned type;
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    char pad_d[0x1b];
    tagSYM *reg;
    int field_2c;
    Tuple *src;
    Tuple *dst;

    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *ChangeToReg(Tuple *, tagSYM *);
};

struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;
};
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;
    tagNCOLTUPRGN *prev;
    unsigned start;
    unsigned end;
};
struct tagNCOLLOAD {
    tagNCOLLOAD *next;
    int field_4;
    Tuple *def;
    int field_c;
    unsigned block;
    unsigned position;
    unsigned defPosition;
    unsigned flags;
};
struct tagNCOLREGION {
    tagNCOLREGION *next;
    char pad_4[0x1c];
    tagNCOLLOAD *loads;
    char pad_24[0x14];
    unsigned flags;
};
struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;
    tagNCOLREGION *regions;
    int field_c;
    tagNCOLTUPRGN *ranges;
    tagNCOLTUPNUMLIST *defs;
    char pad_18[8];
    tagBV *stores;
    char pad_24[0x28];
    unsigned flags;
};
enum { AT_START = 1, BEFORE = 2, RECALC = 4 };

struct FixupThread {
    char pad_0[0xdcf4];
    int optimize;
    char pad_dcf8[0xf654 - 0xdcf8];
    Tuple **tuples;
};
extern __declspec(thread) FixupThread tls_0;

int NColCanRecalc(tagNCOLLIFETIME *, unsigned);
int NColRecalcUsesExtraReg(tagNCOLLIFETIME *, unsigned);
int NColLoadCanBeRecalcd(tagNCOLLIFETIME *, tagNCOLLOAD *, unsigned);
int NColCheckForUncolored(unsigned, int);
unsigned NColUniqueReachingDef(tagNCOLLIFETIME *, tagNCOLLOAD *, unsigned *);
void NColAddComponentUses(tagNCOLLIFETIME *, tagNCOLLOAD *, unsigned);
void NColDetermineStores(tagNCOLLIFETIME *);

// @ 0x10069ad0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,45,46,47,48,55,56,57,58,49,50,51,44,52,14,15,16,20,21,22,17,18,19,23,26,24,25,27,28,29,30,31,32,33,34,40,41,42,43,53,54,65,66,71,35,36,37,38,39,63,64,62,61,59,60,67,68,69,70,73,74,76,72~,75/77; speed off; frame align pad; counts entry=10000000 fill L5#1=673181/9326819 L9#2=46154/643919 L11#1=46154/625681 L14#1=92/46062 L14#2=92/45970 L14#3=92/45878 L14#4=92/45786 L20#1=43571/2215 L24#1=6278/39508 L26#1=25847/13661 @239=92 @240=46062 L84#1=97324/70206 @237=46062 @238=51262 L102#1=11887/34175 L85#1=49776/20430 L92#1=20430/20802 L93#1=20430/372 L95#1=20430/0 @143=13 @144=6265 @151=3685 @152=7739 L48#1=16/7739 L51#2=8/4046 L51#3=8/4038 L55#1=4026/1830 L57#1=1830/2196 @149=7739 @150=16 L26#2=27/13634 @103=27 @104=13607 L28#1=26479/20595 L75#1=7370/12529 L75#2=11792/737 L75#3=736/1 L29#1=368/20227 L29#2=18388/1839 L20#2=1329/886 L53#1=4/1826 bi@225.0=0:0:0 bi@229.0=0:0:0
void NColCalcFixupCodeForLifetime(tagNCOLLIFETIME *life)
{
    tagBV *stores = BvAllocPbv(MP_8);
    stores->pool = MP_8;
    life->stores = stores;
    if (Read_flags(life) & 0x20)
        return;
    tagNCOLREGION *region = life->regions;
    tagNCOLREGION *first = life->regions;
    while (first && !Read_loads(first))
        first = Read_next(first);
    if (!first)
        return;

    if (tls_0.optimize && !FWvmSafe && !(Read_flags(life) & 8) && life->defs) {
        int recalc = 0;
        int reload = 0;
        int uncolored = 0;
        unsigned type = (Read_sym(life)->type >> 12) & 31;
        int integer;
        if (((1u << type) & 0x1e) || type == 6 || type == 7)
            integer = 1;
        else
            integer = 0;
        if (!life->defs->next) {
            unsigned def = life->defs->position;
            if (NColCanRecalc(life, def) && !NColRecalcUsesExtraReg(life, def)) {
                for (tagNCOLREGION *region = Read_regions(life); region; region = Read_next(region)) {
                    for (tagNCOLLOAD *l = region->loads; l; l = l->next) {
                        if ((Read_flags(region) & 8) || !NColLoadCanBeRecalcd(life, l, def)) {
                            reload = 1;
                        } else {
                            l->flags |= RECALC;
                            l->defPosition = def;
                            recalc = 1;
                        }
                    }
                }
                uncolored = NColCheckForUncolored(def, integer);
            }
        } else {
            int count = 0;
            for (tagNCOLTUPNUMLIST *d = life->defs; d; d = Read_next(d))
                ++count;
            unsigned *defs = (unsigned *)_alloca((count + 1) * sizeof(unsigned));
            for (; region; region = region->next) {
                for (tagNCOLLOAD *l = Read_loads(region); l; l = l->next) {
                    int all = 0;                    // every definition that reaches the load can be repeated there
                    if (!(region->flags & 8)) {
                        NColUniqueReachingDef(life, l, defs);
                        unsigned def = defs[0];
                        if (def && NColCanRecalc(life, def) && !NColRecalcUsesExtraReg(life, def)) {
                            all = 1;
                            for (int i = 0; i < count; ++i) {
                                unsigned pos = defs[i];
                                if (!pos)
                                    break;
                                if (!NColLoadCanBeRecalcd(life, l, pos)) {
                                    all = 0;
                                    break;
                                }
                                uncolored |= NColCheckForUncolored(pos, integer);
                            }
                        }
                    }
                    if (all) {
                        l->flags |= RECALC;
                        l->defPosition = defs[0];
                        recalc = 1;
                    } else {
                        reload = 1;
                    }
                }
            }
        }
        if (recalc && reload && uncolored) {
            for (tagNCOLREGION *owner = Read_regions(life); owner; owner = Read_next(owner))
                for (tagNCOLLOAD *undone = owner->loads; undone; undone = undone->next)
                    undone->flags &= ~RECALC;
        }
    }

    int needStores = 0;
    for (tagNCOLREGION *reloaded = life->regions; reloaded; reloaded = Read_next(reloaded)) {
        for (tagNCOLLOAD *load = reloaded->loads; load; load = load->next) {
            if (load->flags & RECALC) {
                reloaded->flags |= 2;
                life->flags |= 2;
                unsigned source = load->defPosition;
                NColAddComponentUses(life, load, source);
                Tuple *t = Tuple::Copy(tls_0.tuples[source], MP_0);
                load->def = t;
                for (Tuple *src = t->src; src; src = src->next)
                    if (Read_kind(src) == 1 && src->reg)
                        src->reg = 0;
                if (t->dst->kind == 2)
                    Tuple::ChangeToReg(t->dst, 0);
            } else {
                needStores = 1;
            }
        }
    }
    if (needStores)
        NColDetermineStores(life);
}
