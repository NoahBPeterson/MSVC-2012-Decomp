// How the metadata says by which algorithm the checksum of a source file was made (IMetaMapGuidToChksum).
// The two are published: the format of portable PDB files uses them as well.
struct _GUID {
    unsigned long Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char Data4[8];
};
extern "C" const _GUID g_10020be0, g_10020bf0;

// SHA-1
// @ 0x10020be0 data
const _GUID g_10020be0 = { 0xff1816ec, 0xaa5e, 0x4d10, { 0x87, 0xf7, 0x6f, 0x49, 0x63, 0x83, 0x34, 0x60 } };

// MD5
// @ 0x10020bf0 data
const _GUID g_10020bf0 = { 0x406ea660, 0x64cf, 0x4c82, { 0xb6, 0xf0, 0x42, 0xd4, 0x81, 0x72, 0xa7, 0x99 } };
