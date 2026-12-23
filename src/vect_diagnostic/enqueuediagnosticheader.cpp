// Queues the header of a vectorizer diagnostic: the file and line of the tuple.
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
extern __declspec(thread) unsigned tls_dcbc, tls_dcb0, tls_dcb8;
extern __declspec(thread) int tls_dcac;
extern __declspec(thread) unsigned short *tls_dcc4, *tls_854;
extern unsigned short g_10027964[], g_1002d4b0[], g_1002d4bc[], g_1002d4c4[], g_1002d4d0[];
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
    tls_dcbc = t->line;
    if (t->line)
        tls_dcb0 = t->line + func->firstLine;
    unsigned long line = tls_dcb0;
    unsigned short *name = 0;
    unsigned short *file;
    if (tls_dcac) {
        if (!line)
            line = tls_dcb8 + 1;
        tagSOURCEHASH *hash = 0;
        line = LinVirtualToPhysicalExtended(line, &name, &hash);
        file = name;
    } else
        file = tls_dcc4;
    if (!file)
        file = tls_854;
    if (file)
        QueueDiagnostic(g_10027964, file);
    if (line)
        QueueDiagnostic(g_1002d4b0, line);
    if (file || line)
        QueueDiagnostic(g_1002d4bc);
    QueueDiagnostic(g_1002d4d0, g_1002d4c4, reason);
}
