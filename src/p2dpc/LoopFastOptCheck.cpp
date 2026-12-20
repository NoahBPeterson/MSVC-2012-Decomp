// DPCCodeEmitter::LoopFastOptCheck: marks the blocks of a loop that the HLSL emitter may not fast-optimize.
struct tagBLOCK {
    tagBLOCK *next;                 // +0x0
    char pad_4[0xb4];
    unsigned index;                 // +0xb8
    char pad_bc[2];
    short depth;                    // +0xbe
};
struct tagLOOPEND {
    tagBLOCK *last;                 // +0x0
};
struct tagLOOP {
    char field_0[4];
    int field_4;
    tagLOOP *inner;                 // +0x8
    char field_c[8];
    tagBLOCK *header;               // +0x14
    tagLOOPEND *end;                // +0x18
};
struct LoopMark {                   // 0x30 bytes per block index
    char field_0[0x18];
    int mark;                       // +0x18
    char field_1c[0x14];
};

extern "C" unsigned __fastcall sub_10233c40(unsigned);
extern __declspec(thread) int tls_dcf4;

class DPCCodeEmitter {
public:
    char field_0[0xdc];
    LoopMark *marks;                // +0xdc
    void __thiscall LoopFastOptCheck(tagLOOP *loop);
    void Mark(tagBLOCK *b) { marks[b->index].mark = 1; }
};

// @ 0x10234b40 open 96% regalloc: body and every offset match; the original keeps this in ebx and the block walker in edi, we swap them
void __thiscall DPCCodeEmitter::LoopFastOptCheck(tagLOOP *loop)
{
    if (!tls_dcf4) {
        Mark(loop->header);
        return;
    }
    if (marks[loop->header->index].mark == 0) {
        unsigned size = 0;
        for (tagBLOCK *blk = loop->header->next; blk != loop->end->last; blk = blk->next) {
            size = size + 1 + sub_10233c40(blk->index);
            if (size >= 8) {
                Mark(loop->header);
                for (tagLOOP *l = loop->inner; l; l = l->inner)
                    Mark(l->header);
                break;
            }
        }
    }
    if (loop->field_4 == 0 && loop->header->depth >= 3) {
        for (tagLOOP *l = loop->inner; l; l = l->inner) {
            if (l->header->depth <= loop->header->depth - 3)
                Mark(l->header);
        }
    }
}
