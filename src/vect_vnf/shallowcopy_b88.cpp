// Vectoriser (vect.obj): the shallow copy of a do-loop record.

struct tagBV {
    void *head;
    int pool : 8;
    unsigned bitCount : 24;
};

enum tagMEMPOOL { POOL_0 = 0 };

struct ShallowInfo;
class Tuple {
public:
    char field_0[0x3c];
    ShallowInfo *loopInfo;                              // 0x3c

    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
};

tagBV *BvAllocPbv(tagMEMPOOL);
void SbvCopy(tagBV *, tagBV *);
char *getmem(unsigned pool, unsigned size);

// The compiler's per-thread state.
struct ThreadBlock {
    char field_0[0xf5bc];
    int field_f5bc;                                     // 0xf5bc: the last loop number given out
    char field_f5c0[0x1073c - 0xf5c0];
    int field_1073c;                                    // 0x1073c: 2 while optimising with a profile
};
extern __declspec(thread) ThreadBlock tls_0;

struct InfoPart { int words[20]; };             // 0x50 bytes

// The record behind the loop tuple's field_3c, as the shallow copy reads it.
struct ShallowInfo {
    Tuple *field_0;                 // 0x00
    Tuple *field_4;                 // 0x04
    int field_8;                    // 0x08
    Tuple *field_c;                 // 0x0c
    int field_10;                   // 0x10
    Tuple *field_14;                // 0x14
    int field_18;                   // 0x18
    Tuple *field_1c;                // 0x1c
    Tuple *field_20;                // 0x20
    char field_24[0xc];             // 0x24
    int field_30;                   // 0x30
    int field_34;                   // 0x34
    unsigned char field_38;         // 0x38
    unsigned char field_39;         // 0x39
    char field_3a[2];               // 0x3a
    int field_3c;                   // 0x3c
    int field_40;                   // 0x40
    unsigned char field_44;         // 0x44
    char field_45[0x1b];            // 0x45
    tagBV *field_60;                // 0x60
    tagBV *field_64;                // 0x64
    char field_68[0xc];             // 0x68
    Tuple *field_74;                // 0x74
    Tuple *field_78;                // 0x78
    Tuple *field_7c;                // 0x7c
    char field_80[0x38];            // 0x80
    InfoPart *field_b8;             // 0xb8
    InfoPart *field_bc;             // 0xbc
};

// The assertion after the read keeps c2 from sharing the read between the uses, as in the original.
static __forceinline ShallowInfo *infoOf(Tuple *loop)
{
    ShallowInfo *info = loop->loopInfo;
    __assume(info != 0);
    return info;
}

// @ 0x101aa110 forced 0,1,2,3,4,5,6,7,8,10,11,12,13,14,15,16,17,18,22,9/19,20,21; frame align pad
void __fastcall Vectorize_ShallowCopyDoLoop(Tuple *a, Tuple *b)
{
    if (infoOf(a)->field_0)
        infoOf(b)->field_0 = Tuple::Copy(infoOf(a)->field_0, POOL_0);
    if (infoOf(a)->field_4)
        infoOf(b)->field_4 = Tuple::Copy(infoOf(a)->field_4, POOL_0);
    if (infoOf(a)->field_14)
        infoOf(b)->field_14 = Tuple::Copy(infoOf(a)->field_14, POOL_0);
    if (infoOf(a)->field_1c)
        infoOf(b)->field_1c = Tuple::Copy(infoOf(a)->field_1c, POOL_0);
    if (infoOf(a)->field_c)
        infoOf(b)->field_c = Tuple::Copy(infoOf(a)->field_c, POOL_0);
    if (infoOf(a)->field_20)
        infoOf(b)->field_20 = Tuple::Copy(infoOf(a)->field_20, POOL_0);
    if (infoOf(a)->field_74)
        infoOf(b)->field_74 = Tuple::Copy(infoOf(a)->field_74, POOL_0);
    if (infoOf(a)->field_78)
        infoOf(b)->field_78 = Tuple::Copy(infoOf(a)->field_78, POOL_0);
    if (infoOf(a)->field_7c)
        infoOf(b)->field_7c = Tuple::Copy(infoOf(a)->field_7c, POOL_0);

    infoOf(b)->field_44 = 1;
    ThreadBlock *tls = &tls_0;
    infoOf(b)->field_30 = tls->field_f5bc++;
    infoOf(b)->field_38 = infoOf(a)->field_38;
    infoOf(b)->field_39 = infoOf(a)->field_39;
    infoOf(b)->field_3c = infoOf(a)->field_3c;
    infoOf(b)->field_40 = infoOf(a)->field_40;
    infoOf(b)->field_8 = infoOf(a)->field_8;
    infoOf(b)->field_18 = infoOf(a)->field_18;
    infoOf(b)->field_10 = infoOf(a)->field_10;
    infoOf(b)->field_b8 = infoOf(a)->field_b8;
    infoOf(b)->field_34 = infoOf(a)->field_34;

    tagBV *x = BvAllocPbv(POOL_0);
    x->pool = 0;
    tagBV *y = BvAllocPbv(POOL_0);
    y->pool = 0;
    SbvCopy(x, infoOf(a)->field_60);
    SbvCopy(y, infoOf(a)->field_64);
    infoOf(b)->field_60 = x;
    infoOf(b)->field_64 = y;

    if (tls_0.field_1073c == 2) {
        if (infoOf(a)->field_38) {
            infoOf(b)->field_b8 = (InfoPart *)getmem(0, sizeof(InfoPart));
            *infoOf(b)->field_b8 = *infoOf(a)->field_b8;
        }
        infoOf(b)->field_bc = (InfoPart *)getmem(0, sizeof(InfoPart));
        *infoOf(b)->field_bc = *infoOf(a)->field_bc;
    }
}

