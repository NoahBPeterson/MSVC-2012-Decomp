// PGO inlining: mark the parameters that can be substituted directly (pogoinline.obj).
// Self-contained: the shared pogoinline header's Tuple has no FindNext, and the original calls Tuple::FindNext.

struct tagSYMBOL;
struct tagSYM;
class Tuple {
public:
    static Tuple *__fastcall FindNext(Tuple *t, unsigned char kind);
};

// Local views of what this function walks; offsets read off c2.dll.
#pragma pack(push, 1)
struct tagBV {
    int words;                                      // +0
    unsigned *bits;                                 // +4 (low byte: the pool)
};
struct tagBLOCK {
    tagBLOCK *next0;                                // +0
    char pad4[0x18];
    Tuple *marker;                                  // +0x1c: head of the block's instruction list
    char pad20[0x88];
    tagBV *succ_bv;                                 // +0xa8
    char padac[0xc];
    int field_b8;                                   // +0xb8
};
struct tagFLOWGRAPH {
    tagBLOCK *first;                                // +0
    tagBLOCK *field_4;                              // +4
};
struct tagFUNC {
    char pad0[4];
    tagSYMBOL *sym;                                 // +4
    tagFLOWGRAPH *graph;                            // +8
};
struct tagPOGODATASET {
    char pad0[0x48];
    tagBV *field_48;                                // +0x48
};
struct PogoTypeBits {
    char pad0[0x3b];
    int field_3b;                                   // +0x3b: low 5 bits are the base type
};
struct PogoTypeLink {
    char pad0[4];
    PogoTypeBits *bits;                             // +4
};
struct PogoOperand {
    char pad0[0xc];
    PogoTypeLink *link;                             // +0xc
};
struct PogoParamNode {
    char pad0[4];
    PogoParamNode *next;                            // +4
    char pad8[0x1c];
    volatile PogoOperand *operand;                  // +0x24: volatile, the original reads link again for each compare
};
struct PogoLabelTuple {
    char pad0[0x2c];
    PogoParamNode *params;                          // +0x2c
};
#pragma pack(pop)

enum tagMEMPOOL { MEMPOOL_9 = 9, MEMPOOL_20 = 0x14 };

unsigned char __fastcall FbvAnyCommon(tagBV *a, tagBV *b);
tagSYM *__fastcall SSGetBESym(tagSYMBOL *sym);
void __fastcall LgFindReachableGraph(tagFLOWGRAPH *graph);
void __fastcall SbvMinus(tagBV *a, tagBV *b);
void __fastcall SbvFree(tagBV *bv);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL n);
void __fastcall PogoInlineMarkSubstParamsBlock(tagBLOCK *b, tagSYM *sym, Tuple *t, tagBV *bv1, tagBV *bv2, int n);
void __fastcall PogoInlineMarkDirectSubstParams(tagFUNC *f, tagPOGODATASET *ds, tagBV *bv);
extern __declspec(thread) unsigned long tls_dc50;

// @ 0x10210af0 open 97% regalloc: the original compares the base type as a dword (cmp eax) where this build narrows to cmp al, and adds hasSym+count as lea [esi+edi]
void __fastcall PogoInlineMarkDirectSubstParams(tagFUNC *f, tagPOGODATASET *ds, tagBV *bv)
{
    PogoLabelTuple *label = (PogoLabelTuple *)Tuple::FindNext(f->graph->first->marker, 0x17);

    int hasSym = 0;
    int count = 0;
    for (PogoParamNode *p = label->params; p; p = p->next) {
        volatile PogoOperand *op = p->operand;
        if ((op->link->bits->field_3b & 0x1f) == 3 || (op->link->bits->field_3b & 0x1f) == 4 || (op->link->bits->field_3b & 0x1f) == 0xc)
            count++;
    }

    tagSYM *besym;
    if (f->sym && SSGetBESym(f->sym)) {
        hasSym = 1;
        besym = SSGetBESym(f->sym);
    } else {
        besym = 0;
    }

    if (hasSym + count) {
        tagBV *bv1 = BvAllocPbv(MEMPOOL_20);
        *(unsigned char *)&bv1->bits = 0x14;
        tagBV *bv2 = BvAllocPbv(MEMPOOL_9);
        *(unsigned char *)&bv2->bits = 9;
        tls_dc50 = f->graph->field_4->field_b8 + 1;
        LgFindReachableGraph(f->graph);
        for (tagBLOCK *b = f->graph->first; b; b = b->next0)
            PogoInlineMarkSubstParamsBlock(b, besym, (Tuple *)label, bv1, bv2, FbvAnyCommon(b->succ_bv, bv));
        SbvMinus(bv1, bv2);
        ds->field_48 = bv1;
        SbvFree(bv2);
    }
}
