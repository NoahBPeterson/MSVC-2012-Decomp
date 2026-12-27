// Prints a block of initialized bytes, the printable ones as text in quotes.
int __cdecl LiPrint(const char *format, ...);
void LiSetColumn(int column);
struct THREAD {
    char field_0[0x98a0];
    int column;                 // 0x98a0
    char field_98a4[0x1073c - 0x98a4];
    int countMode;              // 0x1073c
};
extern __declspec(thread) THREAD tls_0;
extern const char szNewline[];
int utcIsPrint(int c);
// @ 0x101cf680 exact
void LiPrintInitData(char *data, int count)
{
    int first = 1;
    int quoted = 0;
    LiSetColumn(8);
    tls_0.column += LiPrint("DB");
    LiSetColumn(16);
    if (tls_0.column > 72)
        tls_0.column = 71;
    while (count) {
        --count;
        if (tls_0.column > 72) {
            if (quoted) {
                tls_0.column += LiPrint("%c", '\'');
                quoted = 0;
            }
            tls_0.column = 0;
            LiPrint(szNewline);
            LiSetColumn(8);
            tls_0.column += LiPrint("DB");
            tls_0.column += LiPrint("\t");
            first = 1;
        }
        unsigned char c = *data++;
        if (utcIsPrint(c)) {
            if (!quoted) {
                if (!first)
                    tls_0.column += LiPrint(", ");
                tls_0.column += LiPrint("%c", '\'');
                quoted = 1;
            }
            if (c == '\'')
                tls_0.column += LiPrint("%c", '\'');
            tls_0.column += LiPrint("%c", c);
        } else {
            if (quoted) {
                tls_0.column += LiPrint("%c", '\'');
                quoted = 0;
            }
            if (!first)
                tls_0.column += LiPrint(", ");
            tls_0.column += LiPrint("0%xH", c);
        }
        first = 0;
    }
    if (quoted)
        tls_0.column += LiPrint("%c", '\'');
}
