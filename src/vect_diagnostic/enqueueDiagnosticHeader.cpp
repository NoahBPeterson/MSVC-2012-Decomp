// Vectorizer diagnostics: the "file(line) : " header queued before a message.

struct tagSOURCEHASH;

struct tagFUNC {
    char pad_0[0x48];
    int field_48;                       // +0x48
};

class Tuple {
public:
    unsigned char pad_0[0x20];
    unsigned short word_20;
};

struct LiState {
    char pad_0[0x854];
    unsigned short *field_854;          // +0x854
    char pad_858[0xdcac - 0x858];
    int field_dcac;                     // +0xdcac
    unsigned field_dcb0;                // +0xdcb0
    char pad_dcb4[4];
    unsigned field_dcb8;                // +0xdcb8
    unsigned field_dcbc;                // +0xdcbc
    char pad_dcc0[4];
    unsigned short *field_dcc4;         // +0xdcc4
};

extern __declspec(thread) LiState tls_0;

extern unsigned short g_10027964[];
extern unsigned short g_1002d4b0[];
extern unsigned short g_1002d4bc[];
extern unsigned short g_1002d4c4[];
extern unsigned short g_1002d4d0[];

unsigned long __fastcall LinVirtualToPhysicalExtended(unsigned long, unsigned short **, tagSOURCEHASH **);

class VectorizerDiagnosticManager {
public:
    char pad_0[8];
    tagFUNC *fn;                        // 0x08
    void QueueDiagnostic(unsigned short *, ...);
private:
    void enqueueDiagnosticHeader(Tuple *, int);
};

// @ 0x101eba90 open 91% frame: only difference is the original pushes ebx in the prologue, this build delays it to the first use (see docs/codegen.md, delayed callee-saved push)
void VectorizerDiagnosticManager::enqueueDiagnosticHeader(Tuple *t, int code)
{
    tls_0.field_dcbc = t->word_20;
    if (t->word_20)
        tls_0.field_dcb0 = fn->field_48 + t->word_20;
    unsigned line = tls_0.field_dcb0;
    unsigned short *found = 0;
    unsigned short *file;
    if (tls_0.field_dcac) {
        if (!line)
            line = tls_0.field_dcb8 + 1;
        // Two slots: the original passes the second dword of an 8-byte local (frame is 0xc).
        tagSOURCEHASH *hash[2];
        hash[1] = 0;
        line = LinVirtualToPhysicalExtended(line, &found, &hash[1]);
        file = found;
    } else
        file = tls_0.field_dcc4;
    if (!file)
        file = tls_0.field_854;
    if (file)
        QueueDiagnostic(g_10027964, file);
    if (line)
        QueueDiagnostic(g_1002d4b0, line);
    if (file || line)
        QueueDiagnostic(g_1002d4bc);
    QueueDiagnostic(g_1002d4d0, g_1002d4c4, code);
}
