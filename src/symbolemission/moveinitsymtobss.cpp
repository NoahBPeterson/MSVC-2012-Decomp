// Moves an initialized data symbol whose initializer is all zero into the uninitialized data segment.
struct tagMOD;
struct initil {
    int kind;
    initil *next;
    char field_8[0x10];
    unsigned field_18;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *link;                // 0x00
    int field_4;
    tagMOD *mod;                    // 0x08
    tagSYMBOL *segment;             // 0x0c
    int field_10[4];
    unsigned flags;                 // 0x20
    int field_24[4];
    unsigned char storage;          // 0x34
    unsigned char field_35;
    unsigned char field_36;
    initil *init;                   // 0x37
    unsigned bits;                  // 0x3b
    unsigned char field_3f;
    char field_40[10];
    union {
        tagSYMBOL *alias;           // 0x4a
        struct {
            unsigned short field_4a;
            unsigned char field_4c;
            unsigned char segFlags; // 0x4d
        };
    };
};
#pragma pack(pop)
int init_object_is_zero(initil *, tagMOD *);
tagSYMBOL *get_nonimport(tagSYMBOL *);
void SsrSegmap(tagSYMBOL *, int);
class SymbolEmission {
    static int MoveInitSymToBSS(tagSYMBOL *sym);
};
// @ 0x100647e0 forced 0,2,5,4,18,3,6,7,9,10,14,16,17,11,12,13,8~,15/1; frame align pad
int SymbolEmission::MoveInitSymToBSS(tagSYMBOL *sym)
{
    initil *init = sym->init;
    if (sym->bits & 0x400)
        sym = get_nonimport(sym);
    unsigned kind = sym->bits >> 5 & 0xf;
    if (kind != 4 && kind != 1)
        return 0;
    if ((sym->field_3f & 0xe) == 8)
        return 0;
    unsigned flags = sym->flags;
    if (flags & 0x1200)
        return 0;
    if ((flags & 0x20) && (sym->segment->segFlags & 1))
        return 0;
    initil *item;
    for (item = init->next; item; item = item->next) {
        switch (item->kind) {
        case 1:
        case 0x10:
            if (init_object_is_zero(item, sym->mod))
                continue;
            break;
        case 4:
        case 8:
            continue;
        }
        break;
    }
    if (item)
        return 0;
    sym->segment = 0;
    sym->flags = flags & ~0x480;
    SsrSegmap(sym, 0);
    init->field_18 |= 1;
    return 1;
}
