// Warns when a write through a symbol's offset runs past the end of its base object.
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
    char field_47[13];
    tagSYMBOL **field_54;           // 0x54
    struct tagFUNCINFO *info;       // 0x58
    unsigned field_5c;
};
#pragma pack(pop)
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;
    int field_8;
    tagSYM *base;
    char field_10[0x14];
    unsigned size;
    unsigned offset;
};
class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled {
    T value;
public:
    operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern AccessControlled<int, ValidateNoWorkerWrite> Fcvtcil;
extern const char g_10027da4[];
extern const char g_10027dbc[];
extern const unsigned short g_100163bc[];
void error(int, ...);
void warning(unsigned, int, ...);
unsigned short *und_namew(tagSYMBOL *, int);
// @ 0x101c5e40 exact
void CheckSymWriteInBounds(tagSYM *sym, unsigned offset)
{
    tagSYM *base = sym->base;
    if (offset - base->offset + sym->offset > base->size) {
        if (Ltcg && !Fcvtcil)
            error(0xdc, g_10027da4);
        else
            error(0xdc, g_10027dbc);
        tagSYMBOL *symbol = sym->base->symbol;
        const unsigned short *name = symbol->field_4 ? und_namew(symbol, 0) : g_100163bc;
        warning(1, 0x315, name, sym->base->size, offset, sym->offset - sym->base->offset);
    }
}
