// MdmFlagUnsafeForStackPackParams (mdmisc.obj): the parameters a function may not pack into the stack for a call.
// The list of them hangs at +0x2c of the first tuple of kind 0x17; it is turned into a chain (each symbol at +0x34
// of the symbol of a leaf pointing at the one before), every symbol of class 5 that an instruction reads in a block
// of the set at +0x9c is taken out of the chain, and those left get bit 2 at +0xa.
#include "block.h"
#include "tuple.h"

struct tagBV;
unsigned char __fastcall FbvTestBit(tagBV *bv, unsigned long bit);

struct FuncSym {
    unsigned char field_0[0x20];
    unsigned char field_20;        // 0x20: bits 2 to 4
};

struct Symbol {
    unsigned char field_0[8];
    unsigned char field_8;         // 0x08: the symbol's class
    unsigned char field_9;
    unsigned char field_a;         // 0x0a: bit 2 is set here
    unsigned char pad_b[0x34 - 0xb];
    Symbol *field_34;              // 0x34: the next parameter of the chain
};

struct tagSYM {
    unsigned char pad_0[0xc];
    Symbol *field_c;               // 0x0c
};


struct BlockSet {
    unsigned char pad_0[0x9c];
    tagBV *bits;                   // 0x9c
};

struct Blocks {
    tagBLOCK *first;               // 0x00
    BlockSet *set;                 // 0x04
};

struct tagFUNC {
    FuncSym *field_0;              // 0x00
    unsigned char pad_4[4];
    Blocks *blocks;                // 0x08
};

// The walk that sets the bit is a do loop entered without a test: with a test it is there, and the end of the walk
// of the blocks does not jump into it. The chain is never empty when a symbol is taken out of its head: the
// function returns then.
// @ 0x10072750 forced 0,1,3,4,5,6,27,7,26,8,24,25,9,10,11,12,23,13,22,14,15,16,17,18,19,21,29,30,31,2,20,28~; reg _t$1 ecx
void __fastcall MdmFlagUnsafeForStackPackParams(tagFUNC *func)
{
    if (func->field_0->field_20 & 0x1c)
        return;
    Tuple *t = func->blocks->first->first;
    while (t->kind != 0x17)
        t = t->next;
    Tuple *params = t->parameters;
    Symbol *head = 0;
    if (!params)
        return;
    do {
        Symbol *sym = params->sym->field_c;
        sym->field_34 = head;
        params = params->next;
        head = sym;
    } while (params);
    tagBV *bits = func->blocks->set->bits;
    for (tagBLOCK *b = func->blocks->first; b; b = b->next) {
        if (FbvTestBit(bits, b->number_u)) {
            for (Tuple *i = b->first; i != b->last; i = i->next) {
                if (!(i->flags & TUPLE_IS_INSTR) || i->opcode == 0x50d || i->opcode == 0x524)
                    continue;
                for (Tuple *leaf = i->src; leaf; leaf = leaf->next) {
                    if (leaf->kind != 2)             // a symbol leaf
                        continue;
                    Symbol *sym = leaf->sym->field_c;
                    if (sym->field_8 != 5)
                        continue;
                    Symbol *prev = 0;
                    Symbol *p = head;
                    do {
                        if (p == sym) {
                            if (prev)
                                prev->field_34 = sym->field_34;
                            else if (!(head = head->field_34))
                                return;
                            break;
                        }
                        prev = p;
                        p = p->field_34;
                    } while (p);
                }
            }
        }
    }
    do {
        head->field_a |= 4;
        head = head->field_34;
    } while (head);
}
