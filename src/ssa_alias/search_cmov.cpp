// Remembering the indirect operands of a conditional move.
struct tagFUNC;
struct tagBLOCK;
char *getmem(unsigned pool, unsigned size);

class Tuple {
public:
    void *vtable;                                       // 0x00
    Tuple *next;                                        // 0x04
    unsigned opcode;                                    // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char field_d[11];                          // 0x0d
    Tuple *ud_link;                                     // 0x18
    unsigned operandFlags;                              // 0x1c
    int field_20[4];                                    // 0x20
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34

    static int HasBranchLabel(Tuple *t);
};

struct tagBLOCK {
    char field_0[0x20];
    Tuple *last;                                        // 0x20
};

struct CmovIndir {
    CmovIndir *next;                                    // 0x00
    Tuple *tuple;                                       // 0x04
    tagBLOCK *block;                                    // 0x08
    int field_c;                                        // 0x0c
    unsigned char isSource;                             // 0x10
};

extern __declspec(thread) CmovIndir *tls_114bc;         // the indirect operands found so far

int SsaValidateCmovBlock(tagBLOCK *block, Tuple *move);

// @ 0x1009be20 forced 0,1,9,2,3,4,6,7,8,5; prio __tls_index last; prio __tls_array last
void SsaSearchCmovIndirs(tagFUNC *func, tagBLOCK *block, tagBLOCK *moveBlock, Tuple *branch)
{
    Tuple *move = moveBlock->last->ud_link;
    if (!Tuple::HasBranchLabel(branch) || !SsaValidateCmovBlock(moveBlock, move))
        return;
    Tuple *dst = move->dst;
    if (dst->kind == 6 && !(dst->operandFlags & 0x2000)) {
        CmovIndir *indir = (CmovIndir *)getmem(8, sizeof(CmovIndir));
        indir->tuple = dst;
        indir->isSource = 0;
        indir->block = block;
        indir->next = tls_114bc;
        tls_114bc = indir;
    }
    Tuple *src = move->src;
    if (src->kind == 6 && !(src->operandFlags & 0x2000)) {
        CmovIndir *indir = (CmovIndir *)getmem(8, sizeof(CmovIndir));
        indir->tuple = src;
        indir->isSource = 1;
        indir->block = block;
        indir->next = tls_114bc;
        tls_114bc = indir;
    }
}
