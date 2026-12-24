// Warning passes (warn.obj): walk a function's blocks and warn about uses of variables that nothing has initialised yet.
#include "accessors.h"

struct tagSBV;
struct tagBV {
    tagSBV *head;                                       // 0x00: 0 when the set is empty
    unsigned char pool;                                 // 0x04
};
enum tagMEMPOOL { POOL_WARN = 8 };

struct tagSYM {
    char field_0[0x0c];
    tagSYM *root;                                       // 0x0c: the first of the symbols that share storage
    tagSYM *next;                                       // 0x10: the next of them
    char field_14[0x24];
    unsigned long index;                                // 0x38
};

enum { TUPLE_IS_INSTR = 1 };
enum { KIND_SYM = 2, KIND_ADDR = 3 };
enum { OP_ASSIGN_ADDR = 0x50d, OP_LOAD_ADDR = 0x52b };

class Tuple {
public:
    void *vtable;
    Tuple *next;                                        // 0x04
    int opcode;                                         // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char flags;                                // 0x0d
    char field_e[0x24 - 0x0e];
    tagSYM *sym;                                        // 0x24
    char field_28[8];
    Tuple *src;                                         // 0x30
};

struct tagBLOCK {
    tagBLOCK *next;                                     // 0x00
    char field_4[0x14];
    unsigned char flags;                                // 0x18
    char field_19[3];
    Tuple *first;                                       // 0x1c
    Tuple *last;                                        // 0x20
    char field_24[0x0c];
    tagBV *used;                                        // 0x30: the symbols the block reads before it sets them
    char field_34[0x14];
    tagBV *defined;                                     // 0x48
};
struct tagFLOWGRAPH { tagBLOCK *first, *last; };
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;                                // 0x08
};

extern __declspec(thread) int tls_dce0;
extern __declspec(thread) tagSYM **tls_11558;           // the symbols by index

CHECKED_READ(opcode)

tagBV *BvAllocPbv(tagMEMPOOL);
void SbvAnd(tagBV *, tagBV *);
void SbvMinus(tagBV *, tagBV *);
unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);
void WalkBlockAndEmit4700(tagFUNC *, tagBLOCK *, tagBV *, tagBV *, int);
int WillEmitWarning(unsigned, int);
void Emit4701_or_4703(tagFUNC *, tagBV *, unsigned long);

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

static __forceinline tagSYM *SymbolAt(unsigned long index)
{
    tagSYM **syms = tls_11558;
    __assume(syms != 0);
    return syms[index];
}

// @ 0x100f9aa0 forced 0,3,30,31,32,35,36,37,38,1,2~,4,5,6,8,9,10,20,28,29,21,22,23,24,25,26,19,27,11,12,13,14,15,16,17,18~,7,33,34,39,40,41,42,44/43; conv ?WalkBlockAndEmit4700@@YIXPAUtagFUNC@@PAUtagBLOCK@@PAUtagBV@@2H@Z dead=4; reg t481 ecx
void EmitUninitWarnings(tagFUNC *func, tagBV *undefined, unsigned long count, int unused)
{
    tagBV *escaped = BvAllocPbv(POOL_WARN);
    escaped->pool = 8;
    tagBV *seen = BvAllocPbv(POOL_WARN);
    seen->pool = 8;
    for (tagBLOCK *block = func->graph->first; block; block = block->next) {
        if (!(block->flags & 1))
            continue;
        tagBV *used = block->used;
        for (Tuple *t = block->first->next; t != block->last; t = t->next) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            bool address;
            if (Read_opcode(t) == OP_ASSIGN_ADDR || Read_opcode(t) == OP_LOAD_ADDR)
                address = true;
            else
                address = false;
            for (Tuple *src = t->src; src; src = src->next) {
                if (address && KindOf(src) == KIND_ADDR) {
                    unsigned long index = src->sym->index;
                    if (index && SbvTestBit(undefined, index) && SymbolAt(index) && !SbvTestBit(seen, index)) {
                        for (tagSYM *part = SymbolAt(index)->root; part; part = part->next)
                            SbvSetBit(escaped, part->index);
                    }
                } else if (KindOf(src) == KIND_SYM) {
                    unsigned long index = src->sym->index;
                    if (index && SbvTestBit(undefined, index) && SymbolAt(index)) {
                        for (tagSYM *part = SymbolAt(index)->root; part; part = part->next)
                            SbvSetBit(seen, part->index);
                    }
                }
            }
        }
        SbvAnd(used, undefined);
        SbvMinus(used, escaped);
        SbvMinus(seen, seen);
        if (used->head) {
            SbvMinus(used, block->defined);
            if (used->head)
                WalkBlockAndEmit4700(func, block, used, undefined, unused);
        }
        if (!undefined->head)
            return;
    }
    if (undefined->head && (WillEmitWarning(4, 0x2bd) || WillEmitWarning(4, 0x2bf) || tls_dce0))
        Emit4701_or_4703(func, undefined, count);
}
