// Starts a function in the listing: its segment, local variables, symbol and decorated name.
#include "fesymbol.h"
#include "symbol.h"
#include "tuple.h"
#include "context.h"
struct tagBLOCK;
struct tagPROBEINFO;
struct tagMOD;
struct initil;
#pragma pack(push, 1)
#pragma pack(pop)
extern const char szNewline[];
int __cdecl LiPrint(const char *, ...);
void LiSetColumn(int);
int LiNextComment(int);
void LiPrintFeSym(tagSYMBOL *);
tagSYMBOL *LiPrintSegDef(tagSYMBOL *, int);
int LiUndnameComment(tagSYMBOL *, int);
void MdPrintLocal(tagSYM *);
void MdPrintLocals();
struct tagSYMLINK { char field_0[9]; unsigned char bits0_4 : 5; unsigned char isMemory : 1; unsigned char bit6_7 : 2; };
struct SymChunk { SymChunk *next; tagSYM *end; int field_8; tagSYM syms[1]; };
struct tagBESYMTAB { char field_0[0x10]; SymChunk *chunks; };
struct tagBLOCK { char field_0[0x1c]; Tuple *first; };
struct BlockList { tagBLOCK *head; };
struct tagFUNC { tagSYMBOL *sym; int field_4; BlockList *blocks; };
// @ 0x102516b0 forced conv ?LiPrintSegDef@@YIPAUtagSYMBOL@@PAU1@H@Z dead=1
void LiMdFuncBegin(tagFUNC *func)
{
    tagSYMBOL *sym = func->sym;
    tlsContext.segment = LiPrintSegDef(sym->segment, 0);
    for (Tuple *t = Tuple::FindNext(func->blocks->head->first, 0x17)->indirectLeaf; t; t = t->next)
        t->sym->owner->isMemory = t->kind != 1;
    tlsContext.tls_123f0 = 0;
    for (SymChunk *chunk = tlsContext.symtab->chunks; chunk; chunk = chunk->next)
        for (tagSYM *s = chunk->syms; s < chunk->end; s++)
            if (s->kind != 0x10)
                MdPrintLocal(s);
    MdPrintLocals();
    LiPrintFeSym(sym);
    LiSetColumn(8);
    tlsContext.column += LiPrint("PROC");
    int column = *(char *)sym->name == '?' ? LiUndnameComment(sym, 1) : 1;
    if (sym->flags & 0x20) {
        LiNextComment(column);
        tlsContext.column += LiPrint("COMDAT");
    }
    tlsContext.column = 0;
    LiPrint(szNewline);
}
