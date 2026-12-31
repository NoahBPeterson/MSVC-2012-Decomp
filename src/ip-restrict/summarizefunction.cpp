// Collects what one function does to the restrict qualifiers of its symbols, before the bottom-up pass.
#include "tuple.h"
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[0x40 - 9];
    tagSYM *base;               // 0x40
};
class ValidateNoWorkerWrite;
template <class T, class Policy> class AccessControlled {
public:
    T value;
};
struct tagSYMBOL;
struct BODY {
    struct {
        char field_0[0x1c];
        Tuple *first;
    } *tuples;
};
struct tagFUNC {
    tagSYMBOL *entry;
    tagSYMBOL *result;
    BODY *body;
    char field_c[0xe4 - 0xc];
    unsigned flags;
};
enum WPA_PHASE { WPA_BOTTOM_UP };
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
extern const unsigned long SymExtractOpcode[];
int WpaEntryIsTrackable(tagSYMBOL *sym);
tagSYM *SSGetBESym(tagSYMBOL *sym);
int WpaSymCanBeRestrict(tagSYM *sym);
void WpaSetSymNoRestrict(tagSYM *sym, WPA_PHASE phase);
void WpaBUProcessDefinitions(Tuple *t, WPA_PHASE phase, int);
void WpaBUProcessUses(tagFUNC *func, Tuple *t, WPA_PHASE phase, int);
void WpaBUAddParameterRestrictnessDependencies(tagFUNC *func);
void WpaBUCollectRestrictParams(Tuple *t);
void WpaBUTryMakeFuncRestrict(tagFUNC *func);
void WpaBUCollectAlmostRestrictParams(tagFUNC *func);
namespace InterProceduralRestrictAnalysis {
void ChangeAddrSrcToSymSrc(Tuple *t);
void SummarizeFunction(tagFUNC *func);
}
// @ 0x101cd7a0 forced conv ?WpaSetSymNoRestrict@@YIXPAUtagSYM@@W4WPA_PHASE@@@Z dead=1
void InterProceduralRestrictAnalysis::SummarizeFunction(tagFUNC *func)
{
    Tuple *t;
    if (PogoMasterFlag.value == 1 || !WpaEntryIsTrackable(func->entry)) {
        if (func->result && WpaSymCanBeRestrict(SSGetBESym(func->result)))
            WpaSetSymNoRestrict(SSGetBESym(func->result), WPA_BOTTOM_UP);
        for (t = Tuple::FindNext(func->body->tuples->first, 0x17)->args; t; t = t->next)
            if (WpaSymCanBeRestrict(t->sym))
                WpaSetSymNoRestrict(t->sym, WPA_BOTTOM_UP);
    }
    for (t = func->body->tuples->first; t; t = t->next)
        if (t->flags & 1) {
            if (!(func->flags & 0x4a00000))
                ChangeAddrSrcToSymSrc(t);
            WpaBUProcessDefinitions(t, WPA_BOTTOM_UP, 0);
            WpaBUProcessUses(func, t, WPA_BOTTOM_UP, 0);
        }
    WpaBUAddParameterRestrictnessDependencies(func);
    for (t = func->body->tuples->first; t; t = t->next)
        if (t->flags & 1 && t->kind == 0xe)
            WpaBUCollectRestrictParams(t);
    WpaBUTryMakeFuncRestrict(func);
    WpaBUCollectAlmostRestrictParams(func);
    for (t = func->body->tuples->first; t; t = t->next)
        if (t->flags & 1 && !(func->flags & 0x4a00000)) {
            Tuple *next;
            for (Tuple *src = t->src; src; src = next) {
                next = src->next;
                if (src->kind == 2) {
                    tagSYM *base = NoCodeGenPass.value ? src->sym->base : 0;
                    if (base)
                        Tuple::ReplaceSrc(t, src, Tuple::MakeDataAddr(SymExtractOpcode[base->kind], base));
                }
            }
        }
}
