// build: /GS /Zc:wchar_t-
// Queues a formatted message for the vectorizer's report.
#include "pool.h"
#include <list>
#include <stdarg.h>
#include <stdio.h>

struct tagFUNC;

unsigned short *pwcsdup(const unsigned short *text, int pool);

class VectorizerDiagnosticManager {
public:
    std::list<unsigned short *, UTCPoolAllocator<0x21, unsigned short *> > messages; // 0x00
    tagFUNC *fn;          // 0x08
    unsigned int field_c; // 0x0c
    unsigned int enabled; // 0x10

    void __cdecl QueueDiagnostic(unsigned short *format, ...);
};

// @ 0x101eb8f0 forced frame align pad
void VectorizerDiagnosticManager::QueueDiagnostic(unsigned short *format, ...)
{
    unsigned short text[0x104];
    va_list args;
    va_start(args, format);
    _vsnwprintf_s(text, 0x104, _TRUNCATE, format, args);
    messages.push_back(pwcsdup(text, 0x21));
}
