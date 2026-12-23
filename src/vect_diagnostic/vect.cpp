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

extern unsigned short *g_1002d410_glob;
extern unsigned short *g_1002d450_glob;
extern unsigned short *g_1002d47c_glob;
extern unsigned short *g_100176d8_glob;
extern unsigned short *g_1001d758_glob[];
extern unsigned short *g_1001d908_glob[];
extern unsigned short *g_1002d408_glob;
unsigned short *__fastcall __NMSG_TEXT(unsigned);

extern __declspec(thread) unsigned long tls_123f4;

extern unsigned long ___security_cookie;
void __fastcall security_check_cookie(unsigned long);
unsigned short *__fastcall pwcsdup(const unsigned short *);
extern "C" int __cdecl __vsnwprintf_s(unsigned short *, unsigned, unsigned, const unsigned short *, ...);
template <class T> void __fastcall std_insert(void *, T **);

class VectorizerDiagnosticManager {
public:
    unsigned char pad_c[0xc];
    unsigned field_c;
    unsigned field_10;
    void QueueDiagnostic(unsigned short *, ...);
    void QueueParallelizationDiagnostic(Tuple *, LUR_ANALYSIS_RESULT);
    void QueueAbandonedPragmaDiagnostic(Tuple *);
private:
    void enqueueDiagnosticHeader(Tuple *, int);
    void enqueueDiagnosticHeader(tagLOOP *, int);
};

// @ 0x101eba40 exact
void VectorizerDiagnosticManager::enqueueDiagnosticHeader(tagLOOP *loop, int code)
{
    Tuple *t = (loop->flags_4c & 2) ? loop->field_14->field_1c : loop->field_18->field_20;
    while (t && !t->word_20)
        t = t->field_18;
    if (!t)
        t = loop->field_14->field_1c;
    enqueueDiagnosticHeader(t, code);
}

// @ 0x101eb8f0 open
// other: needs the varargs helper and the /GS cookie frame; left open.
void VectorizerDiagnosticManager::QueueDiagnostic(unsigned short *fmt, ...)
{
}

