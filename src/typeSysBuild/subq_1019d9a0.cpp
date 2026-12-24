// The wide name of a CodeView type record: the record's leaf kind says where
// its name sits, and a pointer record names the type it refers to.
// build: /Oi
#include "type_builder.h"

namespace TypeSystem {

class LookupContextBase {
public:
    virtual const unsigned char *GetTypeRecord(unsigned index, int *size) = 0;
};

class LookupContext {
    unsigned short *GetTypeName(unsigned index);
public:
    int field_0;                 // 0x00
    int field_4;                 // 0x04
    LookupContextBase *records;  // 0x08
};

} // namespace TypeSystem

char *getmem(unsigned pool, unsigned size);
extern "C" unsigned short g_1002aaf8[4];
extern "C" {
__declspec(dllimport) int __cdecl wcscpy_s(unsigned short *, unsigned, const unsigned short *);
__declspec(dllimport) int __cdecl wcscat_s(unsigned short *, unsigned, const unsigned short *);
unsigned long __cdecl wcslen(const unsigned short *);
}

// @ 0x1019d9a0 forced 0,4,5,7,8,6/1,2,3; frame align pad+callee
unsigned short *TypeSystem::LookupContext::GetTypeName(unsigned index)
{
    int size;
    const unsigned char *record = records->GetTypeRecord(index, &size);
    // The end is stored before the leaf is read; the two cursor fields
    // follow it (the original's schedule).
    TRReader reader;
    reader.end = (const char *)record + size;
    int leaf = *(const unsigned short *)record;
    reader.start = (const char *)record;
    reader.cursor = (const char *)record;
    if (leaf == 0x1002) {
        unsigned short *name = GetTypeName(*(const unsigned long *)(record + 0xa));
        // Four extra characters hold the suffix appended below.
        unsigned total = wcslen(name) + 4;
        unsigned short *result = (unsigned short *)getmem(0x26, total * 2);
        wcscpy_s(result, total, name);
        wcscat_s(result, total, g_1002aaf8);
        return result;
    }
    if (leaf <= 0x1505) {
        reader.cursor = (const char *)record + 0x12;
        reader.ReadUnsigned();
        return reader.ReadString();
    }
    reader.cursor = (const char *)record + 0xa;
    reader.ReadUnsigned();
    return reader.ReadString();
}
