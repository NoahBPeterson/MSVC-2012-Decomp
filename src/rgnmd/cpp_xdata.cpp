#include "regions.h"
#include "context.h"
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled {
public:
    T value;
};
extern AccessControlled<int, ValidateNoWorkerWrite> UseOldHandlers;
struct tagMOD {
    char field_0[0x396];
    unsigned char flags;
};
struct initil;
enum INIT_TYPE { handlerReference = 0x12 };
tagSYMBOL *libentry(const char *, int, unsigned long);
initil **InitCreateSymbolicSubrec(initil **, tagSYMBOL *, long, char, INIT_TYPE);
tagSYMBOL *RgnMdEmitCppFuncInfoStruct(tagREGION *);

// @ 0x1019a580 forced 0,1,2,3,4,5,7,9,10,11,6,8; speed off
void RgnMdEmitCppXdata(tagFUNC *func, initil ***out)
{
    initil **cursor = *out;
    tagREGION *r = func->region;
    while (r->kind != 2)
        r = r->parent;
    if (UseOldHandlers.value || !(tlsContext.module->flags & 1) || !func->field_68 || tlsContext.managed) {
        tagSYMBOL *handler = libentry("__CxxFrameHandler3", 0, 0);
        cursor = InitCreateSymbolicSubrec(cursor, handler, 0, 4, handlerReference);
    }
    if (!r->funcInfo)
        r->funcInfo = RgnMdEmitCppFuncInfoStruct(r);
    *out = InitCreateSymbolicSubrec(cursor, r->funcInfo, 0, 4, handlerReference);
}
