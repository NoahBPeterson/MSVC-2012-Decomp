// Prints bytes as a quoted string in the listing, with escapes for the ones that do not print.
#include "context.h"
int __cdecl LiPrint(const char *format, ...);
void LiSetColumn(int column);
extern const char szNewline[];

extern "C" __declspec(dllimport) int __cdecl isprint(int c);
// @ 0x101f50a0 exact
void WvmMdPrintInitData(char *data, int count)
{
    int first = 1;
    int quoted = 0;
    tlsContext.column = 0;
    LiPrint(szNewline);
    LiSetColumn(8);
    tlsContext.column += LiPrint(".ascii");
    LiSetColumn(16);
    while (count) {
        count--;
        if (tlsContext.column > 0x48) {
            if (quoted) {
                tlsContext.column += LiPrint("%c", '"');
                quoted = 0;
            }
            tlsContext.column = 0;
            LiPrint(szNewline);
            LiSetColumn(8);
            tlsContext.column += LiPrint(".ascii\t");
            first = 1;
        }
        unsigned char c = *data++;
        if (!quoted) {
            if (!first)
                tlsContext.column += LiPrint(", ");
            tlsContext.column += LiPrint("%c", '"');
            quoted = 1;
        }
        if (isprint(c)) {
            if (c == '"' || c == '\\')
                tlsContext.column += LiPrint("%c", '\\');
            tlsContext.column += LiPrint("%c", c);
        } else {
            switch (c) {
            case '\b':
                tlsContext.column += LiPrint("%c", '\\');
                tlsContext.column += LiPrint("%c", 'b');
                break;
            case '\t':
                tlsContext.column += LiPrint("%c", '\\');
                tlsContext.column += LiPrint("%c", 't');
                break;
            case '\n':
                tlsContext.column += LiPrint("%c", '\\');
                tlsContext.column += LiPrint("%c", 'n');
                break;
            case '\f':
                tlsContext.column += LiPrint("%c", '\\');
                tlsContext.column += LiPrint("%c", 'f');
                break;
            case '\r':
                tlsContext.column += LiPrint("%c", '\\');
                tlsContext.column += LiPrint("%c", 'r');
                break;
            default:
                tlsContext.column += LiPrint("\\%03o", c);
            }
        }
        first = 0;
    }
    if (quoted)
        tlsContext.column += LiPrint("%c", '"');
}
