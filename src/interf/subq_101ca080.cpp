// Compute reach and alias information for a function's tuples.
#include "tuple.h"

struct tagSYM {
    char pad_0[0xa];
    unsigned char flags;
    char pad_b[0xd];
    void *field_18;
};
struct tagPAS;
struct DEFINFO {
    char pad_0[4];
    tagPAS *pas;
    char pad_8[0x10];
};
struct SCOPESTACK {
    int field_0;
    tagSYM *sym;
};
struct RemovedTuple {
    RemovedTuple *next;
    Tuple *tuple;
};
struct tagBV {
    void *head;
    signed char pool;
};
struct tagBLOCKLIST;
struct tagSETJMPLIST;
struct tagCALLGRAPHNODE;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
struct tagFUNCINTERF;

enum tagMEMPOOL { PERMANENT = 0, INTERF = 8, TEMP = 9 };

struct tagINTR_INFO {
    unsigned __int64 flags;
    char pad_8[16];
};
extern const tagINTR_INFO Intrin_attrs[];
extern const tagINTR_INFO g_102e767c[];
extern unsigned g_103f3874;

struct CurrentSymbol {
    char pad_0[0xb2];
    RemovedTuple *prior;
};

struct InterferenceState {
    char pad_0[0xdd00];
    int field_dd00;                        // 0xdd00
    char pad_dd04[0x20];
    CurrentSymbol *current;                // 0xdd24
    char pad_dd28[0xe98];
    int built;                             // 0xebc0
    char pad_ebc4[0x8];
    int summarized;                        // 0xebcc
    char pad_ebd0[0x10];
    int field_ebe0;                        // 0xebe0
    char pad_ebe4[0x14];
    tagBV *field_ebf8;                     // 0xebf8
    tagBV *field_ebfc;                     // 0xebfc
    tagBV *field_ec00;                     // 0xec00
    tagBV *modeTwo;                        // 0xec04
    tagBV *modeOne;                        // 0xec08
    char pad_ec0c[0x1c];
    DEFINFO *definitions;                  // 0xec28
    unsigned firstIndirect;                // 0xec2c
    char pad_ec30[0xc];
    unsigned field_ec3c;                   // 0xec3c
    unsigned field_ec40;                   // 0xec40
    char pad_ec44[0x4];
    unsigned pasCount;                     // 0xec48
    unsigned lastAddressPas;               // 0xec4c
    unsigned symCount;                     // 0xec50
    char pad_ec54[0x4];
    unsigned field_ec58;                   // 0xec58
    unsigned field_ec5c;                   // 0xec5c
    unsigned reaches;                      // 0xec60
    unsigned defCount;                     // 0xec64
    unsigned field_ec68;                   // 0xec68
    unsigned field_ec6c;                   // 0xec6c
    int mergeAliases;                      // 0xec70
    int field_ec74;                        // 0xec74
    char *field_ec78;                      // 0xec78
    char pad_ec7c[0x4];
    RemovedTuple *removals;                // 0xec80
    tagBV *field_ec84;                     // 0xec84
    tagBV *field_ec88;                     // 0xec88
    tagBV *field_ec8c;                     // 0xec8c
    unsigned field_ec90;                   // 0xec90
    tagBV *field_ec94;                     // 0xec94
    tagBV *field_ec98;                     // 0xec98
    char pad_ec9c[0x8];
    unsigned field_eca4;                   // 0xeca4
    unsigned field_eca8;                   // 0xeca8
    unsigned field_ecac;                   // 0xecac
    unsigned field_ecb0;                   // 0xecb0
    char pad_ecb4[0x20];
    int field_ecd4;                        // 0xecd4
    char pad_ecd8[0x8];
    int field_ece0;                        // 0xece0
    char pad_ece4[0x8];
    int field_ecec;                        // 0xecec
    tagBV *field_ecf0;                     // 0xecf0
    char pad_ecf4[0x4];
    tagBV *field_ecf8;                     // 0xecf8
    tagBV *field_ecfc;                     // 0xecfc
    char pad_ed00[0x2834];
    struct SymTable *syms;                 // 0x11534
};

extern __declspec(thread) InterferenceState tls_0;

extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;

struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;
};
struct tagFUNC {
    struct tagSYMBOL *sym;
    char pad_4[4];
    struct tagBLOCK **blocks;
    char pad_c[0xd8];
    unsigned flags;
};

struct BottomUpInformation {
    void set_ipSafeGlobalNotKilled(bool);
    void set_ipSafeGlobalNotRefd(bool);
    void set_ipNoUnknownKills(bool);
    void set_ipNoUnknownRefs(bool);
    void set_ipNoGlobalStateMods(bool);
    void set_ipNoGlobalStateRefs(bool);
};
struct FunctionInfo {
    char pad_0[0x50];
    struct BottomUpInformation bottomUp;
};
struct tagSYMBOL {
    char pad_0[0x58];
    struct FunctionInfo *info;
};

struct SymTable {
    char pad_0[0x10];
    struct SymChunk *head;
};
struct SymChunk {
    SymChunk *next;
    tagSYM *end;
    char pad_8[4];
    tagSYM symbols[1];
};

char *__fastcall getmem(unsigned, unsigned);
void __fastcall freemem(tagMEMPOOL);
void __fastcall SbvSetBit(tagBV *, unsigned long);
void __fastcall SbvFree(tagBV *);
void __fastcall SbvMinus(tagBV *, tagBV *);
void __fastcall SbvOr(tagBV *, tagBV *);
tagBV *__fastcall SbvCreateFrom(tagBV *);
tagBV *__fastcall SymReachingDefs(tagSYM *);
unsigned __fastcall GetUserVarsAux(tagBLOCK *, tagBV **, tagBV **, tagBV **, unsigned);
unsigned __fastcall IndirPas(Tuple *, unsigned, unsigned);
void __fastcall AdjustAsmInfoForCall(tagBLOCK *);
void __fastcall ProcessOprGoingGlobal(Tuple *, tagBV *);
unsigned __fastcall SSGetPASIndex(tagSYMBOL *);
unsigned __fastcall IndirPasAux(tagSYM *, unsigned, unsigned, tagBV *);
Tuple *__fastcall AppendSrc(Tuple *, Tuple *);
Tuple *__fastcall AppendDst(Tuple *, Tuple *);
void __fastcall AppendDstSymSet(Tuple *, unsigned);
void __fastcall AppendSrcSymSet(Tuple *, unsigned);
void __fastcall ItfBuildCallInterf(tagBLOCK *, ...);
int __fastcall WpaTupIsRestrictCall(tagBLOCK *);
void __fastcall SetWorstPasForTrackingDef(tagBLOCK *, unsigned, unsigned);
void __fastcall ItfSimulateAssignEffect(Tuple *, Tuple *, SCOPESTACK *, unsigned, tagBV *);

// @ 0x101ca080 open
unsigned __fastcall ComputeReachesAndAliases(tagFUNC *func, tagBLOCK *block, unsigned count)
{
    InterferenceState *st = &tls_0;
    char *arr = (char *)getmem(8, count * 8);
    arr[0] = 7;
    *(unsigned *)(arr + 4) = st->field_ec40;
    SbvSetBit(st->modeOne, 8);
    SbvSetBit(st->modeTwo, 9);
    st->field_ec90 = 10;

    if (!block)
        return 0;

    // Process the block's tuple list.
    Tuple *t = block->first;
    unsigned word20 = *(unsigned short *)((char *)t + 0x20);
    *(unsigned *)((char *)st + 0xdcbc) = word20;
    if (word20) {
        unsigned *p = (unsigned *)((char *)st + 0xdccc);
        unsigned *q = (unsigned *)((char *)*p + 0x48);
        *(unsigned *)((char *)st + 0xdcb0) = *p + *q;
    }

    while (t) {
        unsigned op = t->opcode;
        if (*(unsigned char *)((char *)t + 0xd) & 1) {
            if (op == 0x510) {
                Tuple *src = t->src;
                if (src && src->kind == 2) {
                    // kind 2 handling for opcode 0x510
                }
            }

            // Intrin_attrs flag checks on the tuple's intrinsic number.
            unsigned short intrinNum = *(unsigned short *)((char *)t + 0x48);
            unsigned flags = *(unsigned *)&Intrin_attrs[intrinNum];

            if (flags & 0x10000) {
                Tuple *src = t->src;
                if (src && src->kind == 1) {
                    tagSYM *sym = src->sym;
                    unsigned pas = IndirPasAux(sym, 0, st->field_ec40, 0);
                    Tuple *ts = (Tuple *)getmem(0x28, 0);
                    ts->kind = 0xb;
                    ts->opcode = 0x50c;
                    *(void **)ts = (void *)0x10000000; // vtable placeholder
                    ts->field_10 = g_103f3874;
                    ts->field_24 = pas;
                    if (st->field_ec00)
                        SbvSetBit(st->field_ec00, pas);
                    if (st->field_ebf8)
                        SbvSetBit(st->field_ebf8, pas);
                    AppendSrc(t, ts);
                }
            }
            if (flags & 0x20000) {
                Tuple *src = t->src;
                if (src && src->kind == 1) {
                    tagSYM *sym = src->sym;
                    unsigned pas = IndirPasAux(sym, 0, st->field_ec40, 0);
                    Tuple *ts = (Tuple *)getmem(0x28, 0);
                    ts->kind = 0xb;
                    ts->opcode = 0x50c;
                    *(void **)ts = (void *)0x10000000;
                    ts->field_10 = g_103f3874;
                    ts->field_24 = pas;
                    if (st->field_ec00)
                        SbvSetBit(st->field_ec00, pas);
                    if (st->field_ebf8)
                        SbvSetBit(st->field_ebf8, pas);
                    AppendDst(t, ts);
                }
            }
            if (flags & 0x1000) {
                Tuple *src = t->src;
                if (src && src->kind == 1) {
                    tagSYM *sym = src->sym;
                    unsigned pas = IndirPasAux(sym, 0, st->field_ec40, 0);
                    Tuple *ts = (Tuple *)getmem(0x28, 0);
                    ts->kind = 0xb;
                    ts->opcode = 0x50c;
                    *(void **)ts = (void *)0x10000000;
                    ts->field_10 = g_103f3874;
                    ts->field_24 = pas;
                    if (st->field_ec00)
                        SbvSetBit(st->field_ec00, pas);
                    AppendDst(t, ts);
                }
            }
            if (flags & 0x100) {
                Tuple *src = t->src;
                if (src && src->kind == 1) {
                    tagSYM *sym = src->sym;
                    unsigned pas = IndirPasAux(sym, 0, st->field_ec40, 0);
                    Tuple *ts = (Tuple *)getmem(0x28, 0);
                    ts->kind = 0xb;
                    ts->opcode = 0x50c;
                    *(void **)ts = (void *)0x10000000;
                    ts->field_10 = g_103f3874;
                    ts->field_24 = pas;
                    if (st->field_ec00)
                        SbvSetBit(st->field_ec00, pas);
                    if (st->field_ebf8)
                        SbvSetBit(st->field_ebf8, pas);
                    AppendSrc(t, ts);
                }
            }
            if (flags & 0x400) {
                Tuple *src = t->src;
                if (src && src->kind == 1) {
                    tagSYM *sym = src->sym;
                    unsigned pas = IndirPasAux(sym, 0, st->field_ec40, 0);
                    Tuple *ts = (Tuple *)getmem(0x28, 0);
                    ts->kind = 0xb;
                    ts->opcode = 0x50c;
                    *(void **)ts = (void *)0x10000000;
                    ts->field_10 = g_103f3874;
                    ts->field_24 = pas;
                    if (st->field_ec00)
                        SbvSetBit(st->field_ec00, pas);
                    if (st->field_ebf8)
                        SbvSetBit(st->field_ebf8, pas);
                    AppendSrc(t, ts);
                }
            }
            if (flags & 0x200) {
                Tuple *src = t->src;
                if (src && src->kind == 1) {
                    tagSYM *sym = src->sym;
                    unsigned pas = IndirPasAux(sym, 0, st->field_ec40, 0);
                    Tuple *ts = (Tuple *)getmem(0x28, 0);
                    ts->kind = 0xb;
                    ts->opcode = 0x50c;
                    *(void **)ts = (void *)0x10000000;
                    ts->field_10 = g_103f3874;
                    ts->field_24 = pas;
                    if (st->field_ec00)
                        SbvSetBit(st->field_ec00, pas);
                    AppendDst(t, ts);
                }
            }
            if (flags & 0x20000000) {
                Tuple *src = t->src;
                if (src && src->kind == 1) {
                    tagSYM *sym = src->sym;
                    unsigned pas = IndirPasAux(sym, 0, st->field_ec40, 0);
                    Tuple *ts = (Tuple *)getmem(0x28, 0);
                    ts->kind = 0xb;
                    ts->opcode = 0x50c;
                    *(void **)ts = (void *)0x10000000;
                    ts->field_10 = g_103f3874;
                    ts->field_24 = pas;
                    if (st->field_ec00)
                        SbvSetBit(st->field_ec00, pas);
                    if (st->field_ebf8)
                        SbvSetBit(st->field_ebf8, pas);
                    AppendSrc(t, ts);
                }
            }
            if (flags & 0x2000) {
                Tuple *src = t->src;
                if (src && src->kind == 1) {
                    tagSYM *sym = src->sym;
                    unsigned pas = IndirPasAux(sym, 0, st->field_ec40, 0);
                    Tuple *ts = (Tuple *)getmem(0x28, 0);
                    ts->kind = 0xb;
                    ts->opcode = 0x50c;
                    *(void **)ts = (void *)0x10000000;
                    ts->field_10 = g_103f3874;
                    ts->field_24 = pas;
                    if (st->field_ec00)
                        SbvSetBit(st->field_ec00, pas);
                    AppendDst(t, ts);
                }
            }
            if (flags & 0x800) {
                Tuple *src = t->src;
                if (src && src->kind == 1) {
                    tagSYM *sym = src->sym;
                    unsigned pas = IndirPasAux(sym, 0, st->field_ec40, 0);
                    Tuple *ts = (Tuple *)getmem(0x28, 0);
                    ts->kind = 0xb;
                    ts->opcode = 0x50c;
                    *(void **)ts = (void *)0x10000000;
                    ts->field_10 = g_103f3874;
                    ts->field_24 = pas;
                    if (st->field_ec00)
                        SbvSetBit(st->field_ec00, pas);
                    AppendSrc(t, ts);
                }
            }
            if (flags & 0x4000) {
                Tuple *src = t->src;
                if (src && src->kind == 1) {
                    tagSYM *sym = src->sym;
                    unsigned pas = IndirPasAux(sym, 0, st->field_ec40, 0);
                    Tuple *ts = (Tuple *)getmem(0x28, 0);
                    ts->kind = 0xb;
                    ts->opcode = 0x50c;
                    *(void **)ts = (void *)0x10000000;
                    ts->field_10 = g_103f3874;
                    ts->field_24 = pas;
                    if (st->field_ec00)
                        SbvSetBit(st->field_ec00, pas);
                    AppendDst(t, ts);
                }
            }
            if (flags & 0x8000) {
                Tuple *src = t->src;
                if (src && src->kind == 1) {
                    tagSYM *sym = src->sym;
                    unsigned pas = IndirPasAux(sym, 0, st->field_ec40, 0);
                    Tuple *ts = (Tuple *)getmem(0x28, 0);
                    ts->kind = 0xb;
                    ts->opcode = 0x50c;
                    *(void **)ts = (void *)0x10000000;
                    ts->field_10 = g_103f3874;
                    ts->field_24 = pas;
                    if (st->field_ec00)
                        SbvSetBit(st->field_ec00, pas);
                    AppendSrc(t, ts);
                }
            }
        }
        t = t->next;
    }

    return st->field_ec90;
}
