// build: /GS /Zc:wchar_t-
// Writes a section's header to the object file; a long name goes into the string table.
typedef struct _iobuf FILE;
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<_iobuf *, ValidateNoWorkerWrite> g_103e6fa8;
extern AccessControlled<void (__fastcall *)(int, const unsigned short *, int), ValidateNoWorkerWrite> g_103e6fb8;
extern "C" __declspec(dllimport) unsigned __cdecl fwrite(const void *, unsigned, unsigned, FILE *);
extern "C" __declspec(dllimport) void *__cdecl memcpy(void *, const void *, unsigned);
extern "C" unsigned __cdecl strlen(const char *);
#pragma intrinsic(strlen)
unsigned long CoffAddString(char *, int);
unsigned long CoffEmitString(int);
int our_ltoa(long number, char *out, int capacity, int radix);
struct tagCOFF_VIRTSECT {
    int field_0;
    char *name;
    unsigned long flags;
};
struct tagCOFF_PHYSSECT {
    int field_0;
    tagCOFF_VIRTSECT *section;
    int field_8;
    int field_c;
    unsigned long size;
    unsigned long field_14;
    unsigned long field_18;
    unsigned long position;
    unsigned long relocPosition;
    int field_24;
    int field_28;
    unsigned long relocations;
};
struct SectionHeader {
    char name[8];
    unsigned long virtualSize;
    unsigned long virtualAddress;
    unsigned long size;
    unsigned long position;
    unsigned long relocPosition;
    unsigned long linePosition;
    unsigned short relocations;
    unsigned short lines;
    unsigned long flags;
};
// @ 0x100f6b90 forced 0,1,2,3,6,9,10,12,14,16,4,5,7,11,13/8,15; conv ?our_ltoa@@YIHJPADHH@Z dead=3; frame align on
void SectionWrite(tagCOFF_PHYSSECT *physical)
{
    SectionHeader header;
    tagCOFF_VIRTSECT *section = physical->section;
    char *name = section->name;
    ((int *)header.name)[0] = 0;
    ((int *)header.name)[1] = 0;
    int length = strlen(name);
    if (length < 9)
        memcpy(header.name, name, length);
    else {
        header.name[0] = '/';
        unsigned long offset = CoffEmitString(CoffAddString(name, length));
        if (offset < 10000000) {
            char digits[8];
            ((int *)digits)[0] = 0;
            ((int *)digits)[1] = 0;
            our_ltoa(offset, digits, 8, 10);
            memcpy(header.name + 1, digits, 7);
        } else {
            header.name[1] = '/';
            for (int i = 5; i >= 0; i--) {
                header.name[2 + i] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"[offset & 0x3f];
                offset >>= 6;
            }
        }
    }
    header.virtualAddress = physical->field_14;
    header.virtualSize = physical->field_18;
    header.size = physical->size;
    header.position = physical->position;
    header.relocPosition = physical->relocPosition;
    header.linePosition = 0;
    header.relocations = (unsigned short)(physical->relocations < 0xffff ? physical->relocations : 0xffff);
    header.lines = 0;
    header.flags = section->flags;
    if (physical->relocations >= 0xffff)
        header.flags |= 0x1000000;
    if (fwrite(&header, sizeof(header), 1, ((FILE *)g_103e6fa8.value)) != 1)
        g_103e6fb8.value(14, L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\coffemit.c", 0xa65);
}
