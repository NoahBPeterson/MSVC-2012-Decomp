// Constructs a VectorizerDiagnosticManager, disabling its flag unless module flag 0x400000 is set.
#include "pool.h"
#include <list>

struct tagFUNC;

struct TagModule {
    char pad_00[0x398];
    unsigned long flags; // 0x398
};

extern __declspec(thread) TagModule *tls_850;

class VectorizerDiagnosticManager {
public:
    std::list<unsigned short *, UTCPoolAllocator<0x21, unsigned short *> > messages; // 0x00
    tagFUNC *fn;          // 0x08
    unsigned int field_c; // 0x0c
    unsigned int enabled; // 0x10

    VectorizerDiagnosticManager(tagFUNC *fn, unsigned int a, unsigned int b);
};

// @ 0x10164de0 open 78% inline: whole body; original keeps std::list _List_alloc constructor out-of-line instead of inlining _Buynode0
VectorizerDiagnosticManager::VectorizerDiagnosticManager(tagFUNC *f, unsigned int a, unsigned int b)
    : fn(f), field_c(a), enabled(b)
{
    if (!(tls_850->flags & 0x400000u))
        enabled = 0;
}
