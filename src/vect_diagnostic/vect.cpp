// Vectorizer diagnostic messages: headers and message queues.
#include "tuple.h"
#include "block.h"
#include "loop.h"
#include "context.h"


struct LoopInfo {
    unsigned char pad_1c[0x1c];
    Tuple *field_1c;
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
    Tuple *t = (loop->flags_4c & 2) ? loop->header->first : loop->latch->last;
    while (t && !t->line)
        t = t->prev;
    if (!t)
        t = loop->header->first;
    enqueueDiagnosticHeader(t, code);
}

