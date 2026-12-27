// The signature of what an intrinsic returns (lowerw.obj).
// build: /Zc:wchar_t-
#include "managed.h"
#include "context.h"

unsigned long IMetaClassToken(tagCILMETASCOPE *, const unsigned short *name);
void IMetaMakeValueTypeOrClassSig(tagCORSIG *, int, unsigned char, int token);
tagCORSIG *WvmGetCorsigFromSymbol(tagSYM *, unsigned char);
tagCORSIG *WvmGetTypeFromNewArray(Tuple *);

// @ 0x101b4550 forced 0,1,2,3,4,5,6,18,7/8,22,9,10,11,12,13,14,15,16,17,19,20,21; conv ?IMetaMakeValueTypeOrClassSig@@YIXPAUtagCORSIG@@HEH@Z dead=1,2
tagCORSIG *WvmGetTypeSigIntrinsic(Tuple *t, int flag)
{
    Tuple *address;
    unsigned char kind;
    switch (t->intrinNum) {
    case 0x17a: {
        tagCORSIG *sig = (tagCORSIG *)getmem(0, 5);
        sig->data[0] = ELEMENT_TYPE_STRING;
        sig->length = 1;
        return sig;
    }
    case 0x21d: {
        tagCORSIG *sig = (tagCORSIG *)getmem(0, 9);
        CContext *state = &tlsContext;
        __assume(state != 0);                   // keeps the address as a value of its own
        unsigned long token = IMetaClassToken((tagCILMETASCOPE *)state->module->metaScope, L"System.ValueType");
        IMetaMakeValueTypeOrClassSig(sig, 1, 0, token);
        return sig;
    }
    case 0x17c:
        return WvmGetTypeFromNewArray(t);
    case 0x17b:
    case 0x21b:
    case 0xba8:
        address = Read_definition(t->src->next->sym)->src;
        flag = 0;
        break;
    case 0xba7:
        address = Read_definition(t->src->next->next->sym)->src;
        kind = address->kind;
        __assume(kind <= 0xff);             // keeps the kind as a value of its own
        if (kind != 2)
            return 0;
        break;
    case 0xba5:
    case 0xba6:
        address = Read_definition(t->src->next->sym)->src;
        kind = address->kind;
        if (kind != 3 && kind != 2)
            return 0;
        break;
    case 0xba0:
        return WvmGetTypeSigSrc(t->src->sym->definition);
    default:
        return 0;
    }
    return WvmGetCorsigFromSymbol(address->sym, flag);
}
