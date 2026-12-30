// Fills each block's sets of the symbols it reads, writes and takes the address of, for partial inlining.
#include "bitvector.h"
#include "accessors.h"
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    int line;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static Tuple *FindNext(Tuple *, unsigned char);
};
struct tagSYM {
    TupleType type;
    tagSYMBOL *symbol;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_a;
    unsigned char field_b;
    tagSYM *first;
    tagSYM *next;
    int field_14;
    Tuple *def;
    int field_1c;
    unsigned long number;
    int size;
    int offset;
    int field_2c;
    unsigned char align;
    unsigned char field_31[3];
    tagSYM *replacement;
};
struct tagARC;
struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    tagARC *preds;
    tagARC *succs;
    int field_10;
    int field_14;
    unsigned flags;
    Tuple *first;
    Tuple *last;
    int field_24;
    int field_28;
    tagBV *inlined;                 // 0x2c
    tagBV *upward;                  // 0x30
    tagBV *kills;                   // 0x34
    int field_38;
    tagBV *reaching;                // 0x3c
    tagBV *addressed;               // 0x40
    tagBV *escaped;                 // 0x44
    tagBV *live;                    // 0x48
    char field_4c[0x5c];
    tagBV *dominators;              // 0xa8
    char field_ac[0xc];
    unsigned long number;           // 0xb8
    char field_bc[0x14];
    __int64 frequency;              // 0xd0
};
struct tagARC {
    tagARC *next;
    tagARC *nextPred;
    tagBLOCK *from;
    tagBLOCK *to;
};
struct tagGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    tagSYMBOL *symbol;
    tagSYMBOL *hidden;
    tagGRAPH *graph;
    char field_c[0xd8];
    unsigned flags;                 // 0xe4
    unsigned flags2;                // 0xe8
};
struct tagSBVNEXTPOS {
    int field_0;
    int field_4;
    int field_8;
};
// Whether the first symbol covers all of the second.
static __forceinline bool Contains(tagSYM *sym, tagSYM *part)
{
    return sym->offset <= part->offset && sym->size + sym->offset >= part->size + part->offset;
}
// Whether the symbol lives in memory.
static __forceinline bool IsMemory(tagSYM *sym)
{
    return sym->kind == 4 || sym->kind == 3 || sym->kind == 5 || sym->kind == 6;
}
tagSYM *SSGetBESym(tagSYMBOL *symbol);
void SbvSetBit(tagBV *bv, unsigned long bit);
void SbvClrBit(tagBV *bv, unsigned long bit);
void SymPromoteTmpvar(tagSYM *sym, int flag);
void PtInlSetEnclosingSym(tagBV *bv, tagSYM *sym);
CHECKED_READ(kind)
static __forceinline unsigned char Kind(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(kind <= 0x20);
    return kind;
}
// @ 0x101809b0 forced 0,2,3,4,5,6,7,8,9,10,11,12,62,63,64,13,61,14,15,16,17,36,37,38,39,40,57,58,59,60,41,42,45,48,49,50,51,52,53,54,55,56,18,22,23,24,25,30,31,32,33,34,35,43,44,46,47,19,20,21,26,29,27,28/1
void PtInlParamsGenKill(tagFUNC *func, tagBV *enclosing)
{
    tagBLOCK *b = func->graph->first;
    Tuple *t = Tuple::FindNext(b->first, 0x17);
    tagBV *gen = b->inlined;
    if (func->hidden)
        SbvSetBit(gen, SSGetBESym(func->hidden)->number);
    for (Tuple *leaf = (Tuple *)t->field_2c; leaf; leaf = leaf->next) {
        tagSYM *sym = leaf->sym;
        for (tagSYM *part = sym->first; part; part = part->next)
            if (Contains(sym, part))
                SbvSetBit(gen, part->number);
    }
    for (b = func->graph->first; b; b = b->next) {
        tagBV *inlined = b->inlined;
        tagBV *escaped = b->escaped;
        tagBV *upward = b->upward;
        tagBV *addressed = b->addressed;
        tagBV *kills = b->kills;
        unsigned isInlined = b->flags & 1;
        unsigned isRemainder = b->flags & 2;
        for (t = b->last->prev; t != b->first; t = t->prev) {
            if (!(t->flags & 1))
                continue;
            for (Tuple *dst = t->dst; dst; dst = dst->next) {
                if (Kind(dst) != 2)
                    continue;
                tagSYM *sym = dst->sym;
                if (!IsMemory(sym))
                    continue;
                for (tagSYM *part = sym->first; part; part = part->next) {
                    if (Contains(sym, part)) {
                        if (isInlined) {
                            if (sym->kind == 3 && !sym->def)
                                SymPromoteTmpvar(sym, 0);
                            SbvSetBit(inlined, part->number);
                        }
                        if (isRemainder) {
                            SbvSetBit(kills, part->number);
                            SbvClrBit(upward, part->number);
                        }
                    }
                }
                if (isRemainder) {
                    PtInlSetEnclosingSym(enclosing, sym);
                    SbvSetBit(addressed, sym->first->number);
                }
            }
            for (Tuple *src = t->src; src; src = src->next) {
                if (!(1 << src->kind & 0xc))
                    continue;
                tagSYM *sym = src->sym;
                if (!(sym->kind == 5 || sym->kind == 4 || sym->kind == 3 || sym->kind == 6))
                    continue;
                if (src->kind == 3) {
                    sym = sym->first;
                    if (isInlined)
                        SbvSetBit(escaped, sym->number);
                }
                if (isRemainder) {
                    PtInlSetEnclosingSym(enclosing, sym);
                    SbvSetBit(addressed, sym->first->number);
                    for (tagSYM *part = sym->first; part; part = part->next)
                        if (Contains(sym, part))
                            SbvSetBit(upward, part->number);
                }
            }
        }
    }
}
