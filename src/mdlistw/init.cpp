// Printing the names and contents of initialised data.
#include "fleet/mdlistw_s058.h"
#include "context.h"

// The running count of bytes emitted for a segment is kept in a header just past 0x3f.
#pragma pack(push, 1)
struct tagInitCount {
    char pad[0x3f];
    int count;
};
#pragma pack(pop)

// @ 0x101f54c0 exact
void __fastcall WvmMdPrintInitSymName(tagSYMBOL *sym, long value, tagSYMBOL *state, initil *init)
{
    LiPrintFeSym(sym);
    tlsContext.column += LiPrint(":");
    tagInitCount *count = (tagInitCount *)state;
    if (!value) {
        // Adding zero to the count is a no-op; the prints below only
        // run for a nonzero value, after which the count is updated.
        count->count += value;
        return;
    }
    tlsContext.column = 0;
    LiPrint(szNewline);
    LiSetColumn(8);
    tlsContext.column += LiPrint(".space");
    LiSetColumn(16);
    tlsContext.column += LiPrint("%d", value);
    count->count += value;
}

// @ 0x101f5550 forced conv ?LiPrintSegDef@@YIPAUtagSYMBOL@@PAU1@H@Z dead=1
void __fastcall WvmMdPrintInitSymNameSeg(tagSYMBOL *sym, tagSYMBOL *segment, initil *init)
{
    tlsContext.segment = LiPrintSegDef(segment, 0);
    if (init) {
        int before = segment->count;
        segment->count = before + WvmMdPrintInit(init);
        tlsContext.column = 0;
        LiPrint(szNewline);
    }
    if (segment) {
        int start = sym->sectStart;
        if (start != segment->count) {
            WvmMdPrintOrg(start - segment->count);
            tlsContext.column = 0;
            LiPrint(szNewline);
            segment->count = sym->sectStart;
        }
    }
}
