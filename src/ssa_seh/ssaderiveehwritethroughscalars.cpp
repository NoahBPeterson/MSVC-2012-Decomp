// Finds the variables that exception handlers read and marks their definitions as written to memory.
#include "context.h"
struct tagSYM;
struct tagBLOCK;
struct tagREGION;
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
    union { tagREGION *region; int field_1c; };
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
};
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    union { tagSYMLINK *owner; tagSYM *first; };
    tagSYM *next;
    int field_14;
    Tuple *def;
    int field_1c;
    int number;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    int field_38;
    Tuple *last;
};
struct tagBV;
struct tagREGIONLIST {
    tagREGION *region;
    tagREGIONLIST *next;
};
struct tagREGION {
    int field_0;
    int kind;
    Tuple *field_8;
    tagREGIONLIST *regions;
    tagREGION *parent;
    unsigned char flags;
    char field_15[0x5c - 0x15];
    tagBV *writeThrough;
};
struct tagGRAPH;
struct tagPAS {
    tagPAS *next;
    tagSYM *sym;
};
struct tagBLOCK {
    tagBLOCK *next;
    char field_4[0x18];
    Tuple *first;
    Tuple *last;
};
struct tagFUNC {
    char field_0[8];
    tagBLOCK **blocks;
};
void GrInitUnvisited2(tagGRAPH *);
void SsaDeriveWriteThroughScalarsTD(tagFUNC *);
unsigned char SbvTestBit(tagBV *, unsigned long);
tagPAS *ItfGetPas(unsigned);
void ItfRemoveSymFromPasIndex(unsigned, tagSYM *);
static __forceinline bool IsLocal(tagSYM *sym)
{
    if (sym->owner->field_10)
        return false;
    unsigned char kind = sym->kind;
    return (kind == 3 || kind == 4 || kind == 5 || kind == 6) && (!(sym->field_9 & 2) || !(sym->field_a & 0x80));
}
static __forceinline Tuple *First(Tuple *t)
{
    Tuple *leaf = t->dst;
    __assume(leaf != (Tuple *)1);
    return leaf;
}
// @ 0x101e4fc0 forced frame align pad; reg _through$1 ecx
void SsaDeriveEHWriteThroughScalars(tagFUNC *func)
{
    GrInitUnvisited2((tagGRAPH *)func->blocks);
    SsaDeriveWriteThroughScalarsTD(func);
    for (tagBLOCK *block = *func->blocks; block; block = block->next) {
        for (Tuple *t = block->first->next; t != block->last; t = t->next) {
            if (!(t->flags & 1))
                continue;
            Tuple *dst = t->dst;
            if (!dst)
                continue;
            tagREGION *region = t->region;
            if (!region)
                continue;
            tagBV *through = region->writeThrough;
            if (t->kind == 0x14) {
                for (Tuple *leaf = First(t); leaf; leaf = leaf->next) {
                    Tuple *dst = leaf;
                    if (dst->kind != 0xb)
                        continue;
                    unsigned index = (unsigned)dst->sym;
                    CContext *state = &tlsContext;
                    __assume(state != 0);
                    if (!SbvTestBit(state->tls_ecf0, index))
                        continue;
                    tagPAS *pas = ItfGetPas(index);
                    tagPAS *outer = 0;
                    while (pas) {
                        tagSYM *sym = pas->sym;
                        if (sym->kind == 0xc) {
                            outer = pas;
                            pas = (tagPAS *)sym->field_38;
                            if (!pas) {
                                pas = outer->next;
                                continue;
                            }
                            sym = pas->sym;
                        }
                        if (IsLocal(sym) && (!through || !SbvTestBit(through, sym->number)))
                            ItfRemoveSymFromPasIndex(index, sym);
                        pas = pas->next;
                        if (!pas && outer) {
                            pas = outer->next;
                            outer = 0;
                        }
                    }
                }
            } else if (dst->kind == 2) {
                tagSYM *sym = dst->sym;
                if (through && SbvTestBit(through, sym->number))
                    dst->field_1c |= 0x2000;
            }
        }
    }
}
