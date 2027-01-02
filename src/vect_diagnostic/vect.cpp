// Vectorizer diagnostic messages: headers and message queues.
#include "tuple.h"
#include "block.h"
#include "loop.h"
#include "context.h"

enum LUR_ANALYSIS_RESULT {
    LUR_NONE, LUR_ONE, LUR_TWO, LUR_THREE
};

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

