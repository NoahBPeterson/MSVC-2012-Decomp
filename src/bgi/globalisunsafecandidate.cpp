// build: ltcg /Ob1
// Whether a global is a candidate for buffer-overrun coloring.
struct tagMOD;
struct tagSYMBOL;
struct initil;
#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *link;                // 0x00
    int field_4;
    tagMOD *mod;                    // 0x08
    tagSYMBOL *segment;             // 0x0c
    int field_10;
    int field_14;
    int offset;                     // 0x18
    int size;                       // 0x1c
    unsigned flags;                 // 0x20
    int field_24[4];
    unsigned char storage;          // 0x34
    unsigned char field_35;
    unsigned char field_36;
    initil *init;                   // 0x37
    unsigned bits;                  // 0x3b
    unsigned char field_3f;
    unsigned char field_40;
    unsigned char field_41;
    unsigned char field_42;
    int alignment;                  // 0x43
    char field_47[5];
    unsigned char segmentKind;      // 0x4c
    char field_4d[5];
    unsigned attributes;            // 0x52
    char field_56[2];
    struct tagFUNCINFO *info;       // 0x58
    unsigned field_5c;
};
#pragma pack(pop)
#include <string.h>
extern const char g_10027ec4[];

// The real body (sym/promote.cpp), here so the linked build sees that it leaves ecx alone.
__declspec(noinline) unsigned char FeSymIsReadOnly(tagSYMBOL *sym)
{
    tagSYMBOL *seg = sym->segment;
    if (!seg || (seg->attributes && (seg->attributes & 0x80000000)))
        return 0;
    unsigned char kind = seg->segmentKind;
    return kind == 0 || kind == 4 || kind == 0x1b || kind == 0x20 ||
           kind == 0x1f || kind == 5 || kind == 0x23;
}

// @ 0x101c6d00 exact
int GlobalIsUnsafeCandidate(tagSYMBOL *sym)
{
    unsigned char kind = sym->field_3f >> 1 & 7;
    if (kind == 2 || kind == 6) {
        unsigned char c = sym->field_35;
        if ((c == 0 || c == 0x24) && !(sym->flags & 0x1400000) && !FeSymIsReadOnly(sym)) {
            const char *name = (const char *)sym->field_4;
            if (!name || strncmp(name, g_10027ec4, 13))
                return 1;
        }
    }
    return 0;
}
