// build: /Zc:wchar_t-
// Warns when a write through a symbol's offset runs past the end of its base object.
#include "symbol.h"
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
class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled {
    T value;
public:
    operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern AccessControlled<int, ValidateNoWorkerWrite> Fcvtcil;
void error(int, ...);
void warning(unsigned, int, ...);
unsigned short *und_namew(tagSYMBOL *, int);
// @ 0x101c5e40 exact
void CheckSymWriteInBounds(tagSYM *sym, unsigned offset)
{
    tagSYM *base = sym->base;
    if (offset - base->offset_u + sym->offset_u > base->size_u) {
        if (Ltcg && !Fcvtcil)
            error(0xdc, L"executable");
        else
            error(0xdc, L"object");
        tagSYMBOL *symbol = sym->base->symbol;
        const unsigned short *name = symbol->field_4 ? und_namew(symbol, 0) : L"";
        warning(1, 0x315, name, sym->base->size_u, offset, sym->offset_u - sym->base->offset_u);
    }
}
