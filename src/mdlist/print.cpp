// build: /Zc:wchar_t-
// Printing the machine description of instructions.
#include "fleet/mdlist_s065.h"
#include "context.h"

// The 2nd argument of MdPrintInstr is dead at every call site; c2.dll was linked with whole-program optimisation,
// which removed it.  A cast to a one-argument function pointer reproduces that without changing the symbol.
#define MdPrintInstr1(t) ((int (__fastcall *)(Tuple *))MdPrintInstr)(t)

// @ 0x102517c0 exact
int __fastcall LiMdPrintValidInstr(Tuple *t1, Tuple *t2, char *s)
{
    if (!MdPrintInstr1(t1))
        return 0;
    if (t2 != t1)
        MdPrintInstr1(t2);
    return 1;
}

// @ 0x10252720 exact
void __fastcall MdPrintOrg(long v)
{
    tlsContext.column += LiPrint("\tORG $%+ld", (int)v);
}

// @ 0x10251de0 forced frame align pad
void __fastcall MdPrintOffset(long off, int n)
{
    if (off == 0)
        return;
    tlsContext.column += LiPrint("%-+ld", off);
}

// @ 0x10251680 exact
void __fastcall LiMdDefaultLibs()
{
    char *libs = default_lib();
    if (libs != 0)
        LiPrint("INCLUDELIB %s\n", libs);
    if (AnsiFlg.value == 0)
        LiPrint("INCLUDELIB OLDNAMES\n");
}

// @ 0x10251900 exact
char *__fastcall MdGetOpcodeSuffix(int n)
{
    switch (n) {
    case 1:  return "b";
    case 2:  return "w";
    case 4:  return "d";
    case 8:  return "q";
    }
    assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\mdlist.c", 0x2fd);
    return 0;
}

// @ 0x10251940 exact
char *__fastcall MdGetSymStorageSz(int n)
{
    switch (n) {
    case 1: return "DB";
    case 2: return "DW";
    case 4: return "DD";
    case 6: return "DF";
    case 8: return "DQ";
    }
    assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\mdlist.c", 0x169);
    return 0;
}

// @ 0x102519e0 exact
void __fastcall MdModuleEnd()
{
    tlsContext.segment = LiPrintSegEnd(tlsContext.segment);
    LiPrint("END");
    tlsContext.column = 0;
    LiPrint(szNewline);
}

// @ 0x10251850 exact
tagSYMBOL *__fastcall LiMdX86PrintSegEnd(tagSYMBOL *s)
{
    if (s == 0)
        return 0;
    unsigned char k = *(volatile unsigned char *)&s->field_4b;
    if (k == 7) {
        unsigned char v = s->field_62;
        if (v != 5 && v != 8)
            s = s->field_5e_symbol;
    }
    LiPrint("%s\tENDS", MdGetSegName(s));
    tlsContext.column = 0;
    LiPrint(szNewline);
    return 0;
}

// @ 0x102518a0 exact
void __fastcall MdFuncEnd(tagFUNC *f)
{
    tagSYM *sym = f->sym_sym;
    LiPrintFeSym((tagSYMBOL *)sym);
    LiSetColumn(8);
    tlsContext.column += LiPrint("ENDP");
    char *name = (char *)sym->field_4;
    if (*name == 0x3f)
        LiUndnameComment((tagSYMBOL *)sym, 1);
    tlsContext.column = 0;
    LiPrint(szNewline);
}

// @ 0x10251980 exact
void __fastcall MdModuleBegin(unsigned short *name)
{
    int *p = &tlsContext.column;
    int *q = (int *)&tlsContext.segment;
    LiPrint("include listing.inc");
    *p = 0;
    LiPrint(szNewline);
    *p = 0;
    LiPrint(szNewline);
    LiMdDefaultLibs();
    *p = 0;
    LiPrint(szNewline);
    *q = 0;
}

// @ 0x102517f0 exact
void __fastcall LiMdX86PrintSegDefHelper(tagSYMBOL *s, char *p, int n)
{
    tlsContext.column += LiPrint("%s\tSEGMENT", MdGetSegName(s));
    if (n != 0) {
        tlsContext.column += LiPrint("\t%s%s '%s'", LiAlignToSz(s->field_43), p, s->field_3b);
    }
}

// @ 0x10251d60 forced frame align pad
void __fastcall MdPrintLocals()
{
    LocalNode *s = (LocalNode *)tlsContext.tls_123f0;
    while (s != 0) {
        unsigned char kind = s->field_8;
        if (kind == 3) {
            tlsContext.column += LiPrint("tv%d = %ld", s->field_20, s->field_28);
        } else {
            LocalInfo *p = s->field_4;
            if (kind == 5) {
                void *q = p->field_4;
                if (q != 0 && *(char *)q == 0) {
                    s = s->next;
                    continue;
                }
            }
            tlsContext.column += LiPrint("%s = %ld", list_namestring((tagSYMBOL *)p), p->field_18);
        }
        tlsContext.column = 0;
        LiPrint(szNewline);
        s = s->next;
    }
}

// @ 0x10251ce0 forced 0,1,2,3,4,5,7,8,9,10,6,11,12,13,14,15,16,17,18,19,20,21; reg _prev$1 esi
void __fastcall MdPrintLocal(tagSYM *s)
{
    if (s->root != s)
        return;
    unsigned char kind = s->kind;
    if (kind == 3 || kind == 4 || kind == 5 || kind == 6) {
        if (kind == 5) {
            if ((s->flags & 0x20) == 0)
                return;
        } else {
            if (s->symbol_p == 0) {
                if ((s->flags & 0x20) == 0)
                    return;
            }
            if (s->symbol_p != 0) {
                if ((((unsigned char *)s->symbol_p)[0x36] & 1) == 0)
                    return;
            }
        }
    } else {
        return;
    }

    tagSYM *head = (tagSYM *)tlsContext.tls_123f0;
    tagSYM *prev = 0;
    while (head != 0 && s->offset > head->offset) {
        prev = head;
        head = head->field_2c_sym;
    }
    s->field_2c_sym = head;
    if (prev != 0)
        prev->field_2c_sym = s;
    else
        tlsContext.tls_123f0 = (int)s;
}
