// Finalizing the split of a function into an outlinee and its parent.
#include "fleet/tuple_s062.h"
#include "context.h"

#pragma pack(push, 1)
struct tagSYMBOL {
    char pad_0[0x3b];
    unsigned long field_3b;             // bit 10 is "has an import name"
    char pad_3f[0x5c - 0x3f];
    unsigned long field_5c;             // stored as the scan mask
    char pad_60[0xb2 - 0x60];
    struct SymAux *field_b2;            // auxiliary flags for the outlinee
};

struct SymAux {
    char pad_0[0x41];
    unsigned char byte_41;
};

struct tagFUNC {
    tagSYMBOL *sym;                     // 0
    char pad_4[0xe4 - 4];
    union {
        unsigned long field_e4;         // 0xe4
        unsigned char byte_e4;
    };
    union {
        unsigned long field_e8;         // 0xe8
        unsigned char byte_e8;
    };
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
    int flag = (f->byte_e4 & 0x80) || (f->byte_e8 & 0x38);

    if (OtlScanFuncForAttribs(other, f, mask, flag)) {
        if ((sym->field_5c & 0x2000) && (sym->field_5c & 0x40)) {
            unsigned isImport = (sym->field_3b >> 10) & 1;
            __assume(isImport <= 1);
            tagSYMBOL *nameSym = isImport ? get_nonimport(sym) : sym;
            warning(4, 0x2ca, und_namew(nameSym, 1));
        }
        sym->field_b2->byte_41 = 0;
        f->field_e4 &= 0xfa5f677f;
        f->field_e8 &= 0xfffcfec5;
        OtlScanFuncForAttribs(f, 0, mask, flag);
        if ((f->field_e4 & 0xa00000) == 0) {
            ((OutlineTls &)tlsContext.tls_dd1c).clear_dd1c = 0;
            ((OutlineTls &)tlsContext.tls_dd1c).clear_dd20 = 0;
        }
    }
}
