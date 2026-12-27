// build: /Zc:wchar_t-
// @ 0x1013d790 forced 0,1,10/2,3,4,5,6,7,8,9; slot sig -4; slot cb -8; slot off -12
// oograph.obj: the parent token of a generic-instance typespec.
// Returns 0 when the parent is a typedef/typeref (usable), 1 when the spec is
// not a generic instance or has no such parent, negative on COM failure.
struct IMetaDataImport2;

enum CorElementType { ELEMENT_TYPE_GENERICINST = 0x15 };

CorElementType IMetaPeekElementType(const unsigned char *sig, unsigned long length, unsigned long *offset);
unsigned long CorSigUncompressToken(const unsigned char *sig, unsigned int *token);

void __fastcall assert(const unsigned short *text, int line);

struct IMetaDataImport2Vtbl {
    void *slot[12];
    long (__stdcall *GetTypeDefProps)(IMetaDataImport2 *, unsigned, void *, void *, void *, unsigned long *, void *);
    void *slot13[31];
    long (__stdcall *GetTypeSpecFromToken)(IMetaDataImport2 *, unsigned, const unsigned char **, unsigned long *);
};

struct IMetaDataImport2 {
    IMetaDataImport2Vtbl *vptr;
};

long __fastcall ooParentFromTypeSpec(IMetaDataImport2 *imd, unsigned token, unsigned long *flagsOut, unsigned *parent)
{
    unsigned long off;
    unsigned long cb;
    const unsigned char *sig;

    imd->vptr->GetTypeSpecFromToken(imd, token, &sig, &cb);
    CorElementType type = IMetaPeekElementType(sig, cb, &off);
    unsigned long next = off + 1;
    if (type != ELEMENT_TYPE_GENERICINST)
        return 1;
    IMetaPeekElementType(sig + next, cb - next, &off);
    next += off + 1;
    CorSigUncompressToken(sig + next, parent);
    long result = 0;
    if ((*parent & 0xff000000) != 0x1000000) {
        if (imd->vptr->GetTypeDefProps(imd, *parent, 0, 0, 0, flagsOut, 0) < 0)
            {
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\oograph.cpp", 0x21b);
            __assume(0);
        }
    } else
        *flagsOut = 0;
    if ((*parent & 0xff000000) != 0x1000000 && (*parent & 0xff000000) != 0x2000000)
        result = 1;
    return result;
}
