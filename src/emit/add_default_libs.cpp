// Adds the default library names the options ask for to the object file's comments.
#include "context.h"
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
struct tagMOD {
    char field_0[0x398];
    unsigned flags;
};
extern AccessControlled<int, ValidateNoWorkerWrite> AnsiFlg, HaveOpenMP, LibD, LibLd, LibDd, LibTd, FWvmSafe;
char *default_lib();
void add_comment(int, char *);
// @ 0x10187a40 forced 0,1,2,3,4,16,17,23,24,26,5,6,11,13,14,15,25,12/7,8,9,10,18,19,20,21,22; frame align pad
char *add_default_libs()
{
    char *lib = default_lib();
    if (lib)
        add_comment(4, lib);
    if (!AnsiFlg.value)
        add_comment(4, "OLDNAMES");
    unsigned flags = tlsContext.module->flags;
    if ((flags & 2) && !FWvmSafe.value) {
        if (flags & 1) {
            add_comment(4, LibTd.value || LibDd.value || LibLd.value ? "MSVCURTD" : "MSVCURT");
        } else if (LibDd.value) {
            add_comment(4, "MSVCMRTD");
        } else if (LibD.value) {
            add_comment(4, "MSVCMRT");
        }
    }
    if (HaveOpenMP.value || (tlsContext.module->flags & 0x400000)) {
            add_comment(4, LibTd.value || LibDd.value || LibLd.value ? "VCOMPD" : "VCOMP");
    }
    if (!FWvmSafe.value && (tlsContext.module->flags & 2))
        add_comment(4, "MSCOREE");
    return 0;
}
