// build: /Zc:wchar_t-
// The name of a metadata scope and the import interface of one of its modules (imeta.obj).

struct IMetaDataImport2 {
    virtual long __stdcall QueryInterface() = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall slot_3() = 0;
    virtual long __stdcall slot_4() = 0;
    virtual long __stdcall slot_5() = 0;
    virtual long __stdcall slot_6() = 0;
    virtual long __stdcall slot_7() = 0;
    virtual long __stdcall slot_8() = 0;
    virtual long __stdcall slot_9() = 0;
    virtual long __stdcall GetScopeProps(unsigned short *name, unsigned long max, unsigned long *length,
                                         void *mvid) = 0;
};

// A further module of a multi-module assembly.
struct ImportNode {
    IMetaDataImport2 *import;    // 0x00
    int field_4;
    unsigned short *name;       // 0x08
    ImportNode *next;           // 0x0c
};

struct tagCILMETASCOPE {
    char field_0[0x14];
    ImportNode *others;         // 0x14
    IMetaDataImport2 *import;    // 0x18
};

char *getmem(unsigned pool, unsigned size);

// @ 0x1013c320 exact
unsigned short *sub_1013c320(IMetaDataImport2 *import)
{
    unsigned long length;
    import->GetScopeProps(0, 0, &length, 0);
    unsigned short *name = (unsigned short *)getmem(0x20, length * 2);
    import->GetScopeProps(name, length, &length, 0);
    return name;
}

// Module -1 is the one with the manifest, the others are numbered from 0.
// @ 0x1013ca50 forced 0,1,2/3,4,5,6,7
IMetaDataImport2 *sub_1013ca50(tagCILMETASCOPE *scope, unsigned long module)
{
    if (module == -1)
        return scope->import;
    ImportNode *node = scope->others;
    for (; node && module; --module)
        node = node->next;
    return node->import;
}
