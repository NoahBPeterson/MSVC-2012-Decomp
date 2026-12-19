// Returns whether a memory tuple has less alignment than required.
struct SymAlign {
    char pad_00[0x30];
    unsigned char align; // 0x30
};

class Tuple {
public:
    char pad_00[0x0c];
    unsigned char kind;     // 0x0c
    char pad_0d[0x17];
    SymAlign *sym;          // 0x24
    char pad_28[0x14];
    unsigned char field_3c; // 0x3c
};

// @ 0x10171b90 open 88% frame: whole body; original saves esi after the early null/align exit and places the kind==6 check after kind==2
int __fastcall MscIsMisAligned(Tuple *t, int align)
{
    if (!t || align < 0x10)
        return 0;
    unsigned int curAlign = 1;
    if (t->kind == 6) {
        unsigned int a = t->field_3c;
        if (a >= curAlign)
            curAlign = a;
    } else if (t->kind == 2) {
        curAlign = t->sym->align;
    } else {
        return 0;
    }
    unsigned char req = 0;
    unsigned int tmp = (unsigned int)align;
    while (tmp >>= 1)
        req++;
    req++;
    return curAlign < (unsigned int)req;
}
