// Exception handling: the EH return variable and filter definitions (except.obj).
#include "fleet/tuple_s078.h"
#include "seh.h"

char *__fastcall getmem(unsigned pool, unsigned size);
tagSYM *__fastcall SehSymLook(sehSymFilterDefTab *tab, unsigned long key);
void __fastcall SehSymPutSym(sehSymFilterDefTab *tab, tagSYM *sym);

struct EhrVar { char pad[0xb]; unsigned char flags; };
struct SymFlags { char pad[0xa]; unsigned char flags; };

// @ 0x10225930 forced frame align pad
// frame: the original reserves a 4-byte stack slot (push ecx / pop ecx) which is
// never read or written; no source form we tried emits the empty slot without
// also emitting an ebp frame.
Tuple *__fastcall EhgMakeEHRetVar(Tuple *t)
{
    TupleType ty = t->type;
    Tuple *v = Tuple::MakeTmpVar(ty);
    ((EhrVar *)v->field_24)->flags |= 4;
    return v;
}

#include "try_info.h"
tagSEHINFO *__fastcall current_try();
tagSEHINFO *__fastcall find_ti(tagSEHINFO *info, int key);
extern "C" void * __cdecl memset(void *, int, unsigned);
extern __declspec(thread) tagSEHINFO *tls_dbf4;

// @ 0x10225bc0 forced frame align pad
void __fastcall SehSymAddFilterDef(tagSYM *sym)
{
    for (tagSEHINFO *info = current_try(); info; info = find_ti(tls_dbf4, info->field_14)) {
        if (info->opcode == 0x571 || info->opcode == 0x56f) {
            if (!info->filters) {
                info->filters = (sehSymFilterDefTab *)getmem(8, 0x40);
                memset(info->filters, 0, 0x40);
            }
            if (!SehSymLook(info->filters, sym->field_20)) {
                SehSymPutSym(info->filters, sym);
                ((SymFlags *)sym)->flags |= 0x4;
            }
            break;
        }
    }
}
