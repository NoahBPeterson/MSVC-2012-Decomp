// Vectorizer diagnostic messages: headers and message queues.

class Tuple {
public:
    unsigned char pad_8[8];
    unsigned long opcode;
    unsigned char pad_18[0x18 - 0xc];
    Tuple *field_18;
    unsigned char pad_20[4];
    unsigned short word_20;
};

struct LoopInfo {
    unsigned char pad_1c[0x1c];
    Tuple *field_1c;
};

struct tagLOOP {
    unsigned char pad_14[0x14];
    LoopInfo *field_14;
    struct { unsigned char pad_20[0x20]; Tuple *field_20; } *field_18;
    unsigned char pad_4c[0x4c - 0x1c];
    unsigned char flags_4c;
};


extern unsigned short g_1002d410[];
extern unsigned short g_1002d450[];
extern unsigned short g_1002d47c[];
unsigned short *__fastcall __NMSG_TEXT(unsigned);

extern __declspec(thread) unsigned long tls_123f4;

extern "C" int __cdecl __vsnwprintf_s(unsigned short *, unsigned, unsigned, const unsigned short *, ...);
template <class T> void __fastcall std_insert(void *, T **);

class VectorizerDiagnosticManager {
public:
    unsigned char pad_c[0xc];
    unsigned field_c;
    unsigned field_10;
    void QueueDiagnostic(unsigned short *, ...);
    void QueueAbandonedPragmaDiagnostic(Tuple *);
private:
    void enqueueDiagnosticHeader(Tuple *, int);
    void enqueueDiagnosticHeader(tagLOOP *, int);
};

// @ 0x101eb810 forced frame align pad
void VectorizerDiagnosticManager::QueueAbandonedPragmaDiagnostic(Tuple *t)
{
    if (tls_123f4)
        return;
    if (t->opcode == 0x5b0 && field_10 > 0) {
        enqueueDiagnosticHeader(t, 0x139d);
        QueueDiagnostic(__NMSG_TEXT(0x11e));
        QueueDiagnostic(g_1002d410);
    }
    if (t->opcode == 0x5b4 && field_10 > 0) {
        enqueueDiagnosticHeader(t, 0x139d);
        QueueDiagnostic(__NMSG_TEXT(0x11e));
        QueueDiagnostic(g_1002d450);
    }
    if (t->opcode == 0x5b3 && field_c > 0) {
        enqueueDiagnosticHeader(t, 0x139d);
        QueueDiagnostic(__NMSG_TEXT(0x11e));
        QueueDiagnostic(g_1002d47c);
    }
}

