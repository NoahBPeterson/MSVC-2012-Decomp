// build: /GS
// Reload a lifetime at a transfer point. When every reaching definition
// can be recomputed, keep a copy of the defining instruction on the load.
#include <malloc.h>
#include "context.h"

struct tagBV;
struct tagSYM {
    unsigned type;
};
enum tagMEMPOOL { MP_DEFAULT = 0 };

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind, flags;
    char field_e[0xa];
    Tuple *prev;
    char field_1c[0x18];
    Tuple *dst;

    static Tuple *FindSrcSym(Tuple *, tagSYM *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *ChangeToReg(Tuple *, tagSYM *);
};

struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;
    unsigned field_4;
    unsigned start, end;
};
struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;
};
struct tagNCOLLOAD {
    tagNCOLLOAD *next;
    int field_4;
    Tuple *def;
    unsigned field_c, block, position, defPosition, flags;
};
struct tagNCOLREGION {
    char field_0[0x20];
    tagNCOLLOAD *loads;
    char field_24[0x14];
    unsigned flags;
};
struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;
    char field_8[8];
    tagNCOLTUPRGN *ranges;
    tagNCOLTUPNUMLIST *defs;
    char field_18[8];
    tagBV *reaching;
    char field_24[0x28];
    unsigned flags;
};

unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);
void NColAddLoad(tagNCOLREGION *, unsigned, unsigned, unsigned, unsigned);
int NColCanRecalc(tagNCOLLIFETIME *, unsigned);
int NColLoadCanBeRecalcd(tagNCOLLIFETIME *, tagNCOLLOAD *, unsigned);
int NColPhysregLoadInterf(tagNCOLLIFETIME *, tagNCOLLOAD *, unsigned);
int NColCheckForUncolored(unsigned, int);
unsigned NColUniqueReachingDef(tagNCOLLIFETIME *, tagNCOLLOAD *, unsigned *);
void NColAddComponentUses(tagNCOLLIFETIME *, tagNCOLLOAD *, unsigned);
int NColPointReachesPoint(unsigned, unsigned);
int NColDefReachesPoint(tagNCOLLIFETIME *, unsigned, unsigned, unsigned, unsigned);
void NColSetKillPoints(tagNCOLLIFETIME *, unsigned, unsigned);

// Reads through accessors with an assertion (docs/codegen.md, Reading fields).
static __forceinline unsigned char KindOf(Tuple *t)
{
    __assume(t != 0);
    return t->kind;
}
static __forceinline int IsInstr(Tuple *t)
{
    __assume(t != 0);
    return t->flags & 1;
}

// @ 0x100c9bc0 forced 0,1,2,3,4,5,6,7,8,9,10,11,14,15,13,16,17,18,19,20,21,22,23,25,26,27,28,29,30,31,24,32,34,33,35,12~,50,51,52,36,37,38,39,40,41,42,43,44,45/46,47,48,49,53; speed off; frame align pad; counts entry=195 fill L5#1=195/0 L7#1=0/0 L14#1=23/172 L16#1=0/172 bi@33.0=0:0:0 bi@13.0=0:0:0 L17#1=0/172 L27#1=7/188 L29#1=188/0 L29#2=0/0 L29#3=0/0 @65=188 @66=441 @67=0 @68=188 L38#1=92/96 L39#1=26/70 L46#1=1/25 L46#2=12/13 L46#3=0/13 L46#4=13/0 L53#1=5/87 L57#1=0/5 L57#2=4/1 L57#3=0/1 L57#4=1/0 @157=0 @158=1 @159=0 @160=1 L60#2=1/1 L61#1=1/0 L65#1=1/0 L75#1=14/0 L82#1=20/161 L85#1=181/624 bi@201.0=0:0:0 L87#1=131/493 L87#2=488/5 L89#1=389/99 L92#1=99/2353 bi@225.0=0:0:0 L98#1=47/441; reg _d$1#2 ecx
void NColExtraLoad(tagNCOLLIFETIME *life, tagNCOLREGION *region, unsigned point,
                   unsigned block, tagNCOLLIFETIME *srcLife)
{
    int haveKills = 0;
    unsigned flags = 0;
    Tuple *t = tlsContext.tuples[point];
    if (KindOf(t) == 0x1a) {
        while (!IsInstr(t)) {
            if (KindOf(t) == 0x19) {
                flags = 8;
                break;
            }
            t = t->prev;
            --point;
        }
    } else if (!(t->flags & 1)) {
        // The forward walk starts at this tuple, even when it is the block marker.
        while (!IsInstr(t)) {
            if (KindOf(t) == 0x19) {
                flags = 2;
                break;
            }
            t = t->next;
            ++point;
        }
    }
    NColAddLoad(region, point, 0, block, flags);
    tagNCOLLOAD *load = region->loads;
    if (!(life->flags & 8)) {
        unsigned type = (life->sym->type >> 12) & 31;
        int check = ((1u << type) & 0x1e) || type == 6 || type == 7;
        unsigned count = 0;
        for (tagNCOLTUPNUMLIST *d = life->defs; d; d = d->next)
            ++count;

        // Leave the recomputation path as soon as a definition is unsuitable.
        do {
            unsigned def;
            Tuple *instr;
            if (count == 1) {
                if (!NColCanRecalc(life, 0))
                    break;
                def = life->defs->position;
                instr = tlsContext.tuples[def];
                if (Tuple::FindSrcSym(instr, srcLife->sym) ||
                    !NColLoadCanBeRecalcd(life, load, def) ||
                    NColPhysregLoadInterf(srcLife, load, def) ||
                    NColCheckForUncolored(def, check))
                    break;
            } else {
                // Equivalent definitions can give several positions plus a zero terminator.
                unsigned *defs = (unsigned *)_alloca((count + 1) * sizeof(unsigned));
                NColUniqueReachingDef(life, load, defs);
                def = defs[0];
                if (!def)
                    break;
                instr = tlsContext.tuples[def];
                if (Tuple::FindSrcSym(instr, srcLife->sym) || !NColCanRecalc(life, def) ||
                    NColPhysregLoadInterf(srcLife, load, def) || NColCheckForUncolored(def, check))
                    break;
                bool canRecalc = true;
                for (unsigned i = 0; i < count && defs[i]; ++i)
                    if (!NColLoadCanBeRecalcd(life, load, defs[i])) {
                        canRecalc = false;
                        break;
                    }
                if (!canRecalc)
                    break;
            }

            load->flags |= 4;
            load->defPosition = def;
            region->flags |= 2;
            life->flags |= 2;
            NColAddComponentUses(life, load, def);
            load->def = Tuple::Copy(instr, MP_DEFAULT);
            if (load->def->dst->kind == 2)
                Tuple::ChangeToReg(load->def->dst, 0);
            return;
        } while (false);
    }

    tagBV *reaching = life->reaching;
    if (load->flags & 2)
        --point;
    unsigned first, last;
    for (tagNCOLTUPNUMLIST *d = life->defs; d; d = d->next) {
        unsigned def = d->position;
        if (SbvTestBit(reaching, def) || !NColPointReachesPoint(def, point))
            continue;
        if (!haveKills) {
            tagNCOLTUPRGN *range = life->ranges;
            first = tlsContext.blockOf[range->start];
            while (range->next)
                range = range->next;
            last = tlsContext.blockOf[range->end];
            NColSetKillPoints(life, first, last);
            haveKills = 1;
        }
        if (NColDefReachesPoint(life, def, point, first, last))
            SbvSetBit(reaching, def);
    }
}
