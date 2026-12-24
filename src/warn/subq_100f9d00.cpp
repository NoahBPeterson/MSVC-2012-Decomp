// Warning C4700, use of an uninitialised variable: the walk over one block (warn.obj).
#include "accessors.h"

extern __declspec(thread) unsigned long tls_dcb0;    // the line for messages
extern __declspec(thread) unsigned tls_dcbc;         // the line of the current instruction
extern __declspec(thread) int tls_dce0;              // whether uninitialised uses are recorded for /RTCu
extern __declspec(thread) struct tagSYM **tls_11558; // the symbols by index

struct tagBV { void *head; };
struct tagSYMBOL;
struct tagSYM {
    char pad_0[0xa];
    unsigned char fl6;          // 0xa
    tagSYMBOL *field_c;         // 0xc: base
    struct tagSYM *equivNext;   // 0x10
    char pad_14[0x24];
    unsigned field_38;          // 0x38: index in WrnAutoSyms
};
struct tagSYMBOL {
    char pad_0[4];
    tagSYMBOL *ssr;             // 4
};
class Tuple;
struct TupleList {
    void *field_0;
    Tuple *first;               // 4
};
struct tagBLOCK {
    char pad_0[0x1c];
    TupleList *tuples;          // 0x1c
    Tuple *end;                 // 0x20
};
struct tagFUNC {
    char pad_0[0x48];
    int field_48;               // 0x48
    char pad_4c[0x9c];
    int flags2;                 // 0xe8
};
class Tuple {
public:
    void *vtable;               // 0
    Tuple *next;                // 4
    int opcode;                 // 8
    unsigned char kind;         // c
    unsigned char flags;        // d
    char pad_e[0x12];            // e..1f
    unsigned short line;        // 0x20
    unsigned short field_22;    // 0x22
    union { tagSYM *sym; unsigned char field_24b; };  // 0x24
    int field_28;               // 0x28
    int field_2c;               // 0x2c
    Tuple *src;                 // 0x30
    Tuple *dst;                 // 0x34
};

unsigned char __fastcall SbvTestBit(tagBV *, unsigned long);
void __fastcall SbvClrBit(tagBV *, unsigned long);
int __fastcall False4700(tagFUNC *, tagBLOCK *, unsigned long);
int __fastcall ApparentlyLegalUseBeforeDef(Tuple *, Tuple *);
void __fastcall RtcUninitAddSym(tagSYM *);
unsigned short *__fastcall und_namew(tagSYMBOL *, int);
void __cdecl warning(unsigned, int, ...);
int __fastcall GetWarnLevel(int);
void __fastcall SetUserWarningLevel(short, short);
void __fastcall ResetUserWarningLevel(short, short);

CHECKED_READ(field_38)
CHECKED_READ(line)
CHECKED_READ(field_24b)

// Walk a block's instructions; for each src sym still in use: when the use is not a
// false positive (False4700 / ApparentlyLegalUseBeforeDef) emit C4700 and clear the
// sym (and its chain) from both sets.
// @ 0x100f9d00 forced 0,1,4,5,9,10,11,7,8,2,3,12,13,14,15,16,23,17,18,19,20,24,26,27,28,29,30,31,32,33,34,6,25,21,22/35,36; counts entry=100000 fill; speed off; reg _b$1 edx; reg t411 esi
void __fastcall WalkBlockAndEmit4700(tagFUNC *f, tagBLOCK *b, tagBV *use, tagBV *bv, int x)
{
    int inCatch = 0;
    for (Tuple *t = b->tuples->first; t != b->end; t = t->next) {
        if (t->opcode == 0x5a3) {
            inCatch = 1;
            continue;
        }
        if (t->opcode == 0x5a4)
            inCatch = 0;
        if (inCatch > 0)
            continue;
        if (!(t->flags & 1) || Read_field_24b(t) == 0)
            continue;
        tls_dcbc = Read_line(t);
        if (Read_line(t))
            tls_dcb0 = Read_line(t) + f->field_48;
        for (Tuple *l = t->src; l; l = l->next) {
            if (l->kind != 2 && l->kind != 3)
                continue;
            if (!Read_field_38(l->sym))
                continue;
            unsigned idx = Read_field_38(l->sym);
            if (!SbvTestBit(use, idx))
                continue;
            if (False4700(f, b, idx) || ApparentlyLegalUseBeforeDef(t, l)) {
                SbvClrBit(use, idx);
                continue;
            }
            if (tls_dce0)
                RtcUninitAddSym(tls_11558[idx]);
            if ((l->sym->fl6 & 0x40) && !(f->flags2 & 0x4000)) {
                int level = GetWarnLevel(0x2bc);
                SetUserWarningLevel(0x2bc, 14);
                warning(1, 0x2bc, und_namew(tls_11558[idx]->field_c->ssr, 1));
                ResetUserWarningLevel(0x2bc, (short)level);
            } else {
                int level = (f->flags2 & 0x4000) ? 4 : 1;
                warning(level, 0x2bc, und_namew(tls_11558[idx]->field_c->ssr, 1));
            }
            for (tagSYM *m = (tagSYM *)tls_11558[idx]->field_c; m; m = m->equivNext) {
                SbvClrBit(use, m->field_38);
                SbvClrBit(bv, m->field_38);
            }
        }
        if (use->head == 0)
            return;
    }
}
