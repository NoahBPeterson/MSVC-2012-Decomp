// build: /GS /Zc:wchar_t-
#include "fesymbol.h"
#include "record_layout.h"
#include <malloc.h>

extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(
    unsigned, unsigned, const unsigned short *, int, char *, int, const char *, int *);
extern "C" unsigned long __fastcall DbgNewSourceFile(const char *, unsigned char, unsigned char, unsigned char *);

namespace DebugInfoClasses {

// @ 0x100fed00 exact
void DebugSSymbols::db_blockstart(tagSYMBOL *function, long start, long length)
{
    bytes.AppendWord(0x15);
    bytes.AppendWord(0x1103);
    bytes.AppendDWord(0);
    bytes.AppendDWord(0);
    bytes.AppendDWord(length);
    GenerateReloc(0, function, 0);
    bytes.AppendDWord(start - function->offset);
    bytes.AppendWord(0);
    // Reuse the now-dead length argument for the empty name.
    unsigned char &terminator = *(unsigned char *)&length;
    terminator = 0;
    bytes.Append(terminator);
}

// @ 0x10119350 forced 0,3,1/2; frame align pad
void DebugSLines::FlushFileBlock()
{
    lineCount = lines.Count();
    if (!lineCount)
        return;
    bytes.AppendDWord(file);
    bytes.AppendDWord(lineCount);
    bytes.AppendDWord(blockSize);
    bytes.Append((const unsigned char *)lines.data, lines.Count() * sizeof(CV_Line_t));
    if (columns.Count())
        bytes.Append((const unsigned char *)columns.data, columns.Count() * sizeof(CV_Column_t));
}

// @ 0x1018ce10 forced frame align pad
void DebugSLines::StartNewFileBlock(const unsigned short *path, unsigned char kind,
                                    unsigned char size, unsigned char *checksum)
{
    int length = WideCharToMultiByte(65001, 0, path, -1, 0, 0, 0, 0);
    char *utf8 = (char *)_alloca(length);
    WideCharToMultiByte(65001, 0, path, -1, utf8, length, 0, 0);
    unsigned long id = DbgNewSourceFile(utf8, kind, size, checksum);
    if (file != id)
        FlushFileBlock();
    ResetFileBlock(id);
}

}
