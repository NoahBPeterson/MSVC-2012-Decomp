#pragma once

struct tagCILMETASCOPE {
    void *field_0;
    void *field_4;
    unsigned char *pbOutCur;   // +8: current output pointer
    void *field_c;
    void *field_10;
    void *field_14;
    void *field_18;
};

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
    ELEMENT_TYPE_CMOD_REQD = 0x1f,
    ELEMENT_TYPE_CMOD_OPT = 0x20,
    ELEMENT_TYPE_INTERNAL = 0x21,
    ELEMENT_TYPE_SENTINEL = 0x41,
};

unsigned long __fastcall IMetaCopySigModifier(tagCILMETASCOPE *, tagCILMETASCOPE *,
    const unsigned char *, const unsigned char *, unsigned long, unsigned long *);
unsigned long __fastcall IMetaCopyElementType(tagCILMETASCOPE *, tagCILMETASCOPE *,
    const unsigned char *, const unsigned char *, unsigned long, unsigned long *, CorElementType *);
unsigned long __fastcall IMetaCopySubSignature(tagCILMETASCOPE *, tagCILMETASCOPE *,
    const unsigned char *, const unsigned char *, unsigned long, unsigned long *);
unsigned long __fastcall IMetaCopySigToken(tagCILMETASCOPE *, tagCILMETASCOPE *,
    const unsigned char *, const unsigned char *, unsigned long, unsigned long *);
unsigned long __fastcall CorSigUncompressData(const unsigned char *, unsigned long *);
unsigned long __fastcall CorSigUncompressSignedInt(const unsigned char *, int *);

extern "C" void * __cdecl memcpy(void *, const void *, unsigned int);
__declspec(noreturn) void __fastcall assert(const unsigned short *, int);
