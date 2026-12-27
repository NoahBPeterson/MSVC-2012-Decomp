// build: /Zc:wchar_t-
// Copies a signature's modifiers and the element type after them, and says how many bytes that read.
struct IMetaDataImport {
    virtual long __stdcall slot0() = 0;
    virtual long __stdcall slot1() = 0;
    virtual long __stdcall slot2() = 0;
    virtual long __stdcall slot3() = 0;
    virtual long __stdcall slot4() = 0;
    virtual long __stdcall slot5() = 0;
    virtual long __stdcall slot6() = 0;
    virtual long __stdcall slot7() = 0;
    virtual long __stdcall slot8() = 0;
    virtual long __stdcall slot9() = 0;
    virtual long __stdcall slot10() = 0;
    virtual long __stdcall slot11() = 0;
    virtual long __stdcall GetTypeDefProps(unsigned type, unsigned short *name, unsigned long size, unsigned long *length, unsigned long *flags, unsigned *base) = 0;
    virtual long __stdcall slot13() = 0;
    virtual long __stdcall slot14() = 0;
    virtual long __stdcall slot15() = 0;
    virtual long __stdcall slot16() = 0;
    virtual long __stdcall slot17() = 0;
    virtual long __stdcall slot18() = 0;
    virtual long __stdcall slot19() = 0;
    virtual long __stdcall slot20() = 0;
    virtual long __stdcall slot21() = 0;
    virtual long __stdcall slot22() = 0;
    virtual long __stdcall EnumMemberRefs(void **enumeration, unsigned parent, unsigned *refs, unsigned long size, unsigned long *count) = 0;
    virtual long __stdcall slot24() = 0;
    virtual long __stdcall slot25() = 0;
    virtual long __stdcall slot26() = 0;
    virtual long __stdcall slot27() = 0;
    virtual long __stdcall slot28() = 0;
    virtual long __stdcall slot29() = 0;
    virtual long __stdcall slot30() = 0;
    virtual long __stdcall GetMemberRefProps(unsigned ref, unsigned *type, unsigned short *name, unsigned long size, unsigned long *length, const unsigned char **signature, unsigned long *signatureSize) = 0;
    virtual long __stdcall slot32() = 0;
    virtual long __stdcall slot33() = 0;
    virtual long __stdcall slot34() = 0;
    virtual long __stdcall slot35() = 0;
    virtual long __stdcall slot36() = 0;
    virtual long __stdcall slot37() = 0;
    virtual long __stdcall slot38() = 0;
    virtual long __stdcall slot39() = 0;
    virtual long __stdcall slot40() = 0;
    virtual long __stdcall slot41() = 0;
    virtual long __stdcall slot42() = 0;
    virtual long __stdcall slot43() = 0;
    virtual long __stdcall GetTypeSpecFromToken(unsigned spec, const unsigned char **signature, unsigned long *size) = 0;
    virtual long __stdcall slot45() = 0;
    virtual long __stdcall slot46() = 0;
    virtual long __stdcall slot47() = 0;
    virtual long __stdcall slot48() = 0;
    virtual long __stdcall slot49() = 0;
    virtual long __stdcall slot50() = 0;
    virtual long __stdcall slot51() = 0;
    virtual long __stdcall slot52() = 0;
    virtual long __stdcall slot53() = 0;
    virtual long __stdcall slot54() = 0;
    virtual long __stdcall slot55() = 0;
    virtual long __stdcall slot56() = 0;
    virtual long __stdcall GetFieldProps(unsigned field, unsigned *type, unsigned short *name, unsigned long size, unsigned long *length, unsigned long *flags, const unsigned char **signature, unsigned long *signatureSize, unsigned long *elementType, const void **value, unsigned long *valueLength) = 0;
};
struct IMetaDataEmit {
    virtual long __stdcall slot0() = 0;
    virtual long __stdcall slot1() = 0;
    virtual long __stdcall slot2() = 0;
    virtual long __stdcall slot3() = 0;
    virtual long __stdcall slot4() = 0;
    virtual long __stdcall slot5() = 0;
    virtual long __stdcall slot6() = 0;
    virtual long __stdcall slot7() = 0;
    virtual long __stdcall slot8() = 0;
    virtual long __stdcall slot9() = 0;
    virtual long __stdcall DefineMethod(unsigned type, const unsigned short *name, unsigned long flags, const unsigned char *signature, unsigned long size, unsigned long address, unsigned long implementationFlags, unsigned *method) = 0;
    virtual long __stdcall slot11() = 0;
    virtual long __stdcall slot12() = 0;
    virtual long __stdcall slot13() = 0;
    virtual long __stdcall DefineMemberRef(unsigned parent, const unsigned short *name, const unsigned char *signature, unsigned long size, unsigned *ref) = 0;
    virtual long __stdcall slot15() = 0;
    virtual long __stdcall slot16() = 0;
    virtual long __stdcall slot17() = 0;
    virtual long __stdcall slot18() = 0;
    virtual long __stdcall slot19() = 0;
    virtual long __stdcall slot20() = 0;
    virtual long __stdcall slot21() = 0;
    virtual long __stdcall slot22() = 0;
    virtual long __stdcall slot23() = 0;
    virtual long __stdcall slot24() = 0;
    virtual long __stdcall SetParent(unsigned ref, unsigned parent) = 0;
    virtual long __stdcall slot26() = 0;
    virtual long __stdcall slot27() = 0;
    virtual long __stdcall slot28() = 0;
    virtual long __stdcall DeleteToken(unsigned token) = 0;
};
struct tagCILMETASCOPE {
    char field_0[0x18];
    IMetaDataImport *import;
    IMetaDataEmit *emit;
};
__declspec(noreturn) void assert(const unsigned short *file, int line);
extern "C" void *__cdecl memcpy(void *, const void *, unsigned);

enum CorElementType { ELEMENT_NONE };
unsigned long IMetaCopySigModifier(tagCILMETASCOPE *from, tagCILMETASCOPE *to, const unsigned char *signature, const unsigned char *out, unsigned long size, unsigned long *used);
unsigned long CorSigUncompressData(const unsigned char *data, unsigned long *value);
// @ 0x101ee860 forced frame align pad; prio _signature$1 first
unsigned long IMetaCopyElementType(tagCILMETASCOPE *from, tagCILMETASCOPE *to, const unsigned char *signature, const unsigned char *out, unsigned long size, unsigned long *used, CorElementType *type)
{
    unsigned long read = IMetaCopySigModifier(from, to, signature, out, size, used);
    signature += read;
    unsigned long length = CorSigUncompressData(signature, (unsigned long *)type);
    unsigned long at = *used;
    memcpy((unsigned char *)out + at, signature, length);
    read += length;
    *used = at + length;
    if (read > size)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\imeta.cpp", 0xae5);
    return read;
}
