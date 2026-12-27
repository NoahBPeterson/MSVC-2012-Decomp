// Extract the language of a scope through its module import at +0x28.
// build: /GS /Zc:wchar_t-
struct _GUID {
    unsigned long Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char Data4[8];
};

// The import at scope+0x28: slot 4 yields the object b, whose slot 5 fills
// the GUID and whose slot 2 releases it. Slot names are read off the offsets.
struct IMDGuidImport {
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual int __stdcall ReleaseStub() = 0;
    virtual void vf3() = 0;
    virtual int __stdcall GetObjectStub(int, void **, void **) = 0;
    virtual int __stdcall GetGuidStub(void *) = 0;
};

struct tagCILMETASCOPE {
    unsigned char field_0[0x28];
    IMDGuidImport *import;
};

void __fastcall assert(const unsigned short *, int);
int __fastcall IMetaMapGuidToLanguage(_GUID *);

// @ 0x101efb00 exact
int __fastcall IMetaExtractLanguage(tagCILMETASCOPE *scope)
{
    _GUID guid;
    // The first out-slot is the second word of the frame pair the call uses.
    void *slots[2];
    slots[1] = 0;
    IMDGuidImport *object = 0;
    IMDGuidImport *iface = scope->import;
    if (iface && iface->GetObjectStub(1, &slots[1], (void **)&object) >= 0 && object) {
        if (object->GetGuidStub(&guid) >= 0) {
            object->ReleaseStub();
            return IMetaMapGuidToLanguage(&guid);
        }
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\imeta.cpp", 0x160f);
    }
    return 15;
}
