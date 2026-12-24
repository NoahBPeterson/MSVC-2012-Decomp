// build: ltcg
// C4702 unreachable code: one warning per source line of unreachable instructions.

#include "accessors.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

CHECKED_READ(line)

struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

struct tagSYM {
    TupleType type;                                 // +0
    tagSYMBOL *symbol;                              // +4
    unsigned char kind;                             // +8
    char field_9[3];
    tagSYM *root, *next;                             // +0xc, +0x10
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
    unsigned short line;
    unsigned short field_22;
    union { int field_24; tagSYM *sym; };
    union { int field_28; tagSYM *reg; };
    union { int field_2c; tagSYM *indirectSym; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    union { int field_3c; Tuple *condSetterList; Tuple *inlineList; };
    int field_40;
    int field_44;
    unsigned short intrinNum;
    unsigned short field_4a;

    unsigned char get_kind();
    static unsigned char __fastcall QuerySideEffectHelper(Tuple *t, unsigned char a);
};

struct tagBLOCK {
    tagBLOCK *next, *prev;
    void *incoming, *outgoing;
    char field_10[8];
    unsigned flags;
    Tuple *marker, *last;
};

struct tagFLOWGRAPH { tagBLOCK *first, *last; };

struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    tagFLOWGRAPH *graph;
    char field_c[0x3c];
    unsigned long lineBase;                         // 0x48
    char field_4c[0x98];
    unsigned flags_e4;                              // 0xe4
};

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    unsigned __int64 bits;
    tagSBV *next;
};
#pragma pack(pop)

struct tagBV {
    union {
        unsigned __int64 *words;
        tagSBV *head;
        tagBV *nextFree;
    };
    int pool : 8;
    unsigned bitCount : 24;
};

enum tagMEMPOOL : int;

struct InlinedFrame {
    InlinedFrame *outer;
    int field_4;
    unsigned long line;
};
struct tagLINERANGE {
    char field_0[0x1c];
    InlinedFrame *frame;
};

tagBV *BvAllocPbv(tagMEMPOOL pool);
tagSBV *SbvAlloc(tagBV *bv);
unsigned char SbvTestAndSetBit(tagBV *bv, unsigned long bit);
tagLINERANGE *LinVirtualToLineRange(unsigned long line);
unsigned long TupGetFlatLineNumber(Tuple *t);
void __cdecl warning(unsigned, int, ...);

// The thread's block, defined here so that the linked file has the original's offsets.
struct ThreadBlock {
    char field_0[0xdcb0];
    unsigned long absoluteLine;
    char field_dcb4[8];
    unsigned relativeLine;
};
__declspec(thread) ThreadBlock tls_0;
extern const unsigned __int64 BIT_masks[];

__declspec(noinline) unsigned char Tuple::get_kind() { return kind; }

// SbvSetBit, inlined as the original does; the refill stays a call.
static __forceinline tagSBV *GetOrAddNode(tagBV *bv, unsigned long first)
{
    tagSBV **link = &bv->head;
    tagSBV *node;
    while ((node = *link) != 0) {
        if (node->firstBit < first) {
            link = &node->next;
            continue;
        }
        if (node->firstBit == first)
            return node;
        break;
    }
    node = SbvAlloc(bv);
    node->firstBit = first;
    node->next = *link;
    *link = node;
    return node;
}

static __forceinline void SetBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = GetOrAddNode(bv, bit & ~63UL);
    unsigned __int64 mask = BIT_masks[bit & 63];
    node->bits |= mask;
}

static __forceinline unsigned kindMask(Tuple *t, unsigned mask)
{
    unsigned bits = (1u << t->kind) & mask;
    if (!bits)
        return 0;
    return bits;
}

// Finds the first instruction after t with a line, in front of the matching 0x5a4.
static __forceinline Tuple *NextWithLine(Tuple *t)
{
    do {
        t = t->next;
        if (t->opcode == 0x5a4)
            return 0;
    } while (!Read_line(t));
    return t;
}

// The line outside of all inlined functions.
static __forceinline unsigned long FlatLine(Tuple *t)
{
    unsigned long line = Read_line(t);
    tagLINERANGE *range = LinVirtualToLineRange(line);
    if (!range)
        return 0;
    for (InlinedFrame *f = range->frame; f; f = f->outer)
        line = f->line;
    return line;
}

// Whether the function has inline assembly with an instruction of its own.
static __forceinline bool HasAsm(tagFUNC *func)
{
    for (Tuple *p = func->graph->first->marker; p; p = p->next) {
        if (p->kind != 0x15 || p->opcode != 0x555)
            continue;
        for (Tuple *q = p->condSetterList; q; q = q->next)
            if (kindMask(q, 0xa0000))
                return true;
    }
    return false;
}

// Whether t stands in a filter: between 0x573 and 0x575.
static __forceinline int InFilter(tagFUNC *func, Tuple *t)
{
    int inFilter = 0;
    for (Tuple *p = func->graph->first->marker; p; p = p->next) {
        switch (p->opcode) {
        case 0x573:
            inFilter = 1;
            break;
        case 0x575:
            inFilter = 0;
            break;
        }
        if (p == t)
            break;
    }
    return inFilter;
}

// Whether t uses or sets a symbol of the program; the callee of a call does not count.
static __forceinline int NamesSymbol(Tuple *t)
{
    int named = 0, pass = 0;
    for (Tuple *l = t->src;; l = l->next) {
        if (!l) {
            if (pass++)
                break;
            l = t->dst;
            if (!l)
                break;
        }
        if (t->get_kind() == 0xe && l == t->src)
            continue;
        if (kindMask(l, 0x1e) && l->sym->root->symbol) {
            named = 1;
            break;
        }
    }
    return named;
}

// @ 0x100f8690 forced 0,1,2,6,7,8,9,10,15,16,17,50,51,3,4,5,63,64,65,66,67,69,18,19,20,21,22,23,56,57,58,59,61,62,12,70,71,72,13,14,52,53,54,55,60,11,24,25,26,27,42,28,29,30,31,32,33,34,45,46,41,35,43,44,49,36,47,48,37,38,39,40,68/73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,91,92; counts entry=1000 v@1=1:100 @101=1000 @102=0 @117=1000 @118=0 fill; speed off; reg _t$1 edi; slot _reachable$1 -8; slot _tryLine$1 -12; slot _func$1 -16; slot _inRegion$1 -20; order 18 3 < 2
void __fastcall WrnUnreachable(tagFUNC *func)
{
    int asmChecked, inRegion = 0;
    tagBV *seen = BvAllocPbv((tagMEMPOOL)8);
    seen->pool = 8;
    asmChecked = 0;
    for (tagBLOCK *b = func->graph->first; b; b = b->next) {
        unsigned reachable = b->flags & 1;
        unsigned long tryLine = 0;
        for (Tuple *t = b->marker->next; t != b->last; t = t->next) {
            switch (t->opcode) {
            case 0x5a3:
                tryLine = 0;
                if (reachable) {
                    Tuple *u = NextWithLine(t);
                    if (u)
                        tryLine = FlatLine(u);
                }
                break;
            case 0x5a4:
                if (tryLine)
                    SetBit(seen, tryLine);
                break;
            case 0x5a7:
                if (!reachable)
                    inRegion = 1;
                break;
            case 0x5a8:
                if (!reachable)
                    inRegion = 0;
                break;
            }
            if (reachable || inRegion == 1)
                continue;
            if (!(t->flags & 1) || t->opcode == 0x52b || kindMask(t, 0xa0000))
                continue;
            if (t->kind == 0x14 || t->opcode == 0x50d || t->opcode == 0x524)
                continue;
            tls_0.relativeLine = Read_line(t);
            _ReadWriteBarrier();                    // reads the line again
            if (Read_line(t))
                tls_0.absoluteLine = Read_line(t) + func->lineBase;
            if ((func->flags_e4 & 0x40) && !asmChecked) {
                if (HasAsm(func))
                    return;
                asmChecked = 1;
            }
            if ((func->flags_e4 & 0x4000000) && InFilter(func, t))
                break;
            int named = NamesSymbol(t);
            unsigned long line = TupGetFlatLineNumber(t);
            if ((named || Tuple::QuerySideEffectHelper(t, 1)) && line && !SbvTestAndSetBit(seen, line)) {
                warning(4, 0x2be);
                break;
            }
        }
    }
}
