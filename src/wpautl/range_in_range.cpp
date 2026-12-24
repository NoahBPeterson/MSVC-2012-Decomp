// Whether one value range lies within another (wpautl): 1 inside, 0 outside, -1 not known.
struct s_realt;
struct tagWPACONSTINFO {
    unsigned char kind;
    char field_1[7];
    union {
        __int64 integer;
        s_realt *real;
    };
};
struct tagWPARANGEDESC {
    tagWPARANGEDESC *next;
    int field_4;
    tagWPACONSTINFO low, high;                          // 0x08, 0x18
    unsigned char kind;                                 // 0x28  0: [low, high], 1: == low, 2: != low
    unsigned char flags;                                // 0x29
    char field_2a[2];
};

unsigned char WpaConstInRange(tagWPACONSTINFO, tagWPARANGEDESC *);
int WpaNormalizeRange(tagWPARANGEDESC *, tagWPARANGEDESC *);

// @ 0x101ed540 forced 0,1,2,3,4,5,16,17,18,19,20,21,31,32,22,23,6,7,8,9,10,11,15,12,24,14,25,26,27,28,29,30,13; frame align pad; hold 3 24 < 31
int WpaRangeInRange(tagWPARANGEDESC *range, tagWPARANGEDESC *in)
{
    tagWPARANGEDESC normalized;
    tagWPARANGEDESC *r = range;
    if (range->kind == 0 && (range->flags & 2))
        return -1;
    if (WpaNormalizeRange(&normalized, range))
        r = &normalized;
    unsigned char kind = r->kind;
    int lowIn = WpaConstInRange(r->low, in);
    int highIn = WpaConstInRange(r->high, in);
    int inLowIn = WpaConstInRange(in->low, r);
    unsigned char inKind = in->kind;
    if (inKind == 0) {
    } else if (inKind == 1) {
        switch (kind) {
        case 0:
        case 3:
        case 4:
        case 5:
        case 6:
            if (!inLowIn)
                return 0;
            break;
        case 1:
            return lowIn;
        case 2:
            if (lowIn)
                return 0;
            break;
        }
        return -1;
    } else if (inKind == 2) {
        switch (kind) {
        case 0:
        case 1:
        case 3:
        case 4:
        case 5:
        case 6:
            return !inLowIn;
        case 2:
            return inLowIn;
        }
        return -1;
    }
    if (kind == 1)
        return lowIn;
    if (kind != 2) {
        if (lowIn) {
            if (highIn)
                return 1;
        } else if (!highIn) {
            return 0;
        }
    }
    return -1;
}
