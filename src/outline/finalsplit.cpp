// Finalizing the split of a function into an outlinee and its parent.
#include "func.h"
#include "fesymbol.h"
#include "fleet/tuple_s062.h"
#include "context.h"

#pragma pack(push, 1)
struct SymAux {
    char pad_0[0x41];
    unsigned char byte_41;
};

#pragma pack(pop)

struct OutlineTls {
    int clear_dd1c;
    int clear_dd20;
};

int __fastcall OtlScanFuncForAttribs(tagFUNC *a, tagFUNC *b, unsigned long mask, int flag);
tagSYMBOL *__fastcall get_nonimport(tagSYMBOL *s);
unsigned short *__fastcall und_namew(tagSYMBOL *s, int flag);
void warning(unsigned int level, int line, ...);

// @ 0x101de5b0 forced frame align pad
void __fastcall OtlFinalizeFuncSplit(tagFUNC *f, tagFUNC *other)
{
    tagSYMBOL *sym = f->sym;
    unsigned long mask = sym->field_5c;
    int flag = (f->byte_e4 & 0x80) || (f->flags_e8_u8 & 0x38);

    if (OtlScanFuncForAttribs(other, f, mask, flag)) {
        if ((sym->field_5c & 0x2000) && (sym->field_5c & 0x40)) {
            unsigned isImport = (sym->field_3b >> 10) & 1;
            __assume(isImport <= 1);
            tagSYMBOL *nameSym = isImport ? get_nonimport(sym) : sym;
            warning(4, 0x2ca, und_namew(nameSym, 1));
        }
        ((SymAux *)sym->field_b2)->byte_41 = 0;
        f->flags &= 0xfa5f677f;
        f->flags_e8 &= 0xfffcfec5;
        OtlScanFuncForAttribs(f, 0, mask, flag);
        if ((f->flags & 0xa00000) == 0) {
            ((OutlineTls &)tlsContext.tls_dd1c).clear_dd1c = 0;
            ((OutlineTls &)tlsContext.tls_dd1c).clear_dd20 = 0;
        }
    }
}
