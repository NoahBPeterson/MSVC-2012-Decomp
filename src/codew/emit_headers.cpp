// build: ltcg
#include <intrin.h>
struct tagMOD;
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[8];
    tagMOD *module;
    char field_c[0x2a];
    long usageFlags;
    char field_3a[0x68];
    unsigned long localSignature;
};
#pragma pack(pop)
struct tagFUNC {
    tagSYMBOL *symbol;
    char field_4[0x68];
    unsigned codeSize;
    char field_70[0x58];
    unsigned maxStack;
    char field_cc[0x1c];
    unsigned flags;
};
struct DATABUF {
    void Write(const char *, unsigned);
    void Fixup(unsigned long, tagSYMBOL *, unsigned short);
};
class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<void (__fastcall *)(tagSYMBOL *), ValidateNoWorkerWrite> pob_outputsymbol;
// As in weakentry.cpp, the linked accessor preserves ecx across the call.
__declspec(noinline) unsigned long SSMarkWasUsed(tagSYMBOL *sym)
{
    return !_interlockedbittestandset(&sym->usageFlags, 0);
}
tagSYMBOL *symlook(unsigned long, tagMOD *);
struct MethodState {
    char field_0[0x12414];
    int hasSections;
};
struct ThreadState { char field_0[8]; MethodState method; };
__declspec(thread) ThreadState tls_0;

// @ 0x100c47a0 forced 0,1,3,4,2
void WvmEmitEITRecord(unsigned long flags, unsigned long start, unsigned long end,
                      unsigned long handler, unsigned long handlerEnd, unsigned long token,
                      int relocate, tagSYMBOL *type, DATABUF *buf)
{
    buf->Write((const char *)&flags, 4);
    buf->Write((const char *)&start, 4);
    unsigned long length = end - start;
    buf->Write((const char *)&length, 4);
    buf->Write((const char *)&handler, 4);
    length = handlerEnd - handler;
    buf->Write((const char *)&length, 4);
    if (relocate && type) {
        SSMarkWasUsed(type);
        pob_outputsymbol.value(type);
        buf->Fixup(0, type, 13);
    }
    buf->Write((const char *)&token, 4);
}

// @ 0x100c4840 forced 0,2,4,5,6,1,3
int WvmEmitFunctionHeader(tagFUNC *func, long, DATABUF *buf)
{
    unsigned token = 0;
    tagSYMBOL *sym = func->symbol;
    unsigned header = (func->maxStack << 16) | 0x3003;
    MethodState *state = &tls_0.method;
    __assume(state != 0);
    if (state->hasSections)
        header |= 8;
    if (func->flags & 0x4000)
        header |= 0x10;
    buf->Write((const char *)&header, 4);
    unsigned size = func->codeSize;
    buf->Write((const char *)&size, 4);
    if (sym->localSignature) {
        tagSYMBOL *sig = symlook(sym->localSignature, sym->module);
        SSMarkWasUsed(sig);
        pob_outputsymbol.value(sig);
        buf->Fixup(0, sig, 13);
    }
    buf->Write((const char *)&token, 4);
    return 12;
}
