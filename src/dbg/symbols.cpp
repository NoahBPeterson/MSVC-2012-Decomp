// The CodeView symbol emitter: methods of DebugSSymbols.
#include "dbg.h"
#include "symtab.h"
#include <cstring>

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> EmitIDRefProcSym;

namespace DebugInfoClasses {

// @ 0x10119a40 exact
void DebugSSymbols::db_funcend()
{
    buffer.sub_1011a540(2);
    buffer.sub_1011a540(EmitIDRefProcSym.value ? 0x114f : 6); // S_PROC_ID_END or S_END
}

// @ 0x101b27c0 exact
void DebugSSymbols::db_buildinfo(unsigned long id)
{
    buffer.sub_1011a540(6);
    buffer.sub_1011a540(0x114c); // S_BUILDINFO
    buffer.sub_10119cf0(id);
}

// @ 0x101becc0 open regalloc: the original keeps the symbol in ebx and the name in the dead argument slot
void DebugSSymbols::db_attrSlotSym(tagSYMBOL *sym)
{
    char *name = sub_101193c0(sym, 0, 1);
    char *p = name;
    char *q = p + 1;
    char c;
    do { c = *p++; } while (c);
    unsigned len = p - q + 1;

    buffer.sub_1011a540(len + 0x12);
    buffer.sub_1011a540(0x1120);
    buffer.sub_10119cf0(sym->field_18);
    subsection.sub_10119b10(2, (tagSYMBOL *)(unsigned long)sym->field_59, 0);
    buffer.sub_10119cf0(0);
    buffer.sub_10119cf0(0);
    buffer.sub_1011a540(0);

    unsigned short f = ((sym->field_3f & 0xe) == 6) ? 1 : 0;
    unsigned x = ((sym->field_20 >> 0xd) & 1) * 2;
    unsigned result = ((x ^ f) & 2) ^ f;
    buffer.sub_1011a540(result);
    buffer.sub_100fe480((const unsigned char *)name, len);
}

struct TlsA { void *field_0; };
struct TlsB { unsigned char field_0[8]; void *field_8; };
struct TlsC { unsigned char field_0[0x2c8]; IdScopeManager *field_2c8; };

// @ 0x101bedf0 open schedule: the original loads the TLS base before the annotation argument (a pure register-order difference)
void DebugSSymbols::db_inlineSite(tagLOCBLK *block, CodeViewInfo::BinaryAnnotation *ann)
{
    LocDetail *detail = (LocDetail *)block->field_10;
    LocDetail *info = (LocDetail *)detail->field_4;
    unsigned kind = info->field_2c;
    tagMOD *mod = info->field_8;
    TlsA *a = (TlsA *)tls_dccc;
    TlsB *b = (TlsB *)a->field_0;
    unsigned len = (unsigned)(ann->field_24 - ann->field_20);
    TlsC *c = (TlsC *)b->field_8;
    unsigned id = c->field_2c8->sub_1018b910(mod, true, kind);

    buffer.sub_1011a540(len + 0xe);
    buffer.sub_1011a540(0x114d);
    buffer.sub_10119cf0(0);
    buffer.sub_10119cf0(0);
    buffer.sub_10119cf0(id);
    buffer.sub_100fe480(ann->field_20, len);
}

// @ 0x101bec10 open frame: the original saves ecx in the prologue and uses lea for the second length
void DebugSSymbols::db_annotation(tagSYMBOL *sym)
{
    unsigned total = 0xa;
    unsigned count = 0;
    for (BioAnnNode *node = sym->field_10; node; node = node->next) {
        char *p = node->name;
        char *q = p + 1;
        char c;
        do { c = *p++; } while (c);
        total += p - q + 1;
        ++count;
    }
    buffer.sub_1011a540(total);
    buffer.sub_1011a540(0x1019);
    subsection.sub_10119b10(0, sym, 0);
    buffer.sub_10119cf0(0);
    buffer.sub_1011a540(0);
    buffer.sub_1011a540(count);
    for (BioAnnNode *node = sym->field_10; node; node = node->next) {
        char *p = node->name;
        char *q = p + 1;
        char c;
        do { c = *p++; } while (c);
        unsigned n = p - q;
        buffer.sub_100fe480((const unsigned char *)node->name, n + 1);
    }
}

// @ 0x101beeb0 open regalloc: the original keeps the symbol in ebx and the name in the dead argument slot
void DebugSSymbols::db_regsym(tagSYMBOL *sym)
{
    char *name = sub_101193c0(sym, 0, 0);
    char *end = name;
    while (*end)
        ++end;
    unsigned len = end - name + 1;
    buffer.sub_1011a540(len + 8);
    buffer.sub_1011a540(0x1106);
    buffer.sub_10119cf0(sym->field_2c);
    buffer.sub_1011a540(g_10022368[sym->field_5f->field_20]);
    buffer.sub_100fe480((const unsigned char *)name, len);
}

// @ 0x101bef30 open frame: the original saves ecx in the prologue and restores it before ret
void DebugSSymbols::db_sepstart(tagSYMBOL *sym1, tagSYMBOL *sym2, long arg3, long arg4)
{
    buffer.sub_1011a540(0x1e);
    buffer.sub_1011a540(0x1132);
    buffer.sub_10119cf0(0);
    buffer.sub_10119cf0(0);
    buffer.sub_10119cf0(arg4);
    buffer.sub_10119cf0(0);
    subsection.sub_10119b10(1, sym1, sym2);
    buffer.sub_10119cf0(0);
    buffer.sub_10119cf0(0);
    buffer.sub_1011a540(0);
    buffer.sub_1011a540(0);
}

// @ 0x101bed80 exact
void DebugSSymbols::db_cconst(tagSYMBOL *sym)
{
    buffer.sub_1011a540(0xd);
    buffer.sub_1011a540(0x110c);
    buffer.sub_10119cf0(0);
    tagSYMBOL *s = sym;
    subsection.sub_10119b10(0, s, 0);
    buffer.sub_10119cf0(0);
    buffer.sub_1011a540(0);
    unsigned char &zero = *(unsigned char *)&sym;
    zero = 0;
    buffer.sub_100feee0(zero);
    if (s->field_34 == 1)
        s->field_41 |= 1;
}

// @ 0x101be9b0 exact
void DebugSSymbols::MergeComequIntoSymbol(tagSYMBOL *from, tagSYMBOL *kindSym, tagSYMBOL *dest)
{
    memcpy(dest, kindSym, sub_101239c0(sub_10116a20(kindSym)));
    dest->field_4 = from->field_4;
    dest->field_2c = from->field_2c;
    unsigned bits = from->field_3b ^ dest->field_3b;
    dest->field_3b ^= bits & 0x1e0;
    if ((kindSym->field_3f & 0x40) && kindSym->field_35 == 0x26)
        dest->field_35 = from->field_35;
}

// @ 0x101bee90 exact
void DebugSSymbols::db_inlineSiteEnd()
{
    buffer.sub_1011a540(2);
    buffer.sub_1011a540(0x114e);
}

}
