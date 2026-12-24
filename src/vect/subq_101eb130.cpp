// build: ltcg
// @ 0x101eb130 exact
// Outlining of the symbols of a parallel array before the loop is split.
#include "pool.h"
#include <list>

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

struct tagSYM {
    char pad_0[0x20];
    unsigned long field_20;
    char pad_24[0x1c];
    tagSYM *field_40;
};

struct tagBV {
    void *nodes;
};

struct tagSBVNEXTPOS {
    void *node;
    unsigned long field_4;
    unsigned long field_8;
};

struct VectInfo;

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    union { int field_24; tagSYM *sym; };
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    int field_38;
    union { int field_3c; VectInfo *vectInfo; };

    static Tuple *MakeSymSimple(tagSYM *sym);
};

// The vectoriser record behind Tuple::field_3c.
struct VectInfo {
    Tuple *lowerBound;                          // +0
    Tuple *upperBound;                          // +4
    char field_8[0x18];
    Tuple *iv;                                  // +0x20
};

// A record of the PAR symbol list kept on the function (tagFUNC::field_28).
// Only the fields this function writes are named.
struct ParList {
    unsigned short field_0;                     // +0
    char pad_2[6];
    ParList *field_8;                           // +8
    ParList *field_c;                          // +0xc
    char pad_10[8];
};

struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    void *incoming;
    void *outgoing;
    char field_10[12];
    Tuple *marker;                              // +0x1c
};

struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};

struct tagFUNC {
    void *symbol;                               // +0
    int field_4;
    tagFLOWGRAPH *graph;                        // +8
    char pad_c[0x10];
    void *symbols;                              // +0x1c
    char pad_20[8];
    ParList *field_28;                          // +0x28
};

// The thread's set of PAR symbols lives at offset 0xf5dc in its block. This file's own link puts the struct at 0xa0.
struct ParTls {
    char pad_a0[0xf5dc - 0xa0];
    tagBV *parSyms;                             // 0xf5dc
};
extern __declspec(thread) ParTls tls_a0;

tagSYM *__fastcall sub_101e8070(TupleType type);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
void __fastcall SbvClrBit(tagBV *bv, unsigned long bit);
unsigned long __fastcall SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
tagSYM *__fastcall SymKeyToSym(unsigned long key);
void __fastcall PAR_ReplaceSyms(tagFUNC *func, tagBV *bv);
void __fastcall VNF_RemoveAllDoLoops(tagFUNC *func);

// The bounds are written through reference accessors: the original takes the
// address of the bound before it calls MakeSymSimple.
inline Tuple *&Lower(Tuple *t) { return t->vectInfo->lowerBound; }
inline Tuple *&Upper(Tuple *t) { return t->vectInfo->upperBound; }

__declspec(noinline) void __fastcall Vectorize_PAR_OutlineBeforeSplitSym(
    tagFUNC *func, tagSYM **ppSym1, tagSYM **ppSym2,
    std::list<tagSYM *, UTCPoolAllocator<33, tagSYM *> > &list)
{
    ParList *head = (ParList *)getmem(0, sizeof(ParList));
    ParList *tail = (ParList *)getmem(0, sizeof(ParList));
    head->field_c = tail;
    head->field_0 = 0;
    tail->field_8 = head;
    tail->field_0 = 1;
    func->field_28 = head;

    Tuple *t = func->graph->first->marker->next->next->next;
    *ppSym1 = sub_101e8070(t->vectInfo->lowerBound->type);
    *ppSym2 = sub_101e8070(t->vectInfo->upperBound->type);
    Lower(t) = Tuple::MakeSymSimple(*ppSym1);
    Upper(t) = Tuple::MakeSymSimple(*ppSym2);
    tagSYM *ivSym = t->vectInfo->iv->sym;
    VNF_RemoveAllDoLoops(func);

    SbvSetBit(tls_a0.parSyms, ivSym->field_20);
    PAR_ReplaceSyms(func, tls_a0.parSyms);
    tagSBVNEXTPOS pos;
    for (unsigned long key = SbvNextEx(tls_a0.parSyms, &pos);
         key != (unsigned long)-1;
         key = SbvNextEx(0, &pos)) {
        tagSYM *sym = SymKeyToSym(key)->field_40;
        list.push_back(sym);
    }
    SbvClrBit(tls_a0.parSyms, ivSym->field_20);
}

void __fastcall UseSyms(tagSYM *lower, tagSYM *upper);

// Stands for the caller, which is not known here. That it passes the addresses of two locals of its own tells the
// link that the stores through ppSym1 and ppSym2 hit nothing else, and lets it schedule loads ahead of them.
void __fastcall OutlineBeforeSplitCaller(tagFUNC *func, std::list<tagSYM *, UTCPoolAllocator<33, tagSYM *> > &list)
{
    tagSYM *lower, *upper;
    Vectorize_PAR_OutlineBeforeSplitSym(func, &lower, &upper, list);
    UseSyms(lower, upper);
}
