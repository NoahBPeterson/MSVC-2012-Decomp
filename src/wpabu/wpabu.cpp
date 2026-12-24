// Whole-program alias analysis: intrinsic recognition, cookie inits and restrict dependencies.
#include "accessors.h"

CHECKED_READ(word_48)

class Tuple {
public:
    void *vtable;
    Tuple *next;                    // 0x4
    unsigned long opcode;           // 0x8
    unsigned char kind;             // 0xc
    unsigned char flags;            // 0xd
    unsigned char pad_24[0x24 - 0xe];
    void *field_24;                 // 0x24
    int field_28;
    void *field_2c;                 // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    unsigned char pad_48[0x48 - 0x38];
    unsigned short word_48;
};

extern int NoCodeGenPass;

class ValidateNoWorkerWrite {};

template <class T, class V>
class AccessControlled {
public:
    T value;
};

extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
struct tagSYMBOL;
void __fastcall PogoInlineUndoPartialInlinee(tagSYMBOL *);

#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;
    void *field_4;
    unsigned char pad_8[4];
    tagCALLGRAPHNODE *field_c;
    unsigned char pad_14[0xb2 - 0x10];
    unsigned char flags_b2;
    unsigned char pad_fc[0xfc - 0xb3];
    unsigned long flags_fc;
};
#pragma pack(pop)
void __fastcall WpaBUSetCallerInitsCookie(tagCALLGRAPHNODE *);

#pragma pack(push, 1)
struct SymForCg {
    unsigned char pad_3b[0x3b];
    unsigned int field_3b;
};
#pragma pack(pop)
int __fastcall MscCorManagedMemAccessIntrin(unsigned short);
int __fastcall WpaBUTupUsedInRestrictSafeContextOnly(Tuple *, int, int, int);

enum WPA_PHASE { WPAP_BEGIN, WPAP_TWO = 2 };

struct tagSYMBOL {
    unsigned char pad_20[0x20];
    unsigned long flags_20;         // 0x20
};

struct tagSYM {
    unsigned char pad_4[4];
    tagSYMBOL *symbol;              // 0x4
    unsigned char pad_9[1];
    unsigned char flags_9;          // 0x9
    unsigned char pad_c[2];
    tagSYM *root;                   // 0xc
    tagSYM *next_root;              // 0x10
};

void __fastcall WpaSetSymNoRestrict(tagSYM *sym, WPA_PHASE phase);

// Takes restrict away from a symbol an assembly instruction touches and marks its root chain as taken by asm.
static __forceinline void MakeSymAsmConserv(tagSYM *sym, WPA_PHASE phase)
{
    if (sym && sym->root->symbol) {
        if (phase != WPAP_TWO)
            sym->root->symbol->flags_20 |= 0x2000;
        WpaSetSymNoRestrict(sym, phase);
        for (tagSYM *r = sym->root; r; r = r->next_root)
            r->flags_9 |= 4;
    }
}

// @ 0x101ecf00 forced conv ?WpaSetSymNoRestrict@@YIXPAUtagSYM@@W4WPA_PHASE@@@Z dead=1; reg t375 ecx
// Marks every symbol an assembly instruction reads or writes as not restrict and its root chain as taken by asm.
void __fastcall WpaBUMakeAsmConserv(Tuple *t, WPA_PHASE phase)
{
    for (; t; t = t->next) {
        if (!(t->flags & 1))
            continue;
        for (Tuple *e = t->src; e; e = e->next) {
            tagSYM *sym = 0;
            switch (e->kind) {
            case 2:
                break;
            case 3:
                sym = (tagSYM *)e->field_24;
                break;
            case 5:
                sym = (tagSYM *)e->field_2c;
                break;
            default:
                continue;
            }
            MakeSymAsmConserv(sym, phase);
        }
        for (Tuple *e = t->dst; e; e = e->next) {
            tagSYM *sym;
            switch (e->kind) {
            case 2:
                sym = (tagSYM *)e->field_24;
                break;
            case 6:
                sym = (tagSYM *)e->field_2c;
                break;
            default:
                continue;
            }
            MakeSymAsmConserv(sym, phase);
        }
    }
}

// @ 0x101ecce0 open
// other: 535-byte restrict-parameter collector; needs the full call/restrict graph and SBV machinery.
void __fastcall WpaBUCollectRestrictParams(Tuple *t) {}

// @ 0x101ecfe0 exact
void __fastcall WpaBUSetCallerInitsCookie(tagCALLGRAPHNODE *node)
{
    node->flags_b2 |= 0x80;
    tagCALLGRAPHNODE *caller = node->field_c;
    while (caller) {
        tagCALLGRAPHNODE *callee = caller->field_c;
        if (callee && !(callee->flags_b2 & 0x80)) {
            SymForCg *sym = (SymForCg *)callee->field_4;
            if (sym->field_3b & 0x8000) {
                if (callee->flags_fc & 0x200) {
                    if (callee->flags_fc & 0x100) {
                        callee->flags_fc &= ~0x100;
                        if (PogoMasterFlag.value == 2)
                            PogoInlineUndoPartialInlinee((tagSYMBOL *)sym);
                    }
                } else {
                    WpaBUSetCallerInitsCookie(callee);
                }
            }
        }
        caller = caller->next;
    }
}
