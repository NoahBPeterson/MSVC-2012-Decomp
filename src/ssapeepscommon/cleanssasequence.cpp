// build: ltcg
// The driver that runs the CleanSSA pass over one function: begin, local
// info, global info, optimize, end. CleanSsaEnd is defined here (copy of the
// body in cleanssaend.cpp) so the whole-file link sees that its argument is
// never read: the original drops the argument from the tail call.
#include "context.h"

struct tagBV;
struct tagFUNC;

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    char pad[0x2b];                 // 0x0d..0x37
    static void __fastcall FreeList(Tuple *);
};

void __fastcall BvFreePbv(tagBV *);

// Same body as cleanssaend.cpp (matched there); here only as the callee view
// for the tail call below.
void __fastcall CleanSsaEnd(tagFUNC *)
{
    for (unsigned i = 0; i < ((unsigned &)tlsContext.nextId); ++i) {
        Tuple *t = tlsContext.members[i];
        if (t)
            Tuple::FreeList(t);
    }
    BvFreePbv(tlsContext.trackedRegs);
    tlsContext.trackedRegs = 0;
    tlsContext.nextId = 0;
    tlsContext.members = 0;
    tlsContext.tls_11cd0 = 0;
    tlsContext.setOf = 0;
}

void __fastcall CleanSsaBegin(tagFUNC *);
void __fastcall CleanSsaCollectLocalInfo(tagFUNC *);
void __fastcall CleanSsaComputeGlobalInfo(tagFUNC *);
void __fastcall CleanSsaOpt(tagFUNC *);

// @ 0x1007c5b0 exact
void __fastcall CleanSsa(tagFUNC *func, int)
{
    CleanSsaBegin(func);
    CleanSsaCollectLocalInfo(func);
    CleanSsaComputeGlobalInfo(func);
    CleanSsaOpt(func);
    return CleanSsaEnd(func);
}
