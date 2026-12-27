// build: /Zc:wchar_t-
// Expanding intrinsics after instruction selection.
#include "encode.h"
#include "context.h"

// @ 0x101c1de0 exact
void __fastcall EncExpandLateIntrins(tagFUNC *func)
{
    tagINSTR *instr = func->inner->list->head;
    while (instr) {
        if (instr->opcode == 0x51b) {
            tlsContext.line = instr->field_20;
            unsigned short n = instr->field_20;
            if (n)
                tlsContext.sourceLine = n + func->field_48;
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\cgintrin.c", 0x177d);
        }
        instr = instr->next;
    }
}
