// Prints a block of initialized bytes, the printable ones as text in quotes.
#include "context.h"
int __cdecl LiPrint(const char *format, ...);
void LiSetColumn(int column);
extern const char szNewline[];
int utcIsPrint(int c);
// @ 0x101cf680 exact
void LiPrintInitData(char *data, int count)
{
    int first = 1;
    int quoted = 0;
    LiSetColumn(8);
    tlsContext.column += LiPrint("DB");
    LiSetColumn(16);
    if (tlsContext.column > 72)
        tlsContext.column = 71;
    while (count) {
        --count;
        if (tlsContext.column > 72) {
            if (quoted) {
                tlsContext.column += LiPrint("%c", '\'');
                quoted = 0;
            }
            tlsContext.column = 0;
            LiPrint(szNewline);
            LiSetColumn(8);
            tlsContext.column += LiPrint("DB");
            tlsContext.column += LiPrint("\t");
            first = 1;
        }
        unsigned char c = *data++;
        if (utcIsPrint(c)) {
            if (!quoted) {
                if (!first)
                    tlsContext.column += LiPrint(", ");
                tlsContext.column += LiPrint("%c", '\'');
                quoted = 1;
            }
            if (c == '\'')
                tlsContext.column += LiPrint("%c", '\'');
            tlsContext.column += LiPrint("%c", c);
        } else {
            if (quoted) {
                tlsContext.column += LiPrint("%c", '\'');
                quoted = 0;
            }
            if (!first)
                tlsContext.column += LiPrint(", ");
            tlsContext.column += LiPrint("0%xH", c);
        }
        first = 0;
    }
    if (quoted)
        tlsContext.column += LiPrint("%c", '\'');
}
