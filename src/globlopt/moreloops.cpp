// Assorted loop-optimisation helpers.
#include "context.h"

// Tuple::Copy's pool argument is a tagMEMPOOL enum in the public symbol, not the int of the shared header.
enum tagMEMPOOL { MP_HEAP = 0 };

struct tagBV;
struct tagBLOCK;
struct tagSBVNEXTPOS { char pad[12]; };

class Tuple {
public:
    char pad_0[4];                              // vtable
    Tuple *next;                                // +4
    int opcode;                                 // +8
    char pad_c[0x34 - 0xc];
    Tuple *dst;                                 // +0x34
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
};

#pragma pack(push, 1)
struct tagSYM {
    char pad_0[0x20];
    unsigned field_20;                          // flags
};
#pragma pack(pop)

struct tagLOOP {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    tagBLOCK *field_10;
    tagBLOCK *header;                           // 0x14
    char pad_18[0x1c - 0x18];
    tagBLOCK *field_1c;                         // 0x1c
    char pad_20[0x3c - 0x20];
    void *field_3c;                             // 0x3c
};

unsigned char SbvTestBit(tagBV *bv, unsigned long bit);
unsigned long SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
tagSYM *SymKeyToSym(unsigned long key);
void SbvOr(tagBV *a, tagBV *b);
unsigned char LoptIsInductionVariable(Tuple *t);
char *getmem(unsigned, unsigned);

struct LoopBlock {
    char pad_0[4];
    Tuple *next;                                // +4
    char pad_8[0x1c - 8];
    Tuple *first;                               // +0x1c
    Tuple *last;                                // +0x20
    char pad_24[0x2c - 0x24];
    tagBV *syms;                                // +0x2c
};

struct InitNode {
    InitNode *next;                             // +0
    Tuple *tuple;                               // +4, the saved tuple copy
    char pad_8[0x3c - 8];
    void *field_3c;                             // +0x3c
};

struct SymExt {
    char pad_0[0x48];
    void *bits;                                 // +0x48
};

// @ 0x1015dd10 forced 0,5,1,4,2,3,6; frame align pad
void LoptSaveInitInfo(tagLOOP *loop)
{
    LoopBlock *b = (LoopBlock *)loop->field_10;
    Tuple *t = b->first->next;
    while ((char *)t != (char *)b->last) {
        if (t->opcode == 0x510) {
            if (LoptIsInductionVariable((Tuple *)t->dst)) {
                InitNode *node = (InitNode *)getmem(0xc, 8);
                node->tuple = Tuple::Copy(t, MP_HEAP);
                node->next = (InitNode *)loop->field_3c;
                loop->field_3c = node;
            }
        }
        t = t->next;
    }
}

// @ 0x1015c0a0 forced 0,1,5,6,2,3,4; frame align pad
void LoptUpdateLoopAltered(tagLOOP *loop)
{
    LoopBlock *block = (LoopBlock *)loop->field_1c;
    if (!block)
        return;
    tagSBVNEXTPOS pos;
    unsigned long key;
    for (tagBV *keys = tlsContext.tls_dd98; (key = SbvNextEx(keys, &pos)) != (unsigned long)-1; keys = 0) {
        tagSYM *sym = SymKeyToSym(key);
        if (SbvTestBit(block->syms, sym->field_20))
            SbvOr(tlsContext.tls_de14, (tagBV *)((SymExt *)sym)->bits);
    }
}
