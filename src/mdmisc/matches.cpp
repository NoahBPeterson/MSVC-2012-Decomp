// Byte-exact and block-layout matches in mdmisc.obj.
#include "sym.h"
#include "context.h"

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };

extern AccessControlled<long, ValidateNoWorkerWrite> StackThreshold;

struct tagSYMBOL {
    char pad_0[0xc];
    void *field_c;
    char pad_10[0x10];
    unsigned long field_20;
    char pad_24[0x10];
    unsigned char field_34;
};

extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> STls;

struct tagFUNC {
    char pad_0[0x2c];
    void *field_2c;
    char pad_30[0xb4];
    unsigned long field_e4;
};

void __fastcall coff_fixup(unsigned long, tagSYMBOL *, unsigned short);

// @ 0x100e8c60 exact
int __fastcall MdmNeedChkstk(unsigned __int64 size)
{
    return size >= (unsigned long)StackThreshold.value;
}

// @ 0x101aa340 forced 0,3,4,5,1,2,8,6,7
long __fastcall alloalign(long n)
{
    if (n < 0) return 8;
    switch (n) {
    case 0: case 1: return 1;
    case 2: return 2;
    case 3: case 4: return 4;
    default: return 8;
    }
}

// @ 0x10196b10 forced 0,4,5,1,2,6,7,8,3
int __fastcall MdmIsFirstInstruction(Tuple *t)
{
    for (Tuple *p = t->prev; p; p = p->prev) {
        if (p->kind == 0x17)
            return 1;
        if (p->flags & 1)
            return 0;
    }
    return 1;
}

// @ 0x1008cd90 forced 0,2,3,1,4,5
int __fastcall MdTmpregIsColored(Tuple *t)
{
    tagSYM *reg = t->reg;
    if (!reg)
        return 0;
    tagSYM *sym = t->sym;
    if (reg->field_c != sym->field_c || reg->field_28 != sym->field_28)
        return 1;
    return 0;
}

// @ 0x10198db0 forced 0,2,5,6,3,4,1
int __fastcall MdmRegsEqual(tagSYM *a, tagSYM *b)
{
    if (a == b) return 1;
    if (a->field_c != b->field_c || a->field_24 != b->field_24 || a->field_28 != b->field_28)
        return 0;
    return 1;
}

// @ 0x1019a720 forced 0,2,3,1
int __fastcall MdmPutShorteningConverts()
{
    if (tlsContext.managed != 0)
        return 1;
    return tlsContext.putShorteningConverts;
}

int __fastcall MdmRegArgInfoUpdate(tagFUNC *fn);

// @ 0x100c4110 forced 0,3,1/2
unsigned short __fastcall coff_GetFixOffsetType(tagSYMBOL *sym, unsigned short type)
{
    unsigned long t = type;
    if (sym->field_34 != 1)
        return (unsigned short)t;
    if ((sym->field_20 & 0x1000) == 0)
        return (unsigned short)t;
    return 11 + (sym->field_c == STls.value);
}

// @ 0x100c4160 exact
void __fastcall coff_fixX8664offset32nb(unsigned long off, tagSYMBOL *sym)
{
    unsigned short t = coff_GetFixOffsetType(sym, 3);
    coff_fixup(0, sym, t);
}
