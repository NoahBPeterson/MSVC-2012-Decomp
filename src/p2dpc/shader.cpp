struct ID3D10Blob;
struct callStubInfo *__fastcall sub_102342d0();

struct VObj {
    virtual void __stdcall v0();
    virtual void __stdcall v1();
    virtual void __stdcall v2();
    virtual void __stdcall v3();
    virtual unsigned __stdcall v4();
};

struct GetterResult {
    char pad_0[0x20];
    void *field_20;
    char pad_24[0x18];
    void *field_3c;
    char pad_40[0x18];
    VObj *field_58;
};

class ShaderDescriptor {
public:
    unsigned field_0;
    char pad_4[0x10];
    void *field_14;
    unsigned field_18;
    unsigned field_1c;
    void *field_20;
private:
    void Init();
    void SetShaderProperties(ID3D10Blob *p);
};

// @ 0x10234420 exact
void ShaderDescriptor::Init()
{
    field_0 = 1;
    GetterResult *g = (GetterResult *)sub_102342d0();
    field_14 = g->field_20;
    // Virtual call on a fresh getter result (keeps the vtable load in edx, as the original).
    unsigned r = ((GetterResult *)sub_102342d0())->field_58->v4();
    field_1c = 0;
    field_18 = r;
    g = (GetterResult *)sub_102342d0();
    field_20 = g->field_3c;
    g = (GetterResult *)sub_102342d0();
    SetShaderProperties((ID3D10Blob *)g->field_58);
}
