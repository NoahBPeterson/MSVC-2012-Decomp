// build: ltcg
struct callStubInfo {
    char pad[0x1c];
    unsigned field_1c;
};
callStubInfo *sub_102342d0();

class Tuple {
public:
    void *field_0;
    Tuple *next;
    unsigned field_8;
    unsigned char kind, flags;
    char pad[0x48 - 0xe];
    unsigned short intrinsic;
};
struct tagBLOCK {
    tagBLOCK *next;
    char pad[0x18];
    Tuple *start, *end;
};
struct tagLOOP {
    char pad[0x14];
    tagBLOCK *first, *last;
};

__declspec(noinline) int sub_10234800(Tuple *t)
{
    int result = 0;
    if (t->kind == 0x12) {
        switch (t->intrinsic) {
        case 0x958: case 0x963: case 0x998:
            result = 1;
        }
    }
    return result;
}

// @ 0x1022c960 exact
int DPLoopHasBarriers(tagLOOP *loop)
{
    if (!sub_102342d0()->field_1c)
        return 0;
    tagBLOCK *b = loop->first;
    tagBLOCK *end = loop->last->next;
    for (;; b = b->next) {
        if (b == end)
            break;
        for (Tuple *t = b->start->next; ; t = t->next) {
            if (t == b->end)
                break;
            if ((t->flags & 1) && sub_10234800(t))
                return 1;
        }
    }
    return 0;
}
