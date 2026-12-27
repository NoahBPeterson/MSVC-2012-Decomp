// Finishes the signature of the function's local variables and writes it to the metadata.
struct tagCILMETASCOPE;
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[8];
    struct tagMOD *mod;
    char field_c[0xc];
    int offset;
    int field_1c;
    unsigned flags;
    int field_24;
    unsigned key;
    char field_2c[9];
    unsigned char field_35;
    char field_36[0xa];
    unsigned char field_40;
    char field_41[0xc];
    unsigned field_4d;
    char field_51[4];
    struct tagCORSIG *signature;
    char field_59[0x49];
    unsigned long localSignature;
};
#pragma pack(pop)
struct tagCORSIG {
    unsigned length;
    unsigned char bytes[1];
};
struct tagMOD {
    char field_0[0x2f4];
    char scope[0xa0];
    unsigned flags;
};
enum tagMEMPOOL {};
struct ThreadState {
    char pad_8[0x848];
    tagMOD *module;
    char pad_854[0xd4d0];
    tagSYMBOL *function;
    char pad_dd28[0x4b18];
    unsigned char *buffer;
    unsigned capacity;
    unsigned length;
    unsigned locals;
};
extern __declspec(thread) ThreadState tls_8;
extern "C" void *__cdecl memcpy(void *, const void *, unsigned);
#pragma function(memcpy)
#define READER(v) static __forceinline unsigned Read_##v() { unsigned *p = &tls_8.v; __assume(p != 0); return *p; }
READER(locals)
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
unsigned long CorSigCompressData(unsigned long, void *);
tagSYMBOL *symlook(unsigned long, tagMOD *);
tagSYMBOL *newname(unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long);
unsigned IMetaEmitSig(tagCILMETASCOPE *, unsigned char *, unsigned);
static __forceinline int Pool() { return Ltcg.value ? 4 : 0; }
static __forceinline tagMEMPOOL PoolOf(int ltcg) { return ltcg ? (tagMEMPOOL)4 : (tagMEMPOOL)0; }
// @ 0x100f0230 forced 0,1,2,3,5,4; reg t239 edi; reg t252 eax
void WvmVarSigEnd()
{
    if (tls_8.locals) {
        unsigned count = 0;
        unsigned bytes = CorSigCompressData(Read_locals(), &count);
        unsigned start = 4 - bytes;
        memcpy(tls_8.buffer + 1 + start, &count, bytes);
        tls_8.buffer[start] = 7;
        tagSYMBOL *sym = symlook(tls_8.function->localSignature, tls_8.function->mod);
        if (!sym) {
            sym = newname(7, 0, 2, PoolOf(Ltcg.value), 4, 0x200000);
            tls_8.function->localSignature = sym->key;
        }
        sym->field_4d = IMetaEmitSig((tagCILMETASCOPE *)tls_8.module->scope, tls_8.buffer + start, tls_8.length - start);
    } else
        tls_8.function->localSignature = 0;
}
