// Finishes the signature of the function's local variables and writes it to the metadata.
#include "context.h"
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
extern "C" void *__cdecl memcpy(void *, const void *, unsigned);
#pragma function(memcpy)
#define READER(name, member) static __forceinline unsigned Read_##name() { unsigned *p = &tlsContext.member; __assume(p != 0); return *p; }
READER(locals, wvmLocals)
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
    if (tlsContext.wvmLocals) {
        unsigned count = 0;
        unsigned bytes = CorSigCompressData(Read_locals(), &count);
        unsigned start = 4 - bytes;
        memcpy(tlsContext.wvmBuffer + 1 + start, &count, bytes);
        tlsContext.wvmBuffer[start] = 7;
        tagSYMBOL *sym = symlook(tlsContext.funcSymbol->localSignature, tlsContext.funcSymbol->mod);
        if (!sym) {
            sym = newname(7, 0, 2, PoolOf(Ltcg.value), 4, 0x200000);
            tlsContext.funcSymbol->localSignature = sym->key;
        }
        sym->field_4d = IMetaEmitSig((tagCILMETASCOPE *)tlsContext.module->scope, tlsContext.wvmBuffer + start, tlsContext.wvmLength - start);
    } else
        tlsContext.funcSymbol->localSignature = 0;
}
