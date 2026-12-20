// PGO inlining analysis: mark the blocks of a partial inlinee.
// Local layouts, reconstructed from field offsets.
struct tagBV;
struct tagFLOWGRAPH;
struct tagBLOCK;

struct BlockExtra {
    char pad0[8];
    int field_8;                                    // +8
    char padc[8];
    unsigned char field_14;                         // +0x14
};

struct BlockInfo {
    char pad0[8];
    BlockExtra *extra;                              // +8
    char padc[0xc];
    int kind;                                       // +0x18, 4 = sets the caller's flag
};

struct SuccEdge {
    SuccEdge *next;                                 // +0
    char pad4[8];
    tagBLOCK *block;                                // +0xc
    char pad10[8];
    __int64 weight;                                 // +0x18
};

struct tagBLOCK {
    tagBLOCK *field_0;                              // +0
    char pad4[8];
    SuccEdge *succ;                                 // +0xc
    char pad10[8];
    unsigned flags;                                 // +0x18, 1 = visited
    char pad1c[8];
    BlockInfo *info;                                // +0x24
    char pad28[0x7e];
    tagBV *succ_bv;                                 // +0xa8
    char padac[0xc];
    int index;                                      // +0xb8
    char padbc[0x14];
    __int64 weight;                                 // +0xd0
};

unsigned char __fastcall FbvTestBit(tagBV *bv, unsigned int bit);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
int __fastcall PogoInlineRmdrPathTooShort(tagFLOWGRAPH *fg, tagBLOCK *b, int n);

// @ 0x10210c20 open 90% frame: the original has the double-aligned frame (and esp,-8; fg kept in a stack slot, esi=b edi=edge ebx=flag) that no source gives; the bit-id sum is also scheduled differently
int __fastcall PogoInlineMarkPtInlBlocks(tagFLOWGRAPH *fg, tagBLOCK *b, __int64 limit, int n, tagBV *bv, int *flag)
{
    if (b->flags & 1)
        return 1;
    SuccEdge *e = b->succ;
    int *out = flag;
    b->flags |= 1;
    for (; e; e = e->next) {
        if (b->succ && b->succ->next == 0)
            continue;
        if (b->weight > limit && e->weight <= limit && b->info->kind == 0) {
            if (FbvTestBit(b->succ_bv, e->block->index))
                continue;
            if (PogoInlineRmdrPathTooShort(fg, e->block, n))
                continue;
            BlockExtra *x = b->info->extra;
            // id + 1 + (-1 or 0): this spelling gives the original's neg/sbb mask
            SbvSetBit(bv, x->field_8 + x->field_14 * 2 + 1 + (e->block != b->field_0 ? -1 : 0));
        } else if (!PogoInlineMarkPtInlBlocks(fg, e->block, limit, n, bv, flag))
            return 0;
    }
    *out |= (b->info->kind == 4);
    return 1;
}
