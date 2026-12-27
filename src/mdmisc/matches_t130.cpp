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

int __fastcall MdmNeedChkstk(unsigned __int64 size);

long __fastcall alloalign(long n);

int __fastcall MdmIsFirstInstruction(Tuple *t);

int __fastcall MdTmpregIsColored(Tuple *t);

int __fastcall MdmRegsEqual(tagSYM *a, tagSYM *b);

int __fastcall MdmPutShorteningConverts();

// @ 0x101988d0 forced 0,1,4,5,2,3
int __fastcall MdmRegArgInfoUpdate(tagFUNC *fn)
{
    unsigned flags = fn->field_e4;
    return (flags & 0x4a00000) || !(flags & 0x80000) ||
           (*(int *)((char *)fn->field_2c + 4) == 7);
}

unsigned short __fastcall coff_GetFixOffsetType(tagSYMBOL *sym, unsigned short type);

void __fastcall coff_fixX8664offset32nb(unsigned long off, tagSYMBOL *sym);
