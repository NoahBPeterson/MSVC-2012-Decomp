// build: /Zc:wchar_t-
// Warns when a write through a symbol's offset runs past the end of its base object.
#include "fesymbol.h"
#include "symbol.h"
struct tagMOD;
struct initil;
#pragma pack(push, 1)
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
        const unsigned short *name = symbol->name ? und_namew(symbol, 0) : L"";
        warning(1, 0x315, name, sym->base->size_u, offset, sym->offset_u - sym->base->offset_u);
    }
}
