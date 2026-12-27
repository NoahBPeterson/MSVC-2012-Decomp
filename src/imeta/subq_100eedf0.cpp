// build: /Zc:wchar_t-
// Metadata element type conversion: maps a CIL signature element type to the
// compiler's type code and size, and reports whether it is a primitive type.

struct tagCILMETASCOPE;

enum CorElementType {
    ELEMENT_TYPE_END = 0x00,
    ELEMENT_TYPE_VOID = 0x01,
    ELEMENT_TYPE_BOOLEAN = 0x02,
    ELEMENT_TYPE_CHAR = 0x03,
    ELEMENT_TYPE_I1 = 0x04, ELEMENT_TYPE_U1 = 0x05,
    ELEMENT_TYPE_I2 = 0x06, ELEMENT_TYPE_U2 = 0x07,
    ELEMENT_TYPE_I4 = 0x08, ELEMENT_TYPE_U4 = 0x09,
    ELEMENT_TYPE_I8 = 0x0a, ELEMENT_TYPE_U8 = 0x0b,
    ELEMENT_TYPE_R4 = 0x0c, ELEMENT_TYPE_R8 = 0x0d,
    ELEMENT_TYPE_STRING = 0x0e,
    ELEMENT_TYPE_PTR = 0x0f,
    ELEMENT_TYPE_BYREF = 0x10,
    ELEMENT_TYPE_VALUETYPE = 0x11,
    ELEMENT_TYPE_CLASS = 0x12,
    ELEMENT_TYPE_VAR = 0x13,
    ELEMENT_TYPE_ARRAY = 0x14,
    ELEMENT_TYPE_GENERICINST = 0x15,
    ELEMENT_TYPE_TYPEDBYREF = 0x16,
    ELEMENT_TYPE_I = 0x18, ELEMENT_TYPE_U = 0x19,
    ELEMENT_TYPE_FNPTR = 0x1b,
    ELEMENT_TYPE_OBJECT = 0x1c,
    ELEMENT_TYPE_SZARRAY = 0x1d,
    ELEMENT_TYPE_MVAR = 0x1e,
};

unsigned long IMetaSkipSigModifier(const unsigned char *, unsigned long);
unsigned long CorSigUncompressData(const unsigned char *, unsigned long *);
unsigned long CorSigUncompressToken(const unsigned char *sig, unsigned *token);
unsigned IMetaGetClassSize(tagCILMETASCOPE *scope, unsigned long type, int *alignment);
__declspec(noreturn) void __fastcall assert(const unsigned short *file, int line);

// @ 0x100eedf0 forced 0,1,2,26,28,20,19,25,10,11,8/3,4,6,7,5,9,12,13,17,14,15,16,18,22,23,21,24,27; reg _used$1 edx; reg t247 ecx; reg t149 ecx; reg t150 ecx
int __fastcall IMetaConvertCorElemType(tagCILMETASCOPE *scope, const unsigned char *sig, unsigned long len,
                                       unsigned int *outType, unsigned int *outSize, int *outFlags)
{
    int ok = 1;
    sig += IMetaSkipSigModifier(sig, len);
    unsigned long elemType;
    unsigned long used = CorSigUncompressData(sig, &elemType);
    switch (elemType) {
    case ELEMENT_TYPE_VOID:
        *outType = 7;
        *outSize = 0;
        break;
    case ELEMENT_TYPE_BOOLEAN:
        *outType = 2;
        *outSize = 1;
        break;
    case ELEMENT_TYPE_U1:
        *outType = 2;
        *outSize = 1;
        break;
    case ELEMENT_TYPE_CHAR:
        *outType = 2;
        *outSize = 2;
        break;
    case ELEMENT_TYPE_U2:
        *outType = 2;
        *outSize = 2;
        break;
    case ELEMENT_TYPE_I1:
        *outType = 1;
        *outSize = 1;
        break;
    case ELEMENT_TYPE_I2:
        *outType = 1;
        *outSize = 2;
        break;
    case ELEMENT_TYPE_I4:
        *outType = 1;
        *outSize = 4;
        break;
    case ELEMENT_TYPE_U4:
        *outType = 2;
        *outSize = 4;
        break;
    case ELEMENT_TYPE_I8:
        *outType = 1;
        *outSize = 8;
        break;
    case ELEMENT_TYPE_I:
        *outType = 1;
        *outSize = 8;
        break;
    case ELEMENT_TYPE_U8:
        *outType = 2;
        *outSize = 8;
        break;
    case ELEMENT_TYPE_U:
        *outType = 2;
        *outSize = 8;
        break;
    case ELEMENT_TYPE_R4:
        *outType = 5;
        *outSize = 4;
        break;
    case ELEMENT_TYPE_R8:
        *outType = 5;
        *outSize = 8;
        break;
    case ELEMENT_TYPE_STRING:
        *outType = 0xc;
        *outSize = 8;
        ok = 0;
        break;
    case ELEMENT_TYPE_CLASS:
        *outType = 0xc;
        *outSize = 8;
        ok = 0;
        break;
    case ELEMENT_TYPE_ARRAY:
        *outType = 0xc;
        *outSize = 8;
        ok = 0;
        break;
    case ELEMENT_TYPE_OBJECT:
        *outType = 0xc;
        *outSize = 8;
        ok = 0;
        break;
    case ELEMENT_TYPE_SZARRAY:
        *outType = 0xc;
        *outSize = 8;
        ok = 0;
        break;
    case ELEMENT_TYPE_PTR:
        *outType = 3;
        *outSize = 8;
        ok = 0;
        break;
    case ELEMENT_TYPE_BYREF:
        *outType = 3;
        *outSize = 8;
        ok = 0;
        break;
    case ELEMENT_TYPE_FNPTR:
        *outType = 3;
        *outSize = 8;
        ok = 0;
        break;
    case ELEMENT_TYPE_VALUETYPE: {
        unsigned token;
        ok = 0;
        *outType = 6;
        CorSigUncompressToken(sig + used, &token);
        *outSize = IMetaGetClassSize(scope, token, outFlags);
        break;
    }
    case ELEMENT_TYPE_VAR:
        *outType = 0xe;
        *outSize = 0;
        ok = 0;
        if (outFlags)
            *outFlags = 1;
        break;
    case ELEMENT_TYPE_GENERICINST:
        *outType = 0xe;
        *outSize = 0;
        ok = 0;
        if (outFlags)
            *outFlags = 1;
        break;
    case ELEMENT_TYPE_MVAR:
        *outType = 0xe;
        *outSize = 0;
        ok = 0;
        if (outFlags)
            *outFlags = 1;
        break;
    case ELEMENT_TYPE_TYPEDBYREF:
        *outType = 6;
        *outSize = 8;
        ok = 0;
        break;
    default:
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\imeta.cpp", 0xc99);
    }
    return ok;
}
