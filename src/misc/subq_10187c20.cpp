// @ 0x10187c20 forced 0,7,9,12,14,16,17,6,15,1,3,5,8,2,4,13,18,19,20/10,11
// Name of the default runtime library for the /M* switches (misc.obj).
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
struct tagMOD {
    char field_0[0x398];
    unsigned flags;
};
extern __declspec(thread) tagMOD *tls_850;
extern AccessControlled<int, ValidateNoWorkerWrite> LibD, LibL, LibLd, LibDd, LibTd, LibT;

char *__fastcall default_lib()
{
    unsigned mf = tls_850->flags;
    if (mf & 2) {
        if (mf & 1)
            return 0;
        if (LibLd.value)
            return "LIBCMTD";
        if (LibL.value)
            return "LIBCMT";
    }
    if (LibDd.value)
        return "MSVCRTD";
    if (LibTd.value) {
        if (!(mf & 0x78000000))
            return "LIBCMTD";
        return "LIBCMTGD";
    }
    if (LibLd.value)
        return "LIBCD";
    if (LibD.value)
        return "MSVCRT";
    if (LibT.value) {
        if (mf & 0x78000000)
            return "LIBCMTG";
        return "LIBCMT";
    }
    return LibL.value ? "LIBC" : 0;
}
