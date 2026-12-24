// Symbol bookkeeping and hash-table initialisation.
#include "tuple.h"

struct tagSYM;
struct tagFUNC {
    char pad[8];
    void *field_8;
};
struct MFLeaf {
    int field_0;
    MFLeaf *next;                // 4
    int field_8;
    unsigned char kind;          // 0xc
    char pad[0x24 - 0xd];
    int field_24;
};
struct MFSym {
    int field_0;
    MFSym *next;                 // 4
    int field_8;
    unsigned char kind;          // 0xc
    unsigned char flags;         // 0xd
    char pad1[0x2c - 0xe];
    int field_2c;
    MFLeaf *list30;              // 0x30
    MFLeaf *list34;              // 0x34
};
struct MFB { char pad[0x1c]; MFSym *syms; };
struct MFA { MFB *b; };

// The mask in a local, returned by value, keeps the full-width `and eax, 0x60` of the original (docs/codegen.md);
// the expression in place lets the compiler narrow the test.
static __forceinline int memRefKindMask(unsigned kind)
{
    int mask = (1u << kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x101852b0 forced 0,1,2,3,7,4,6,8,12,13,14,15,16,9,11,5,10
void __fastcall HshMarkFreeSyms(tagFUNC *func)
{
    MFSym *sym = ((MFA *)func->field_8)->b->syms;
    if (sym) {
        do {
            if (sym->flags & 1) {
                for (MFLeaf *leaf = sym->list30; leaf; leaf = leaf->next)
                    if (memRefKindMask(leaf->kind))
                        leaf->field_24 = 0;
                for (MFLeaf *leaf = sym->list34; leaf; leaf = leaf->next)
                    if (memRefKindMask(leaf->kind))
                        leaf->field_24 = 0;
                sym->field_2c = 0;
            }
            sym = sym->next;
        } while (sym);
    }
}

// One expression of the value table; its bucket is a singly linked list.
struct HashNode {
    HashNode *next;
    unsigned opcode;             // 4
    char pad_8[8];
    struct HashSym *sym;         // 0x10
};
// A use of a symbol: on the symbol's list and on the list of the instruction it stands in.
struct SymUse {
    SymUse *next;                // the instruction's next use
    SymUse *nextOfSym;           // 4
    int field_8;
    Tuple *instr;                // 0xc
};
struct HashSym {
    char pad_0[0x1c];
    Tuple *definition;           // 0x1c
    char pad_20[0x20];
    SymUse *uses;                // 0x40
};
struct HashState {
    char pad_0[0xe0e8];
    HashNode *buckets[101];
};
extern __declspec(thread) HashState tls_8;

// The bucket's address is worked out for each use, not once in front of the loop.
static __forceinline HashState *State()
{
    HashState *state = &tls_8;
    __assume(state != 0);
    return state;
}

// Drop the pseudo expressions of induction variables (opcodes 0x539 to 0x53c) from the value table, together with
// their symbols' definition and uses.
// @ 0x1015c000 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14; speed off; counts entry=10000000 fill @15=460639064 @16=549360936 L6#1=967173717/256327633 @13=549360936 @14=674140414 L2#1=10000000/1000000000 L6#2=5022502/251305131 L22#1=2520252/8316832 L18#1=5814582/3510351; ftail L13#1 off; prio sym$1 8
void __fastcall HshRemoveInductionVariables()
{
    for (unsigned i = 0; i < 101; ++i) {
        HashNode *node = State()->buckets[i];
        HashNode **link = &State()->buckets[i];
        for (; node; node = node->next) {
            if (node->opcode < 0x539 || node->opcode > 0x53c) {
                link = &node->next;
                continue;
            }
            *link = node->next;
            HashSym *sym = node->sym;
            SymUse *use = sym->uses;
            sym->definition = 0;
            if (use) {
                do {
                    sym->uses = use->nextOfSym;
                    SymUse **place = (SymUse **)&use->instr->field_3c;
                    for (SymUse *other = *place; other != use; other = *place)
                        place = &other->next;
                    *place = use->next;
                    use = sym->uses;
                } while (use);
            }
        }
    }
}
