// PGO inlining analysis: decode the shape of a partially inlined callee.
#include "fleet/pogoinline_s056.h"

enum POGOCALLPROBETYPES { POGOCALLPROBETYPES_ZERO = 0 };
int __fastcall PogoGetCallInfoCount(tagPROBEINFO *, POGOCALLPROBETYPES, __int64 *);
tagBLOCK *__fastcall PogoInlineEntryBlockFromBranchNum(tagBLOCK *first, unsigned int branch);
void __fastcall PtInlDoInlineeClosure(tagFUNC *f, tagBLOCK *first);
void __fastcall PtInlDoRemainderClosure(tagFUNC *f, tagBLOCKLIST *list);
extern __declspec(thread) unsigned long tls_dc50;
extern __declspec(thread) char tls_8[];

// Reached through the address of the thread's state (docs/codegen.md, "Thread-local state").
static __forceinline decltype(tls_dc50) &State_dc50()
{
    char *state = tls_8;
    __assume(state != 0);
    return *(decltype(tls_dc50) *)(state + 0xdc48);
}
tagBV *__fastcall FbvCreate(tagMEMPOOL pool, unsigned long bits);
Tuple *__fastcall FindNextOpcode(Tuple *t, unsigned long opcode);

struct InlFlowGraph { tagBLOCK *first_block; };
struct InlTupleLabel { char pad0[0x14]; unsigned id; };
struct InlTupleRef { InlTupleLabel *label; };
struct InlProbeHdr { char pad0[0x14]; unsigned id; };
struct InlProbeInfo { InlProbeHdr *hdr; };
struct InlPartialEntry { int branch; int count; };
struct InlPartialRec { char hdr[8]; InlPartialEntry e[1]; };

// @ 0x10210480 open 96% regalloc: the original keeps the entry list in ebx and the record base in edi with the symbol and record sharing one stack slot (tls read now matches via tls_8); the build puts the record in ebx and the list in esi/edi
int __fastcall PogoInlineDecodeInlineeShape(tagFUNC *f, tagPROBEINFO *pi, tagBLOCKLIST **out, unsigned long *p)
{
    void *rec = *(void **)f; // holds the symbol first, then the partial-inlinee record
    tagBV *bv = FbvCreate((tagMEMPOOL)9, State_dc50());
    InlFlowGraph *fg = (InlFlowGraph *)f->field_8;
    Tuple *t = *(Tuple **)((char *)fg->first_block + 0x1c);
    int end = 0;
    tagBLOCKLIST *list = 0;
    *p = 0;
    unsigned id = ((InlProbeInfo *)pi)->hdr->id;
    unsigned cur;
    do {
        t = FindNextOpcode(t, 0x58f);
        if (t) {
            cur = ((InlTupleRef *)t->field_28)->label->id;
        } else {
            end = 1;
            cur = id;
        }
    } while (cur == id && !end);

    rec = PogoInlineReadPartialInlinee((tagSYMBOL *)rec, cur);
    tagBLOCK *first = ((InlFlowGraph *)f->field_8)->first_block;
    if (!rec) {
        tagBLOCK *blk = PogoInlineEntryBlockFromBranchNum(first, 0);
        __int64 count;
        if (!PogoGetCallInfoCount(pi, POGOCALLPROBETYPES_ZERO, &count))
            count = -1;
        list = PogoInlineAddEntryBlock(0, bv, blk, (long)count, p);
        ((InlFlowGraph *)f->field_8)->first_block->set_flags(((InlFlowGraph *)f->field_8)->first_block->get_flags() | 1);
        tagBLOCK *b = ((InlFlowGraph *)f->field_8)->first_block;
        while ((b = b->next0) != 0)
            b->set_flags(b->get_flags() | 2);
    } else {
        int i = 0;
        while (((InlPartialRec *)rec)->e[i].branch != -1) {
            tagBLOCK *blk = PogoInlineEntryBlockFromBranchNum(first, ((InlPartialRec *)rec)->e[i].branch);
            list = PogoInlineAddEntryBlock(list, bv, blk, ((InlPartialRec *)rec)->e[i].count, p);
            i++;
        }
    }
    PtInlDoInlineeClosure(f, ((InlFlowGraph *)f->field_8)->first_block);
    PtInlDoRemainderClosure(f, list);
    *out = list;
    BvFreePbv(bv);
    return 1;
}
