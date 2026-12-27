// HLSL bytecode emission for a function.
struct tagSYMBOL;
struct DATABUF;
struct tagFUNC {
    tagSYMBOL *symbol;
};

// The blob interface by vtable slot (cf. VObj in shader.cpp).
struct Blob {
    virtual void __stdcall v0();
    virtual void __stdcall v1();
    virtual void __stdcall v2();
    virtual void * __stdcall v3();
    virtual unsigned __stdcall v4();
};

struct callStubInfo {
    char pad_0[0x58];
    Blob *field_58;
};
callStubInfo *__fastcall sub_102342d0();
DATABUF *__fastcall sub_10236f60(tagSYMBOL *sym, int size);
void __fastcall sub_1022c8a0(tagSYMBOL *sym, DATABUF *buffer);
extern "C" void __fastcall DbgEmitDebugInfo(tagFUNC *func);

void __fastcall DPCGenerateDebugInfoForFunc(tagFUNC *func);

struct DATABUF {
    void __thiscall Write(const char *data, unsigned size);
};

extern __declspec(thread) int tls_1158c;
extern __declspec(thread) int tls_11590;

struct ShaderDescriptor {
public:
    static ShaderDescriptor *__fastcall CreateDescriptor();
private:
    static unsigned __fastcall GetDescriptorSize(unsigned kind);
    friend void __fastcall WriteHLSLByteCode(tagFUNC *func);
public:
    char pad_0[0x20];
    unsigned field_20;
};

// @ 0x10237c30 exact
void __fastcall WriteHLSLByteCode(tagFUNC *func)
{
    DPCGenerateDebugInfoForFunc(func);
    tagSYMBOL *symbol;
    Blob *blob = sub_102342d0()->field_58;
    unsigned blobSize = blob->v4();
    ShaderDescriptor *desc = ShaderDescriptor::CreateDescriptor();
    void *buffer = blob->v3();
    symbol = func->symbol;
    unsigned size = ShaderDescriptor::GetDescriptorSize(desc->field_20);
    DATABUF *buf = sub_10236f60(symbol, size + blobSize);
    buf->Write((const char *)desc, ShaderDescriptor::GetDescriptorSize(desc->field_20));
    buf->Write((const char *)buffer, blobSize);
    DbgEmitDebugInfo(func);
    sub_1022c8a0(symbol, buf);
    blob->v2();
    tls_1158c = 0;
    tls_11590 = 0;
}
