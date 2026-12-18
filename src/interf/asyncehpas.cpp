// Setting up the PAS record of an asynchronous EH scope (interf.obj).
#include "internal.h"

struct tagPAS;
struct SCOPESTART;

tagPAS *AddToPas(tagPAS *pas, tagSYM *sym, int flag);
char *getmem(unsigned pool, unsigned size);
void BuildTupleListPointsAtSets(Tuple *first, Tuple *second, tagBV *bv, int a, int b, tagASMINFO *info, bool flag);

// The record BuildTupleListPointsAtSets fills in and this function hangs on the asynchronous-EH list.
struct tagASMINFO {
    tagASMINFO *field_0;        // the record that was on the list before this one
    int field_4;
    tagPAS *field_8;            // the PAS set for the scope's tuples
    int field_c;
    int field_10;
    unsigned field_14;          // the PAS number taken from the counter tls_ec48
    int field_18;               // the SCOPESTACK field this record belongs to
    int field_1c;
};

struct _eh_info {
    unsigned char field_0[0x34];
    void *field_34;             // the scope descriptor; nonzero while an asynchronous EH scope is open
};

struct EHSCOPEDESC {            // what _eh_info::field_34 points at
    unsigned char field_0[8];
    SCOPESTART **field_8;       // the cell that holds the record with the scope's first tuple
};

struct SCOPESTART {             // what *EHSCOPEDESC::field_8 points at
    unsigned char field_0[0x1c];
    Tuple *field_1c;            // the first tuple of the asynchronous scope
};

struct SCOPESTACK {
    unsigned field_0;           // the PAS number the scope's tuples are known not to touch
    int field_4;                // recorded in the asynchronous-EH record
};

// The per-thread EH state that the PAS is registered under, and the asynchronous-EH records.
struct CUREH {
    unsigned char field_0[0xc];
    tagSYM *field_c;            // the symbol the PAS is registered under
};
extern __declspec(thread) CUREH *tls_1168c;
extern __declspec(thread) unsigned tls_ec48;        // the next free PAS number
extern __declspec(thread) tagASMINFO *tls_ecf4;     // the asynchronous-EH record list

// The build is one byte short of the original: the original reserves a second frame slot ([ebp-8]) that nothing
// reads or writes, and it increments the PAS counter before loading ss.field_4 where the build does after it. No
// source shape tried, nor any other way to compile, gives the slot.
// What the bytes do need: `pas` a local (it sits in esi over the first two calls, and esi is reused for the record
// afterwards); the descriptor chain spelled out in the BuildTupleListPointsAtSets call (peh then stays in edi and
// is read again after getmem); and the three thread-local variables as they are (one fs:[2Ch] load serves all).
// @ 0x101ccf10 open frame: the original reserves a dead second frame slot ([ebp-8]) that no source shape gives, and increments tls_ec48 one instruction earlier
void __fastcall SetAsynchronousEhPas(Tuple *t, tagBV *bv, _eh_info *peh, SCOPESTACK ss)
{
    unsigned pas = ss.field_0;
    Tuple::AppendSrcSymSet(t, pas);
    Tuple::AppendDstSymSet(t, pas);
    if (peh && peh->field_34) {
        tagASMINFO *node = (tagASMINFO *)getmem(8, 0x20);
        BuildTupleListPointsAtSets((*((EHSCOPEDESC *)peh->field_34)->field_8)->field_1c,
                                   0, bv, 0, 1, node, true);
        if (tls_1168c)
            node->field_8 = AddToPas(node->field_8, tls_1168c->field_c, 0);
        Tuple::AppendSrcSymSet(t, tls_ec48);
        node->field_14 = tls_ec48;
        ++tls_ec48;
        node->field_18 = ss.field_4;
        node->field_0 = tls_ecf4;
        tls_ecf4 = node;
    }
}
