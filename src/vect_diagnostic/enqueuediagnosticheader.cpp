// build: /Zc:wchar_t-
// Queues the header of a vectorizer diagnostic: the file and line of the tuple.
#include "context.h"
class Tuple {
public:
    char field_0[0x20];
    unsigned short line;
};
struct tagSOURCEHASH;
struct tagFUNCINFO {
    char field_0[0x48];
    unsigned firstLine;
};
unsigned long LinVirtualToPhysicalExtended(unsigned long, unsigned short **, tagSOURCEHASH **);
class VectorizerDiagnosticManager {
    int field_0;
    int field_4;
    tagFUNCINFO *func;
    void enqueueDiagnosticHeader(Tuple *, int);
public:
    void __cdecl QueueDiagnostic(unsigned short *, ...);
};
// @ 0x101eba90 forced frame align pad
void VectorizerDiagnosticManager::enqueueDiagnosticHeader(Tuple *t, int reason)
{
    ((unsigned &)tlsContext.line) = t->line;
    if (t->line)
        ((unsigned &)tlsContext.sourceLine) = t->line + func->firstLine;
    unsigned long line = ((unsigned &)tlsContext.sourceLine);
    unsigned short *name = 0;
    unsigned short *file;
    if (tlsContext.tls_dcac) {
        if (!line)
            line = ((unsigned &)tlsContext.tls_dcb8) + 1;
        tagSOURCEHASH *hash = 0;
        line = LinVirtualToPhysicalExtended(line, &name, &hash);
        file = name;
    } else
        file = tlsContext.tls_dcc4;
    if (!file)
        file = ((unsigned short *&)tlsContext.moduleName);
    if (file)
        QueueDiagnostic(L"%s", file);
    if (line)
        QueueDiagnostic(L"(%d)", line);
    if (file || line)
        QueueDiagnostic(L" : ");
    QueueDiagnostic(L"%s C%d: ", L"info", reason);
}
