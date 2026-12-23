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

enum LUR_ANALYSIS_RESULT {
    LUR_NONE, LUR_ONE, LUR_TWO, LUR_THREE
};

extern unsigned short g_100176d8[];
extern unsigned short *g_1001d758[];
extern unsigned short *g_1001d908[];
extern unsigned short g_1002d408[];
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
    void QueueParallelizationDiagnostic(Tuple *, LUR_ANALYSIS_RESULT);
private:
    void enqueueDiagnosticHeader(Tuple *, int);
    void enqueueDiagnosticHeader(tagLOOP *, int);
};

// @ 0x101eb960 exact
void VectorizerDiagnosticManager::QueueParallelizationDiagnostic(Tuple *t, LUR_ANALYSIS_RESULT result)
{
    if (result == 43 || field_10 == 0)
        return;
    if (result == 0) {
        enqueueDiagnosticHeader(t, 0x1393);
        QueueDiagnostic(__NMSG_TEXT(0x119));
        QueueDiagnostic(g_100176d8);
    } else if (field_10 > 1) {
        enqueueDiagnosticHeader(t, 0x1394);
        unsigned short *text = __NMSG_TEXT(0x11c);
        QueueDiagnostic(text, g_1001d758[result]);
        if (field_10 > 2)
            QueueDiagnostic(g_1002d408, g_1001d908[result]);
        QueueDiagnostic(g_100176d8);
    }
}

