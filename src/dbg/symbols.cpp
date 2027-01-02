// The CodeView symbol emitter: methods of DebugSSymbols.
#include "record_layout.h"
#include "symtab.h"
#include <cstring>
#include "context.h"

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> EmitIDRefProcSym;

tagSSR_TYPE SsrGetKind(tagSYMBOL *);
int ssr_sizeof(tagSSR_TYPE);

class IdScopeManager {
public:
    unsigned long EncodeIdCrossScope(tagMOD *, bool, unsigned long);
};

namespace DebugInfoClasses {

// @ 0x10119a40 exact
void DebugSSymbols::db_funcend()
{
    bytes.AppendWord(2);
    bytes.AppendWord(EmitIDRefProcSym.value ? S_PROC_ID_END : S_END);
}

// @ 0x101b27c0 exact
void DebugSSymbols::db_buildinfo(unsigned long id)
{
    bytes.AppendWord(6);
    bytes.AppendWord(S_BUILDINFO);
    bytes.AppendDWord(id);
}

struct TlsA { void *field_0; };
struct TlsB { unsigned char field_0[8]; void *field_8; };
struct TlsC { unsigned char field_0[0x2c8]; IdScopeManager *field_2c8; };

// @ 0x101bedf0 exact
void DebugSSymbols::db_inlineSite(tagLOCBLK *block, CodeViewInfo::BinaryAnnotation *ann)
{
    LocDetail *detail = (LocDetail *)block->field_10;
    LocDetail *info = (LocDetail *)detail->field_4;
    unsigned len = (unsigned)(ann->field_24 - ann->field_20);
    unsigned kind = info->field_2c;
    tagMOD *mod = info->field_8;
    TlsA *a = (TlsA *)((void *&)tlsContext.func);
    TlsB *b = (TlsB *)a->field_0;
    TlsC *c = (TlsC *)b->field_8;
    unsigned id = c->field_2c8->EncodeIdCrossScope(mod, true, kind);

    bytes.AppendWord(len + 0xe);
    bytes.AppendWord(S_INLINESITE);
    bytes.AppendDWord(0);
    bytes.AppendDWord(0);
    bytes.AppendDWord(id);
    bytes.Append(ann->field_20, len);
}

// @ 0x101bec10 forced frame align pad
#pragma intrinsic(strlen)
void DebugSSymbols::db_annotation(tagSYMBOL *sym)
{
    unsigned total = 0xa;
    unsigned count = 0;
    for (BioAnnNode *node = (BioAnnNode *)sym->annotations; node; node = node->next) {
        total += (unsigned)strlen(node->name) + 1;
        ++count;
    }
    bytes.AppendWord(total);
    bytes.AppendWord(S_ANNOTATION);
    GenerateReloc(0, sym, 0);
    bytes.AppendDWord(0);
    bytes.AppendWord(0);
    bytes.AppendWord(count);
    for (BioAnnNode *node = (BioAnnNode *)sym->annotations; node; node = node->next) {
        bytes.Append((const unsigned char *)node->name, (unsigned)strlen(node->name) + 1);
    }
}
#pragma function(strlen)

// @ 0x101bef30 forced frame align pad
void DebugSSymbols::db_sepstart(tagSYMBOL *sym1, tagSYMBOL *sym2, long arg3, long arg4)
{
    bytes.AppendWord(0x1e);
    bytes.AppendWord(S_SEPCODE);
    bytes.AppendDWord(0);
    bytes.AppendDWord(0);
    bytes.AppendDWord(arg4);
    bytes.AppendDWord(0);
    GenerateReloc(1, sym1, sym2);
    bytes.AppendDWord(0);
    bytes.AppendDWord(0);
    bytes.AppendWord(0);
    bytes.AppendWord(0);
}

// @ 0x101bed80 exact
void DebugSSymbols::db_cconst(tagSYMBOL *sym)
{
    bytes.AppendWord(0xd);
    bytes.AppendWord(S_LDATA32);
    bytes.AppendDWord(0);
    tagSYMBOL *s = sym;
    GenerateReloc(0, s, 0);
    bytes.AppendDWord(0);
    bytes.AppendWord(0);
    unsigned char &zero = *(unsigned char *)&sym;
    zero = 0;
    bytes.Append(zero);
    if (s->field_34 == 1)
        s->field_41_c |= 1;
}

// @ 0x101be9b0 exact
void DebugSSymbols::MergeComequIntoSymbol(tagSYMBOL *from, tagSYMBOL *kindSym, tagSYMBOL *dest)
{
    memcpy(dest, kindSym, ssr_sizeof(SsrGetKind(kindSym)));
    dest->name_04 = from->name_04;
    dest->typeIndex = from->typeIndex;
    unsigned bits = from->field_3b ^ dest->field_3b;
    dest->field_3b ^= bits & 0x1e0;
    if ((kindSym->field_3f & 0x40) && kindSym->field_35 == 0x26)
        dest->field_35 = from->field_35;
}

// @ 0x101bee90 exact
void DebugSSymbols::db_inlineSiteEnd()
{
    bytes.AppendWord(2);
    bytes.AppendWord(S_INLINESITE_END);
}

}
