// build: /Zc:wchar_t-
// Prints the directives that open a segment, after those that close the one before.
#include <intrin.h>
int __cdecl LiPrint(const char *format, ...);
extern const char szNewline[];
class TupleType {
public:
    unsigned bits;
};
struct tagMOD;
#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0;
    const char *name;               // 0x04
    tagMOD *module;                 // 0x08
    char field_c[0xc];
    int offset;                     // 0x18
    unsigned long typeSize;         // 0x1c
    unsigned flags;                 // 0x20
    char field_24[0x10];
    unsigned char storage;          // 0x34
    unsigned char field_35;
    unsigned char field_36;
    char field_37[4];
    union { unsigned bits; struct { unsigned short field_3b; unsigned short isAlias : 1, : 15; }; }; // 0x3b
    union { unsigned long size; unsigned char field_3f; }; // 0x3f
    char field_43[8];
    signed char segmentKind;        // 0x4b
    char field_4c[0x10];
    unsigned long target;           // 0x5c
};
struct tagSEGSYMBOL {
    char field_0[0x3f];
    int size;                       // 0x3f
    char field_43[8];
    signed char kind;               // 0x4b
    char field_4c[0x12];
    tagSYMBOL *parent;              // 0x5e
    unsigned char selection;        // 0x62
};
#pragma pack(pop)
struct ThreadState {
    char field_0[0x989c];
    tagSYMBOL *segment;             // 0x989c
    int column;                     // 0x98a0
    char field_98a4[0x440c];
    int line;                       // 0xdcb0
};
extern __declspec(thread) ThreadState tls_0;

__declspec(noreturn) void assert(const unsigned short *file, int line);
tagSYMBOL *LiPrintSegEnd(tagSYMBOL *sym);
unsigned char LiFSetNewFile();
const char *WvmMdGetSegDirective(tagSYMBOL *sym);
char *list_segnamestring(tagSYMBOL *sym);
char *LiComdatAttrib(unsigned char selection);
void LiPrintFeSym(tagSYMBOL *sym);
#include "accessors.h"
CHECKED_READ(segment)
// @ 0x101f5af0 forced 0,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,24,20,21,22,23,1; reg t366 edx
tagSYMBOL *WvmMdPrintSegDef(tagSYMBOL *sym, int unused)
{
    if (!sym)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\mdlistw.c", 0x2f5);
    if (sym != tls_0.segment) {
        tls_0.segment = LiPrintSegEnd(Read_segment(&tls_0));
        tagSEGSYMBOL *segment = (tagSEGSYMBOL *)sym;
        const char *directive;
        switch (segment->kind) {
        case 7: {
            tagSYMBOL *owner = segment->selection == 5 || segment->selection == 8 ? sym : segment->parent;
            if (tls_0.line)
                LiFSetNewFile();
            directive = WvmMdGetSegDirective(owner);
            if (directive)
                tls_0.column += LiPrint("\t%s", directive);
            tls_0.column += LiPrint("\t%s", list_segnamestring(owner));
            _ReadWriteBarrier();
            tls_0.column = 0;
            LiPrint(szNewline);
            tls_0.column += LiPrint("\t.comdat\t%s, ", LiComdatAttrib(segment->selection));
            if (segment->selection != 8)
                tls_0.column += LiPrint("%s", list_segnamestring(segment->selection == 5 ? segment->parent : sym));
            else
                LiPrintFeSym(segment->parent);
            tls_0.column = 0;
            LiPrint(szNewline);
            break;
        }
        case 6:
            segment->size = 0;
        default:
            directive = WvmMdGetSegDirective(sym);
            if (directive)
                tls_0.column += LiPrint("\t%s", directive);
            LiPrint("\t%s", list_segnamestring(sym));
            tls_0.column = 0;
            LiPrint(szNewline);
        }
    }
    return sym;
}
