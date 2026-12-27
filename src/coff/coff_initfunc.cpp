// build: ltcg
// Starts the object file output of a function: symbols, debug section and metadata flags.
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
struct ThreadState {
    char field_0[0x850];
    tagMOD *module;             // 0x850
    char field_854[0x5090];
    int field_58e4;
    int field_58e8;
    int field_58ec;
    char field_58f0[0xcb04];
    int managed;                // 0x123f4
};
__declspec(thread) ThreadState tls_0;
         // SymbolEmission::g_103e7f6d
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<bool, ValidateNoWorkerWrite> g_103e7f6d;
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
    return tls_0.managed ? 0 : 5;
}
tagSYMBOL *symlook(unsigned long, tagMOD *);
int to_be_emitted(tagSYMBOL *, int);
// @ 0x1011b440 forced 0,2,4,7,11,3,1,8,9,10/5,6; frame align on; conv ?CoffEmitTokenRef@@YIKPAUtagSYMBOL@@KGE@Z dead=3; conv @DbgGetDebugSSectionForSymbol@8 dead=1
void coff_initfunc(tagSYMBOL *func, int)
{
    tls_0.field_58e8 = 0;
    tls_0.field_58e4 = 0;
    tls_0.field_58ec = 0;
    if (!g_103e7f6d.value)
        coff_symbol(func);
    if (tls_0.module->flags & 0x1000)
        DbgGetDebugSSectionForSymbol(func, 0);
    if (FWvmSIAuthor.value && (func->flags & 0x200000)) {
        CoffEmitTokenRef(0, func->extra->field_10, 0, 0);
        func->flags &= ~0x200000;
    }
    if (tls_0.managed && (func->flags & 0x200000)) {
        unsigned long implFlags;
        IMetaGetImplFlags(&tls_0.module->scope, func->field_9e, &implFlags);
        implFlags &= ~0x10;
        implFlags |= WvmFuncDescrType();
        IMetaSetImplFlags(&tls_0.module->scope, func->field_9e, implFlags);
        tagSYMBOL *sym = symlook(func->field_a2, func->mod);
        if (sym)
            to_be_emitted(sym, sym->field_36 >> 5 & 1);
    }
}
