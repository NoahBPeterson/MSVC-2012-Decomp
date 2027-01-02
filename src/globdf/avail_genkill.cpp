// Global data-flow: compute the gen/kill sets of a block for available expressions.
#include "globopt.h"
#include <intrin.h>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

void __fastcall GdfZeroGenKillForAvail();
void __fastcall GdfUpdateGenKillForAvail(Tuple *t);

struct AvailState {
    char pad_0[0xdd64];
    void *field_dd64, *field_dd68, *field_dd6c;
};
extern "C" int _tls_index;          // the CRT's __tls_index

struct BlockExt {
    char pad_0[0x44];
    void *field_44;
    void *field_48;
    void *field_4c;
};
struct Head { char pad_0[4]; Tuple *first; };

// @ 0x10057f40 forced 0,4,1,2,3,5; order 2 2 < 5 < 3 < 6 < 4
void __fastcall GdfCalcGenKillForAvail(tagBLOCK *block)
{
    BlockExt *b = (BlockExt *)block;
    int idx = _tls_index;          // load tls_index early (matches original schedule)
    void *d = b->field_4c;          // field_4c first, then field_44, then field_48 (original load order)
    void *a = b->field_44;
    void *c = b->field_48;
    _ReadWriteBarrier();            // keep field loads before the TLS base load
    void **tls_array = (void **)__readfsdword(0x2c);  // load fs:[0x2c] late
    AvailState *tls = (AvailState *)tls_array[idx];   // combine: [eax + edx*4]
    tls->field_dd64 = a;
    tls->field_dd68 = c;
    tls->field_dd6c = d;
    GdfZeroGenKillForAvail();
    Tuple *t = ((Head *)block->first)->first;
    while (t != block->last) {
        if (t->flags & TUPLE_IS_INSTR)
            GdfUpdateGenKillForAvail(t);
        t = t->next;
    }
    tls->field_dd64 = 0;
    tls->field_dd68 = 0;
    tls->field_dd6c = 0;
}
