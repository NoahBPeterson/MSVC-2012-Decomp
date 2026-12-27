// The metadata interfaces that imeta.obj calls, in the order of their public documentation (IMetaDataImport2,
// IMetaDataEmit, IMetaDataAssemblyImport). Methods nobody calls here are only place holders.
#pragma once
#include "access.h"

struct tagCORSIG;
struct IMetaDataImport2;
struct IMetaDataEmit;
struct _GUID;
typedef void *HCORENUM;

#define SLOT(n) virtual long __stdcall slot_##n() = 0;
struct IUnknownBase {
    virtual long __stdcall QueryInterface(const _GUID &iid, void **out) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

struct IMetaDataImport2 : IUnknownBase {
    virtual void __stdcall CloseEnum(HCORENUM) = 0;
    SLOT(4) SLOT(5)
    virtual long __stdcall EnumTypeDefs(HCORENUM *, unsigned *types, unsigned long max, unsigned long *count) = 0;
    SLOT(7) SLOT(8)
    virtual long __stdcall FindTypeDefByName(const unsigned short *name, unsigned enclosing, unsigned *type) = 0;
    SLOT(10) SLOT(11)
    virtual long __stdcall GetTypeDefProps(unsigned type, unsigned short *name, unsigned long max, unsigned long *length,
                                           unsigned long *flags, unsigned *extends) = 0;
    SLOT(13)
    virtual long __stdcall GetTypeRefProps(unsigned ref, unsigned *scope, unsigned short *name, unsigned long max,
                                           unsigned long *length) = 0;
    SLOT(15) SLOT(16) SLOT(17)
    virtual long __stdcall EnumMethods(HCORENUM *, unsigned type, unsigned *methods, unsigned long max,
                                       unsigned long *count) = 0;
    SLOT(19)
    virtual long __stdcall EnumFields(HCORENUM *, unsigned type, unsigned *fields, unsigned long max,
                                      unsigned long *count) = 0;
    SLOT(21) SLOT(22)
    virtual long __stdcall EnumMemberRefs(HCORENUM *, unsigned parent, unsigned *refs, unsigned long max,
                                          unsigned long *count) = 0;
    SLOT(24) SLOT(25)
    virtual long __stdcall FindMember(unsigned type, const unsigned short *name, const unsigned char *sig,
                                      unsigned long sigSize, unsigned *member) = 0;
    SLOT(27) SLOT(28)
    virtual long __stdcall FindMemberRef(unsigned type, const unsigned short *name, const unsigned char *sig,
                                         unsigned long sigSize, unsigned *member) = 0;
    virtual long __stdcall GetMethodProps(unsigned method, unsigned *type, unsigned short *name, unsigned long max,
                                          unsigned long *length, unsigned long *flags, const unsigned char **sig,
                                          unsigned long *sigSize, unsigned long *rva, unsigned long *implFlags) = 0;
    virtual long __stdcall GetMemberRefProps(unsigned ref, unsigned *parent, unsigned short *name, unsigned long max,
                                             unsigned long *length, const unsigned char **sig,
                                             unsigned long *sigSize) = 0;
    SLOT(32) SLOT(33) SLOT(34) SLOT(35) SLOT(36)
    virtual long __stdcall GetClassLayout(unsigned type, unsigned long *pack, void *offsets, unsigned long max,
                                          unsigned long *count, unsigned long *size) = 0;
    SLOT(38) SLOT(39) SLOT(40)
    virtual long __stdcall GetSigFromToken(unsigned token, const unsigned char **sig, unsigned long *sigSize) = 0;
    virtual long __stdcall GetModuleRefProps(unsigned module, unsigned short *name, unsigned long max,
                                             unsigned long *length) = 0;
    SLOT(43)
    virtual long __stdcall GetTypeSpecFromToken(unsigned spec, const unsigned char **sig, unsigned long *sigSize) = 0;
    virtual long __stdcall GetNameFromToken(unsigned token, const char **name) = 0;
    SLOT(46) SLOT(47) SLOT(48) SLOT(49) SLOT(50) SLOT(51) SLOT(52) SLOT(53) SLOT(54) SLOT(55)
    virtual long __stdcall GetMemberProps(unsigned member, unsigned *type, unsigned short *name, unsigned long max,
                                          unsigned long *length, unsigned long *flags, const unsigned char **sig,
                                          unsigned long *sigSize, unsigned long *rva, unsigned long *implFlags,
                                          unsigned long *valueType, const void **value,
                                          unsigned long *valueLength) = 0;
    virtual long __stdcall GetFieldProps(unsigned field, unsigned *type, unsigned short *name, unsigned long max,
                                         unsigned long *length, unsigned long *flags, const unsigned char **sig,
                                         unsigned long *sigSize, unsigned long *valueType, const void **value,
                                         unsigned long *valueLength) = 0;
    SLOT(58) SLOT(59)
    virtual long __stdcall GetCustomAttributeByName(unsigned token, const unsigned short *name, const void **data,
                                                    unsigned long *size) = 0;
    SLOT(61)
    virtual long __stdcall GetNestedClassProps(unsigned type, unsigned *enclosing) = 0;
    SLOT(63) SLOT(64) SLOT(65) SLOT(66)
    virtual long __stdcall GetMethodSpecProps(unsigned spec, unsigned *method, const unsigned char **sig,
                                              unsigned long *sigSize) = 0;
};

struct IMetaDataEmit : IUnknownBase {
    SLOT(3) SLOT(4) SLOT(5) SLOT(6)
    virtual long __stdcall DefineTypeDef(const unsigned short *name, unsigned long flags, unsigned extends,
                                         unsigned *implements, unsigned *type) = 0;
    SLOT(8) SLOT(9)
    virtual long __stdcall DefineMethod(unsigned type, const unsigned short *name, unsigned long flags,
                                        const unsigned char *sig, unsigned long sigSize, unsigned long rva,
                                        unsigned long implFlags, unsigned *method) = 0;
    SLOT(11)
    virtual long __stdcall DefineTypeRefByName(unsigned scope, const unsigned short *name, unsigned *ref) = 0;
    virtual long __stdcall DefineImportType(void *assemblyImport, const void *hash, unsigned long hashSize,
                                            IMetaDataImport2 *import, unsigned type, void *assemblyEmit,
                                            unsigned *ref) = 0;
    virtual long __stdcall DefineMemberRef(unsigned scope, const unsigned short *name, const unsigned char *sig,
                                           unsigned long sigSize, unsigned *ref) = 0;
    SLOT(15) SLOT(16)
    virtual long __stdcall SetClassLayout(unsigned type, unsigned long pack, void *offsets, unsigned long size) = 0;
    SLOT(18) SLOT(19) SLOT(20) SLOT(21) SLOT(22) SLOT(23)
    virtual long __stdcall DefineModuleRef(const unsigned short *name, unsigned *ref) = 0;
    virtual long __stdcall SetParent(unsigned ref, unsigned parent) = 0;
    SLOT(26) SLOT(27) SLOT(28)
    virtual long __stdcall DeleteToken(unsigned token) = 0;
    SLOT(30) SLOT(31) SLOT(32) SLOT(33) SLOT(34) SLOT(35) SLOT(36)
    virtual long __stdcall DefineCustomAttribute(unsigned owner, unsigned constructor, const void *data,
                                                 unsigned long size, unsigned *attribute) = 0;
    SLOT(38) SLOT(39) SLOT(40) SLOT(41) SLOT(42) SLOT(43) SLOT(44) SLOT(45) SLOT(46) SLOT(47) SLOT(48) SLOT(49)
    SLOT(50) SLOT(51)
    virtual long __stdcall DefineMethodSpec(unsigned method, const unsigned char *sig, unsigned long sigSize,
                                            unsigned *spec) = 0;
};

struct ASSEMBLYMETADATA {
    unsigned short major, minor, build, revision;
    unsigned short *locale;                     // 0x08
    unsigned long localeSize;                   // 0x0c: in characters
    void *processors;
    unsigned long processorCount;
    void *systems;
    unsigned long systemCount;                  // 0x1c
};

struct IMetaDataAssemblyImport : IUnknownBase {
    SLOT(3)
    virtual long __stdcall GetAssemblyRefProps(unsigned ref, const void **key, unsigned long *keySize,
                                               unsigned short *name, unsigned long max, unsigned long *length,
                                               ASSEMBLYMETADATA *data, const void **hash, unsigned long *hashSize,
                                               unsigned long *flags) = 0;
    SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9) SLOT(10) SLOT(11)
    virtual long __stdcall GetAssemblyFromScope(unsigned *assembly) = 0;
};

struct IMetaDataAssemblyEmit : IUnknownBase {
    SLOT(3)
    virtual long __stdcall DefineAssemblyRef(const void *key, unsigned long keySize, const unsigned short *name,
                                             const ASSEMBLYMETADATA *data, const void *hash, unsigned long hashSize,
                                             unsigned long flags, unsigned *ref) = 0;
};
#undef SLOT

struct ISymUnmanagedReader : IUnknownBase {};
struct ISymUnmanagedBinder : IUnknownBase {
    virtual long __stdcall GetReaderForFile(IUnknownBase *importer, const unsigned short *fileName,
                                            const unsigned short *searchPath, ISymUnmanagedReader **reader) = 0;
};

struct tagCILMETASCOPE {
    char field_0[0x18];
    IMetaDataImport2 *import;                   // 0x18
    IMetaDataEmit *emit;                        // 0x1c
    IMetaDataAssemblyImport *assemblyImport;    // 0x20
    IMetaDataAssemblyEmit *assemblyEmit;        // 0x24
    ISymUnmanagedReader *symbolReader;          // 0x28
    unsigned mscorlib;                          // 0x2c
    unsigned char flags;                        // 0x30
};

// A signature: its size, then its bytes.
struct tagCORSIG {
    unsigned long size;
    unsigned char data[1];
};

// The kind of a token is its high byte.
enum TokenKind {
    TK_TypeRef = 0x01000000,
    TK_TypeDef = 0x02000000,
    TK_FieldDef = 0x04000000,
    TK_MethodDef = 0x06000000,
    TK_MemberRef = 0x0a000000,
    TK_TypeSpec = 0x1b000000,
    TK_AssemblyRef = 0x23000000,
    TK_MethodSpec = 0x2b000000
};
#define TokenKindOf(token) ((token) & 0xff000000)
#define TokenIsNil(token) (((token) & 0xffffff) == 0)

enum CorElementType {
    ELEMENT_TYPE_VALUETYPE = 0x11,
    ELEMENT_TYPE_ARRAY = 0x14,
    ELEMENT_TYPE_GENERICINST = 0x15,
    ELEMENT_TYPE_CMOD_REQD = 0x1f,
    ELEMENT_TYPE_CMOD_OPT = 0x20,
    ELEMENT_TYPE_SENTINEL = 0x41
};

#define IMETA_FILE L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\imeta.cpp"
// Not declared noreturn: the original keeps the calls in line, and what follows them has no int3 in front.
void assert(const unsigned short *file, int line);
__declspec(noreturn) void __cdecl fatal(int, ...);
// The call stands in the else branch: written as `if (!(ok))`, the failure code comes out in other places.
#define VERIFY_AT(line, ok) if (ok) ; else { assert(IMETA_FILE, line); __assume(0); }

extern "C" void *__cdecl memcpy(void *, const void *, unsigned);
char *getmem(unsigned pool, unsigned size);
extern AccessControlled<int, ValidateNoWorkerWrite> g_103f9990;                          // generics are not supported here

unsigned long CorSigUncompressData(const unsigned char *sig, unsigned long *data);
unsigned long CorSigUncompressToken(const unsigned char *sig, unsigned *token);
unsigned long CorSigCompressData(unsigned long data, void *out);
unsigned long IMetaSkipSigModifier(const unsigned char *sig, unsigned long size);
unsigned IMetaGetClassFromMember(tagCILMETASCOPE *, unsigned member);
unsigned IMetaResolveTypeRef(tagCILMETASCOPE *, unsigned ref, tagCILMETASCOPE *);
int IMetaConvertCorElemType(tagCILMETASCOPE *, const unsigned char *sig, unsigned long size, unsigned *type,
                            unsigned *bytes, int *);
unsigned long IMetaGetTypeSig(const unsigned char *sig, unsigned long size, tagCORSIG **out, int pool);
