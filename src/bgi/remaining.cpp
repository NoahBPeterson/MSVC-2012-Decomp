// Remaining buffer-overflow instrumentation helpers.
#include "fleet/bgi_s029.h"

// WrapFunctionCall (0x101c9780) is in bgi/wrap_call.cpp.

// CreateGuardSymbol (0x101c6ae0) is in bgi/guard.cpp.

// @ 0x101c5e40 open
void __fastcall CheckSymWriteInBounds(tagSYM *sym, unsigned a2)
{
    if (!sym)
        return;
    Tuple *def = sym->def;
    if (!def)
        return;
    unsigned idx = 0;
    while (idx < a2) {
        def = def->src;
        idx++;
    }
    if (!def)
        return;
    CheckSymWriteInBounds(def->src ? (tagSYM *)*(unsigned *)((char *)def->src + 0xc) : 0, a2);
}

// @ 0x101c5c50 open
void __fastcall ChangeSymbolAlignment(tagSYMBOL *sym, unsigned align)
{
    if (align <= *(unsigned *)((char *)sym + 0x48))
        return;
    *(unsigned *)((char *)sym + 0x48) = align;
    SetStackAlignment((tagFUNC *)sym->field_10);
}

// @ 0x101c7780 open
int __fastcall InsertRangeCheck(tagFUNC *fn, Tuple *t, Tuple *a3, __int64 a4)
{
    if (!t)
        return 0;
    if (!CanInsertRangeCheck(fn, t, a3, a4))
        return 0;
    RangeCheckFailInstruction(t, a3);
    return 1;
}

// @ 0x101c85d0 open
char *__fastcall IntrinsicWrapperName(unsigned short opcode)
{
    static const char *names[] = { 0 };
    if (opcode < 0x2ff)
        return (char *)g_10027fa4;
    return (char *)g_10027ff4;
}
