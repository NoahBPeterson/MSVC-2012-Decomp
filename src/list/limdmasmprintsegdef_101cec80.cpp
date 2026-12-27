// Opening a segment in the assembly listing.
#include "context.h"

#pragma pack(push, 1)
struct tagSYMBOL {                                  // here always a segment
    char pad_0[4];
    char *name;                                     // +4, null for a COMDAT without a name
    char pad_8[0x3b - 8];
    char *className;                                // +0x3b
    int pos;                                        // +0x3f, how much of the segment is listed
    unsigned align;                                 // +0x43
    char pad_47[4];
    signed char combine;                            // +0x4b
    char pad_4c[0x5e - 0x4c];
    tagSYMBOL *associated;                          // +0x5e
    unsigned char selection;                        // +0x62, how the linker picks among COMDATs
};
#pragma pack(pop)

struct tagListFuncTable {
    char pad_0[0x20];
    void (*printSegDef)(tagSYMBOL *segment, const char *combine, int flag);
};

__declspec(noreturn) void assert(const unsigned short *file, int line);
int __cdecl LiPrint(const char *format, ...);
void LiStartComment();
unsigned char LiFSetNewFile();
char *LiAlignToSz(int align);
char *MdGetSegName(tagSYMBOL *segment);
tagSYMBOL *LiPrintSegEnd(tagSYMBOL *segment);

extern const char szNewline[];

// The __assume, which always holds, makes the compiler read the variable again for the call after the test.
static __forceinline tagSYMBOL *CurrentSegment()
{
    tagSYMBOL **current = &tlsContext.segment;
    __assume(current != 0);
    return *current;
}

// Opens the segment in the listing unless it is the current one.
// @ 0x101cec80 forced 0,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,23,24,19,20,21,22,1; reg t344 esi
tagSYMBOL *LiMdMasmPrintSegDef(tagSYMBOL *segment, int flag)
{
    if (!segment)
        assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\list.c", 0x9cc);
    if (segment != CurrentSegment()) {
        tlsContext.segment = LiPrintSegEnd(tlsContext.segment);
        switch (segment->combine) {
        case 0:
            tlsContext.tls_98a4->printSegDef(segment, "", flag);
            break;
        case 2:
            tlsContext.tls_98a4->printSegDef(segment, " PUBLIC", flag);
            break;
        case 6:
            segment->pos = 0;
            tlsContext.tls_98a4->printSegDef(segment, " COMMON", flag);
            break;
        default:
            ;                                       // an empty statement: the switch still counts down to 7
        case 7: {                                   // a COMDAT
            tagSYMBOL *leader;
            if (segment->selection != 5 && segment->selection != 8)
                leader = segment->associated;
            else
                leader = segment;
            LiStartComment();
            if (!segment->name)
                tlsContext.column += LiPrint("\tCOMDAT\n");
            else
                tlsContext.column += LiPrint("\tCOMDAT %s\n", MdGetSegName(segment));
            if (tlsContext.sourceLine)
                LiFSetNewFile();
            tlsContext.column += LiPrint("%s\tSEGMENT", MdGetSegName(leader));
            if (flag)
                tlsContext.column += LiPrint("\t%s%s '%s'",
                                    LiAlignToSz(((unsigned &)tlsContext.default_align) > leader->align ? ((unsigned &)tlsContext.default_align) : leader->align), " PUBLIC",
                                    leader->className);
            break;
        }
        }
        tlsContext.column = 0;
        LiPrint(szNewline);
    }
    return segment;
}
