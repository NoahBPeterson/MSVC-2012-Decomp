// build: /Zc:wchar_t-
// Vectorizer diagnostic messages: headers and message queues.
#include "loop.h"
#include "tuple.h"
#include "context.h"


struct tagBLOCK {
    unsigned char pad_1c[0x1c];
    Tuple *field_1c;
};


enum LUR_ANALYSIS_RESULT {
    LUR_NONE, LUR_ONE, LUR_TWO, LUR_THREE
};

extern const int g_1001d758[107];
struct wchar_t;
extern const __wchar_t *const g_1001d908[107];
unsigned short *__fastcall __NMSG_TEXT(unsigned);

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
        QueueDiagnostic(L"\n");
    } else if (field_10 > 1) {
        enqueueDiagnosticHeader(t, 0x1394);
        unsigned short *text = __NMSG_TEXT(0x11c);
        QueueDiagnostic(text, g_1001d758[result]);
        if (field_10 > 2)
            QueueDiagnostic(L" %s", (const wchar_t *)g_1001d908[result]);
        QueueDiagnostic(L"\n");
    }
}

