// The parameter sets of a partial inlining (ptinl.obj): of the symbols that live across the cut, the smallest set that
// has to be passed, and the ones that are better written back.
struct tagFUNC;
struct tagBLOCK;

class TupleType {
public:
    unsigned bits;                                  // bits 0..11: the size, bits 12..16: the base type
    static bool EquivType(const TupleType &a, const TupleType &b);
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    unsigned short Size() const { return bits & 0xfff; }
};

struct tagBV {
    int field_0;
    unsigned char pool;                             // 0x04
};

struct tagSBVNEXTPOS { int field_0[3]; };
enum tagMEMPOOL { POOL_9 = 9 };

struct tagGREDGE {
    int field_0;
    tagGREDGE *next;                                // 0x04
    tagBLOCK *block;                                // 0x08
};

struct tagBLOCK {
    char field_0[8];
    tagGREDGE *successors;                          // 0x08
    char field_c[0xc];
    unsigned char flags;                            // 0x18: 1, the block goes into the part that is not inlined
    char field_19[0x23];
    tagBV *field_3c;
    tagBV *field_40;
    tagBV *field_44;
    tagBV *field_48;
};

struct tagBLOCKLIST {
    tagBLOCK *block;                                // 0x00
    tagBLOCKLIST *next;                             // 0x04
};

struct tagSYM {
    TupleType type;                                 // 0x00
    char field_4[8];
    tagSYM *base;                                   // 0x0c
    tagSYM *nextEquiv;                              // 0x10
    char field_14[0xc];
    unsigned key;                                   // 0x20
    int size;                                       // 0x24
    int offset;                                     // 0x28
};

tagBV *BvAllocPbv(tagMEMPOOL);
void SbvCopy(tagBV *, tagBV *);
void SbvAnd(tagBV *, tagBV *);
void SbvOr(tagBV *, tagBV *);
void SbvClrBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);
void SbvFree(tagBV *);
void SbvFreeList(tagBV *);
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);     // the set, then 0 for the numbers after the first
tagSYM *SymKeyToSym(unsigned long);
extern TupleType g_103ea4a4, g_103ea4a8, g_103ea4ac;

static __forceinline void AddCommon(tagBV *result, tagBV *a, tagBV *b, tagBV *scratch)
{
    SbvCopy(scratch, a);
    SbvAnd(scratch, b);
    SbvOr(result, scratch);
}

static __forceinline int IsPassedByAddress(tagSYM *sym)
{
    unsigned base = sym->type.BaseType();
    return base == 6 || base == 7
        || TupleType::EquivType(sym->type, g_103ea4a4)
        || TupleType::EquivType(sym->type, g_103ea4a8)
        || TupleType::EquivType(sym->type, g_103ea4ac)
        || (base == 0xc && sym->type.Size() <= 16)
        || (base == 0xd && sym->type.Size() <= 16)
        || (base == 0xe && sym->type.Size() <= 16);
}

// @ 0x1017f150 forced 0,8,9,13,14,15,16,17,20,21,18,19,22,24,25,26,27,28,29,31,33,40,41,42,1,2,3,4,5,6,7,10,11,12,23/30,32,34,35,36,37,38,39; reg _cut$1 ebx; reg _scratch$1 edi; reg _scratch$1#2 ebx; reg _edge$1 edi
void PtInlGetMinParamSets(tagFUNC *, tagBLOCKLIST *cut, tagBV *addressed, tagBV *needed, tagBV *written)
{
    tagSBVNEXTPOS i, j;
    unsigned long key;
    tagBV *scratch = BvAllocPbv(POOL_9);
    scratch->pool = POOL_9;
    for (; cut; cut = cut->next) {
        SbvFreeList(scratch);
        tagBLOCK *block = cut->block;
        for (tagGREDGE *edge = block->successors; edge; edge = edge->next) {
            tagBLOCK *successor = edge->block;
            if (successor->flags & 1) {
                AddCommon(written, successor->field_44, block->field_40, scratch);
                AddCommon(needed, successor->field_3c, block->field_48, scratch);
            }
        }
    }

    for (key = SbvNextEx(written, &j); key != -1; key = SbvNextEx(0, &j)) {
        tagSYM *sym = SymKeyToSym(key);
        do {
            SbvClrBit(needed, sym->key);
            sym = sym->nextEquiv;
        } while (sym);
    }

    SbvCopy(scratch, needed);
    key = SbvNextEx(scratch, &i);
    if (key != -1) {
        tagSYM *whole = 0;
        do {
            tagSYM *sym = SymKeyToSym(key);
            for (key = SbvNextEx(addressed, &j); key != -1; key = SbvNextEx(0, &j)) {
                whole = SymKeyToSym(key);
                if (sym->base == whole->base && whole->offset <= sym->offset
                    && whole->offset + whole->size >= sym->offset + sym->size)
                    break;
            }
            if (sym != whole) {
                SbvClrBit(needed, sym->key);
                SbvSetBit(needed, whole->key);
                sym = whole;
            }
            if (IsPassedByAddress(sym)) {
                if (sym != sym->base) {
                    sym = sym->base;
                    for (tagSYM *part = sym; part; part = part->nextEquiv) {
                        SbvClrBit(needed, part->key);
                        SbvClrBit(addressed, part->key);
                    }
                    SbvSetBit(addressed, sym->key);
                }
                SbvClrBit(needed, sym->key);
                SbvSetBit(written, sym->key);
            }
            key = SbvNextEx(0, &i);
        } while (key != -1);
    }
    SbvFree(scratch);
}
