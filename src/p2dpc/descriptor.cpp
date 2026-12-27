// Shader descriptor helpers.
struct callStubInfo;
callStubInfo *__fastcall sub_102342d0();         // the stub that is compiled now
extern char *__fastcall getmem(unsigned pool, unsigned size);

struct ShaderDescriptor {
private:
    static unsigned int __fastcall GetDescriptorSize(unsigned int kind);
    void Init();
public:
    static ShaderDescriptor *__fastcall CreateDescriptor();
};

struct Desc { char bytes[0x40]; };

// @ 0x10234110 exact
unsigned int __fastcall ShaderDescriptor::GetDescriptorSize(unsigned int n)
{
    unsigned int size = n * 4 + 0x24;
    if (*(int *)((char *)sub_102342d0() + 0x20))
        size += n * 4;
    return size;
}

// @ 0x1022c930 exact
ShaderDescriptor *__fastcall ShaderDescriptor::CreateDescriptor()
{
    Desc *d = (Desc *)sub_102342d0();
    unsigned int size = ShaderDescriptor::GetDescriptorSize(*(unsigned int *)((char *)d + 0x3c));
    ShaderDescriptor *p = (ShaderDescriptor *)getmem(0, size);
    p->Init();
    return p;
}
