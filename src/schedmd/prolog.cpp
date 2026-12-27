// build: /Zc:wchar_t-
// The scheduler's prolog list: the tuples that must stay at the top of a scheduled block.
#include "tuple.h"

extern int tls_index;
__declspec(noreturn) void assert(const unsigned short *, int);
extern "C" __declspec(dllimport) void *__cdecl memmove(void *, const void *, size_t);

int __fastcall SchmdProLogListIndex(Tuple *t);

// The thread's array of prolog tuples: the list itself begins one slot in, at 0x11c60.
// The count lives in the slot just past the array, at 0x11cac.
extern __declspec(thread) Tuple *tls_11c5c[20];
extern __declspec(thread) Tuple *tls_11c60[19];
extern __declspec(thread) Tuple *tls_11c64[18];
extern __declspec(thread) int tls_11cac;

// Put `b` just after `a` in the prolog list. `a` must already be in it; `b` is inserted at the same place
// when it is not, and moved there from its old place when it comes before `a`. Nothing changes when `b`
// is already at or after `a`.
// @ 0x100e6460 forced 0,13/1,2,12,3,4,5,6,7,8,9,10,11
void __fastcall SchmdUpdateProLogList(Tuple *a, Tuple *b)
{
    int ia = SchmdProLogListIndex(a);
    int ib = SchmdProLogListIndex(b);
    if (ia == -1)
        return;

    if (ib == -1) {
        int left = tls_11cac - ia;
        memmove(tls_11c64 + ia, tls_11c60 + ia, (left - 1) * sizeof(Tuple *));
        ++tls_11cac;
        tls_11c60[ia] = b;
    } else if (ib < ia) {
        int left = tls_11cac - ia;
        memmove(tls_11c64 + ia, tls_11c60 + ia, (left - 1) * sizeof(Tuple *));
        int line;
        int next = ia + 1;
        if (next < 0 || (unsigned)next > 0x14) {
            line = 0x9d8;
        } else {
            tls_11c5c[ia + 1] = b;      // the list starts one slot into the array
            if (ib < 0 || (unsigned)ib > 0x14)
                line = 0x9dd;
            else {
                int fromB = tls_11cac - ib;
                memmove(tls_11c5c + ib, tls_11c5c + ib + 1, fromB * sizeof(Tuple *));
                return;
            }
        }
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\schedmd.c", line);
    }
}
