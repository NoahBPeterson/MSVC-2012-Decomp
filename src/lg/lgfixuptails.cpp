// Makes each loop's tail the last block of the loop in layout order, splitting off a new tail block that jumps back to the header where an inner loop ends later.
struct tagSYMBOL;
struct tagFUNC;
struct tagARC;
struct tagGRAPHEDGE;
struct tagGRAPHNODE;
struct tagLOOP;
class Tuple {
public:
    void *field_0;
    Tuple *next;
    char field_8[0x10];
    Tuple *field_18;
    static Tuple *MakeLabel(tagSYMBOL *);
    static void InsertBefore(Tuple *, Tuple *);
};
struct tagBLOCK {
    tagBLOCK *next;
    char field_4[0x18];
    Tuple *first;               // 0x1c
    Tuple *last;                // 0x20
    char field_24[0x88];
    tagLOOP *loop;              // 0xac
    char field_b0[8];
    int order;                  // 0xb8
};
struct tagLOOP {
    tagLOOP *next;
    tagLOOP *inner;
    char field_8[0xc];
    tagBLOCK *header;           // 0x14
    tagBLOCK *tail;             // 0x18
};
extern __declspec(thread) int tls_ed04;
tagGRAPHEDGE *GrFindEdge(tagGRAPHNODE *, tagGRAPHNODE *);
tagBLOCK *FgBreakFallThrough(tagBLOCK *, tagBLOCK *, Tuple *, tagFUNC *);
tagSYMBOL *newlabel();
tagBLOCK *FgSplitBlock(tagFUNC *, tagBLOCK *, Tuple *);
int LgTransferDest(tagARC *, Tuple *, Tuple *, tagFUNC *);
Tuple *FgMakeGoto(Tuple *, Tuple *);
tagARC *FgAddArc(tagFUNC *, tagBLOCK *, tagBLOCK *);
// @ 0x10199f20 forced 0,1,6,8,9,11,12,2,7,10,3,5,4; reg t256 eax
tagBLOCK *LgFixupTails(tagLOOP *loop, tagFUNC *func)
{
    tagBLOCK *last = loop->tail;
    do {
        tagBLOCK *tail;
        if (loop->inner) {
            tagBLOCK *inner = LgFixupTails(loop->inner, func);
            tail = loop->tail;
            int order = inner->order;
            if (order >= tail->order) {
                tagARC *edge = (tagARC *)GrFindEdge((tagGRAPHNODE *)tail, (tagGRAPHNODE *)loop->header);
                if (FgBreakFallThrough(inner, inner->next, inner->last->field_18, func)) {
                    inner = inner->next;
                    inner->loop = loop;
                }
                Tuple *label = Tuple::MakeLabel(newlabel());
                Tuple::InsertBefore(inner->next->first, label);
                tail = FgSplitBlock(func, inner, label);
                LgTransferDest(edge, label, loop->header->first->next, func);
                tail->loop = loop;
                loop->tail = tail;
                tail->order = order;
                FgMakeGoto(loop->header->first->next, tail->last);
                FgAddArc(func, tail, loop->header);
                tls_ed04 = 1;
            }
        } else
            tail = loop->tail;
        if (tail->order >= last->order)
            last = tail;
        loop = loop->next;
    } while (loop);
    return last;
}
