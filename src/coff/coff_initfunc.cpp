// build: ltcg
// Starts the object file output of a function: symbols, debug section and metadata flags.
#include "context.h"
struct tagMOD;
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[8];
    tagMOD *mod;                // 0x08
    tagSYMBOL *segment;         // 0x0c
    char field_10[8];
    long offset;                // 0x18
    int field_1c;
    unsigned flags;             // 0x20
    long index;                 // 0x24
    char field_28[0xc];
    unsigned char storage;      // 0x34
    unsigned char field_35;
    unsigned char field_36;
    char field_37[8];
    unsigned char field_3f;
    char field_40[0xb];
    unsigned char field_4b;
    signed char field_4c;
    char field_4d[7];
    struct tagSYMEXTRA *extra;  // 0x54
    char field_58[0x46];
    long Field51() const { return *(const long *)((const char *)this + 0x51); }
    int field_9e;
    unsigned long field_a2;
};
#pragma pack(pop)
struct tagSYMEXTRA {
    int field_0[3];
    long field_c;
    unsigned long field_10;
};
struct tagCILMETASCOPE { int field_0; };
struct tagMOD {
    char field_0[0x2f4];
    tagCILMETASCOPE scope;
    char field_2f8[0x9c];
    unsigned flags;             // 0x394
};
         // SymbolEmission::DeferSymbolEmission
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
class SymbolEmission {
public:
    static AccessControlled<bool, ValidateNoWorkerWrite> DeferSymbolEmission;
};
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSIAuthor;          // FWvmSIAuthor.value
void coff_symbol(tagSYMBOL *);
extern "C" void __fastcall DbgGetDebugSSectionForSymbol(tagSYMBOL *, int);
unsigned long CoffEmitTokenRef(tagSYMBOL *, unsigned long, unsigned short, unsigned char);
void IMetaGetImplFlags(tagCILMETASCOPE *, int, unsigned long *);
void IMetaSetImplFlags(tagCILMETASCOPE *, int, unsigned long);
// The descriptor type of a managed function.
__declspec(noinline) unsigned short WvmFuncDescrType()
{
    return tlsContext.managed ? 0 : 5;
}
tagSYMBOL *symlook(unsigned long, tagMOD *);
int to_be_emitted(tagSYMBOL *, int);
// @ 0x1011b440 forced 0,2,4,7,11,3,1,8,9,10/5,6; frame align on; conv ?CoffEmitTokenRef@@YIKPAUtagSYMBOL@@KGE@Z dead=3; conv @DbgGetDebugSSectionForSymbol@8 dead=1
void coff_initfunc(tagSYMBOL *func, int)
{
    tlsContext.tls_58e8 = 0;
    tlsContext.section = 0;
    tlsContext.tls_58ec = 0;
    if (!SymbolEmission::DeferSymbolEmission.value)
        coff_symbol(func);
    if (tlsContext.module->flags & 0x1000)
        DbgGetDebugSSectionForSymbol(func, 0);
    if (FWvmSIAuthor.value && (func->flags & 0x200000)) {
        CoffEmitTokenRef(0, func->extra->field_10, 0, 0);
        func->flags &= ~0x200000;
    }
    if (tlsContext.managed && (func->flags & 0x200000)) {
        unsigned long implFlags;
        IMetaGetImplFlags(&tlsContext.module->scope, func->field_9e, &implFlags);
        implFlags &= ~0x10;
        implFlags |= WvmFuncDescrType();
        IMetaSetImplFlags(&tlsContext.module->scope, func->field_9e, implFlags);
        tagSYMBOL *sym = symlook(func->field_a2, func->mod);
        if (sym)
            to_be_emitted(sym, sym->field_36 >> 5 & 1);
    }
}
