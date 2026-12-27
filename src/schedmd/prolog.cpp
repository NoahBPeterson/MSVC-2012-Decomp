// build: /Zc:wchar_t-
// The scheduler's prolog list: the tuples that must stay at the top of a scheduled block.
#include "tuple.h"
#include "context.h"

__declspec(noreturn) void assert(const unsigned short *, int);
extern "C" __declspec(dllimport) void *__cdecl memmove(void *, const void *, size_t);

int __fastcall SchmdProLogListIndex(Tuple *t);

// Put `b` just after `a` in the prolog list. `a` must already be in it; `b` is inserted at the same place
// when it is not, and moved there from its old place when it comes before `a`. Nothing changes when `b`
// is already at or after `a`.
// @ 0x100e6460 forced 0,13/1,2,12,3,4,5,6,7,8,9,10,11; cse L20#6 off
void __fastcall SchmdUpdateProLogList(Tuple *a, Tuple *b)
{
    int ia = SchmdProLogListIndex(a);
    int ib = SchmdProLogListIndex(b);
    if (ia == -1)
        return;

    if (ib == -1) {
        int left = tlsContext.tls_11cac - ia;
        memmove(&tlsContext.saved[2] + ia, &tlsContext.saved[1] + ia, (left - 1) * sizeof(Tuple *));
        ++tlsContext.tls_11cac;
        tlsContext.saved[ia + 1] = b;
    } else if (ib < ia) {
        int left = tlsContext.tls_11cac - ia;
        memmove(&tlsContext.saved[2] + ia, &tlsContext.saved[1] + ia, (left - 1) * sizeof(Tuple *));
        int line;
        int next = ia + 1;
        if (next < 0 || (unsigned)next > 0x14) {
            line = 0x9d8;
        } else {
            tlsContext.saved[ia + 1] = b;      // the list starts one slot into the array
            if (ib < 0 || (unsigned)ib > 0x14)
                line = 0x9dd;
            else {
                int fromB = tlsContext.tls_11cac - ib;
                memmove(tlsContext.saved + ib, tlsContext.saved + ib + 1, fromB * sizeof(Tuple *));
                return;
            }
        }
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\schedmd.c", line);
    }
}
