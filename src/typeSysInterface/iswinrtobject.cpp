extern "C" __declspec(dllimport) int __cdecl strncmp(const char *a, const char *b, unsigned n);
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<unsigned char, ValidateNoWorkerWrite> OneModuleTargetsWinRT;
struct tagRICHTYPE;
namespace TypeSystem {
char *GetTypeName(tagRICHTYPE *type);

// 1 when the type's name starts like the Windows Runtime's platform object, in a build for that target.
// @ 0x10134ba0 forced 0,4,5,1,2,3
int IsWinRTPlatformObject(tagRICHTYPE *type)
{
    if (!OneModuleTargetsWinRT.value)
        return 0;
    char *name = GetTypeName(type);
    if (name && !strncmp(name, ".?AVObject@Platform@@", 21))
        return 1;
    return 0;
}
}
