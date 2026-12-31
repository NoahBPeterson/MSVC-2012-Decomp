// Lowering entry for a function: WvmLoEntry in lowerw.obj.
#include "tuple.h"
#include <stddef.h>

struct tagFUNC;
struct tagCALLSIGNATURE;


void __fastcall WvmMoveTuple(Tuple *t);
char *__fastcall getmem(unsigned pool, unsigned size);

struct CallSigNode {
    int field_0;
    tagCALLSIGNATURE *field_4;
    void *field_8;
    int field_c;
};

// @ 0x101b0620 forced frame align pad
void __fastcall WvmLoEntry(tagFUNC *func, Tuple *t)
{
    WvmMoveTuple(t);
    tagCALLSIGNATURE *sig = Tuple::GetCallSignature(t);
    CallSigNode *node = (CallSigNode *)getmem(0, 0x10);
    node->field_0 = 0;
    node->field_4 = sig;
    void **p = (void **)t->pragmaData;
    t->src = (Tuple *)node;
    node->field_8 = *p;
}
