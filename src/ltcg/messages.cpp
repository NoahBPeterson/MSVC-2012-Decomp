#include "context.h"
struct tagMOD {
    int field_0;
    char *name;
    char field_8[0x2d0];
    unsigned __int64 id;
};
struct tagSYMBOL {
    int field_0[2];
    tagMOD *module;
    int field_c[4];
    unsigned size;
    unsigned flags;
};
struct SizeConflict {
    SizeConflict *next;
    tagSYMBOL *first, *second;
};
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
struct DiffSizeNode;
extern AccessControlled<DiffSizeNode *, ValidateNoWorkerWrite> g_103e7f68;
unsigned short *und_namew(tagSYMBOL *, int);
void __cdecl warning(unsigned, int, ...);
void UtcCOMReportWarning(unsigned __int64, unsigned short *);
void UtcCOMReportError1(unsigned __int64, unsigned short *);
void UtcCOMReportFatal(unsigned __int64, unsigned short *);
void UtcCOMReportMessage(unsigned __int64, unsigned short *);

// @ 0x101943e0 forced 0,1,3,4,10,2/5,7,9,8,6
void LtcgReportMessage(int level, unsigned short *message)
{
    unsigned __int64 id = tlsContext.module ? tlsContext.module->id : 0;
    if (level == 4000)
        UtcCOMReportWarning(id, message);
    else if (level == 1000)
        UtcCOMReportFatal(id, message);
    else if (level == 2000)
        UtcCOMReportError1(id, message);
    else
        UtcCOMReportMessage(id, message);
}

// @ 0x100f80c0 forced 0,7,1/2,3,4,5,6; reg b ebx; reg saved eax; reg t199 edx
void LtcgWarnAboutDifferentSizeSymbols()
{
    tagMOD *saved = tlsContext.module;
    for (SizeConflict *p = ((SizeConflict *)g_103e7f68.value); p; p = p->next) {
        tagSYMBOL *a = p->first, *b = p->second;
        tlsContext.module = a->module;
        if ((a->flags & 0x40) && (b->flags & 0x40))
            warning(1, 743, und_namew(a, 1), a->module->name, b->module->name, a->size, b->size);
    }
    tlsContext.module = saved;
}
