// build: /Ob1 /EHs-c- /Oi /Zc:wchar_t-
#include "record_layout.h"
#include <string.h>

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x2c];
    unsigned long typeIndex;
    char field_30[11];
    unsigned attributes;
    char field_3f[0x39];
    unsigned frameFlags, frameOffset;
    char field_80[13];
    unsigned char flags8d;
};
#pragma pack(pop)
enum CV_cookietype_e : int;
CV_cookietype_e MdmDebugCookieInfo(tagSYMBOL *, long *, unsigned short *);
char *und_name_aux(tagSYMBOL *, int, int);
extern "C" tagSYMBOL *__fastcall DbgGetDebugSSectionForSymbol(tagSYMBOL *, int);
struct DATABUF {
    static DATABUF *FindByEntry(tagSYMBOL *, tagSYMBOL *, unsigned *);
    void Patch(tagSYMBOL *, const char *, unsigned, unsigned, unsigned);
};
__declspec(noreturn) void assert(const unsigned short *, int);

namespace DebugInfoClasses {
// @ 0x100ffcd0 exact
DebugSSymbols::DebugSSymbols() : DebugSSubsection(0xf1)
{
}

// @ 0x100ffbe0 exact
DebugSLines::DebugSLines() : DebugSSubsection(0xf2), field_1170(0), field_1174(0), field_1178(0)
{
}

// @ 0x10119150 forced 0,2/1
void DebugSLines::ResetFileBlock(unsigned long id)
{
    file = id;
    lineCount = 0;
    blockSize = 12;
    lines.Reset();
    columns.Reset();
    if (blockSize != 12)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\dbg.cpp", 0x22c);
}

// @ 0x10119ab0 exact
void DebugSSymbols::db_callsiteinfo(tagSYMBOL *symbol, unsigned long type, int offset)
{
    bytes.AppendWord(14);
    bytes.AppendWord(0x1139);
    GenerateReloc(0, symbol, 0);
    bytes.AppendDWord(offset);
    bytes.AppendWord(0);
    bytes.AppendWord(0);
    bytes.AppendDWord(type);
}

// @ 0x100fea30 exact
void DebugSSymbols::db_framecookie(tagSYMBOL *symbol, long)
{
    long offset = 0;
    unsigned short reg = 0;
    CV_cookietype_e kind = MdmDebugCookieInfo(symbol, &offset, &reg);
    bytes.AppendWord(10);
    bytes.AppendWord(0x113a);
    bytes.AppendDWord(offset);
    bytes.AppendWord(reg);
    // Both byte appends use the low byte of the argument slot.
    __declspec(align(4)) unsigned char cookie = (unsigned char)kind;
    bytes.Append(cookie);
    cookie = 0;
    bytes.Append(cookie);
}

// @ 0x101a3020 exact
void DebugSSymbols::db_typedef(tagSYMBOL *symbol)
{
    const char *name = und_name_aux(symbol, 0, 0);
    unsigned length = strlen(name) + 1;
    bytes.AppendWord(length + 6);
    bytes.AppendWord(0x1108);
    bytes.AppendDWord(symbol->typeIndex);
    bytes.Append((const unsigned char *)name, length);
}

// @ 0x100ffa70 forced 0,1,2,5,3,4; shrinkwrap off; conv @DbgGetDebugSSectionForSymbol@8 dead=1
void DebugSSymbols::db_frameproc_update(tagSYMBOL *symbol)
{
    if ((symbol->attributes & 0x8000) && symbol->frameOffset) {
        unsigned flags = symbol->frameFlags;
        unsigned old = flags;
        if (symbol->flags8d & 1)
            flags |= 0x800;
        if (flags != old) {
            tagSYMBOL *section = DbgGetDebugSSectionForSymbol(symbol, 0);
            unsigned entry;
            DATABUF *buffer = DATABUF::FindByEntry(section, symbol, &entry);
            buffer->Patch(section, (const char *)&flags, sizeof(flags), symbol->frameOffset, entry);
        }
    }
}
}
