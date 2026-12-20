// Value number of a leaf operand in the common-subexpression table.
#include "fleet/tuple_s045.h"

extern __declspec(thread) int tls_index;
extern __declspec(thread) struct CseEntry *tls_ecb4;   // the value table, 16 bytes an entry
extern __declspec(thread) unsigned tls_ecc4;           // entries used

struct CseEntry {
    unsigned char kind;
    char pad_1[3];
    tagSYM *sym;
    char pad_8[8];
};

// The symbol as this code reads it: its value number sits at 0x38.
struct ValSym {
    char pad_0[0x38];
    unsigned valnum;
};

// The leaf as this code reads it: the symbol at 0x24, the base leaf at 0x30.
struct LeafOp {
    char pad_0[0xc];
    unsigned char kind;
    char pad_d[0x17];
    ValSym *sym;
    char pad_28[8];
    Tuple *base;
};

unsigned __fastcall ItfCSEGetNextValNum();
void __fastcall ItfCSEAddSymValued(tagSYM *sym);
unsigned __fastcall ItfCSEGetConstVal(Tuple *leaf);
unsigned __fastcall ItfCSEGetIndirVal(unsigned a, Tuple *t);
unsigned __fastcall ItfCSEGetDataAddrVal(tagSYM *sym);
unsigned __fastcall ItfCSEGetCodeAddrVal(tagSYMBOL *sym);

// The list of symbols that have a value number (see ItfCSEAddSymValued).
struct ItfSymNode {
    ItfSymNode *next;
    tagSYM *sym;
};
extern __declspec(thread) ItfSymNode *tls_ecb8;     // head of the list
extern __declspec(thread) ItfSymNode *tls_ecbc;     // first node ever added
extern __declspec(thread) ItfSymNode *tls_ecc0;     // free nodes
char *__fastcall getmem(unsigned kind, unsigned size);

// @ 0x100a6090 open 77% frame: and esp,-8 alignment and push ecx padding come from the whole-program link; layout: cold blocks (getmem, xor esi) and exit block placement follow the profile
unsigned __fastcall ItfCSEGetLeafVal(Tuple *leaf)
{
    LeafOp *op = (LeafOp *)leaf;
    unsigned v;
    switch (op->kind) {
    case 2: {
        // The numbering and the list insert are written out here; the other symbol case below calls them.
        ValSym *sym = op->sym;
        v = sym->valnum;
        if (!v) {
            if (tls_ecc4 < 0xff)
                v = tls_ecc4++;
            else
                v = 0;
            if (v) {
                sym->valnum = v;
                ItfSymNode *node = tls_ecc0;
                if (node)
                    tls_ecc0 = node->next;
                else
                    node = (ItfSymNode *)getmem(8, 8);
                if (!tls_ecbc)
                    tls_ecbc = node;
                node->sym = (tagSYM *)sym;
                node->next = tls_ecb8;
                tls_ecb8 = node;
                tls_ecb4[v].kind = 2;
                tls_ecb4[v].sym = (tagSYM *)sym;
            }
        }
        break;
    }
    case 1: {
        ValSym *sym = op->sym;
        v = sym->valnum;
        if (!v) {
            v = ItfCSEGetNextValNum();
            if (v) {
                sym->valnum = v;
                ItfCSEAddSymValued((tagSYM *)sym);
                tls_ecb4[v].kind = 2;
                tls_ecb4[v].sym = (tagSYM *)sym;
            }
        }
        break;
    }
    case 7:
    case 8:
        v = ItfCSEGetConstVal(leaf);
        break;
    case 5:
    case 6:
        v = 0;
        if (op->base) {
            v = ItfCSEGetLeafVal(op->base);
            if (v)
                v = ItfCSEGetIndirVal(v, leaf);
        }
        break;
    case 3:
        v = ItfCSEGetDataAddrVal((tagSYM *)op->sym);
        break;
    case 4:
        v = ItfCSEGetCodeAddrVal((tagSYMBOL *)op->sym);
        break;
    default:
        return 0;
    }
    return v;
}
