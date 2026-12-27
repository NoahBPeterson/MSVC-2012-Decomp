// The objects that DllGetObjHandler gives the linker a handler for.
struct _GUID {
    unsigned long Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char Data4[8];
};
extern const _GUID g_1000163c, g_1000164c;

// {0CB3FE38-D9A5-4DAB-AC9B-D6B6222653C2}: those made with /GL (src/coffemit/object_ids.cpp)
// @ 0x1000163c data
const _GUID g_1000163c = { 0x0cb3fe38, 0xd9a5, 0x4dab, { 0xac, 0x9b, 0xd6, 0xb6, 0x22, 0x26, 0x53, 0xc2 } };

// @ 0x1000164c data
const _GUID g_1000164c = { 0x02292000, 0, 0, { 0 } };
