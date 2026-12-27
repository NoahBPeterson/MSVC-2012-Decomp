extern "C" __declspec(dllimport) int __cdecl strncmp(const char *a, const char *b, unsigned n);
struct tagRICHTYPE;
namespace TypeSystem {
char *GetTypeName(tagRICHTYPE *type);

// 1 when the type's name starts like IUnknown's.
// @ 0x10134b10 forced 0,1,3,2,4; speed off
int IsCOMIUnknown(tagRICHTYPE *type)
{
    char *name = GetTypeName(type);
    if (name && !strncmp(name, ".?AUIUnknown@@", 14))
        return 1;
    return 0;
}
}
