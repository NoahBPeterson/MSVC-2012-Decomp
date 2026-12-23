// Pulls in _fltused when floating point is used, and the OpenMP link check when the function asks for it.
struct tagSYMBOL;
tagSYMBOL *libname(char *, unsigned int, long, int);
struct Options {
    char field_0[0x394];
    unsigned field_394;
    unsigned bit0 : 1;
    unsigned bit1 : 1;
};
struct tagFUNC {
    char field_0[0xe8];
    unsigned flags;
};
extern char g_10018770[];
extern char g_1003f1c8[];
struct TLSSTATE {
    char field_0[0x850];
    Options *options;
    char field_854[0xdccc - 0x854];
    tagFUNC *func;
    char field_dcd0[0xdcf0 - 0xdcd0];
    unsigned char usesFloat;
};
extern __declspec(thread) TLSSTATE tls_0;
// @ 0x1011d730 forced 0,6,8,1,3,5,2,4/7; frame align pad
void initMD()
{
    if (tls_0.usesFloat) {
        Options *opts = tls_0.options;
        if (!(opts->bit1 && opts->bit0) && (!opts->bit1 || (opts->field_394 & 0x40000)))
            libname(g_10018770, 1, 4, 1);
    }
    if (tls_0.func->flags & 0x800000)
        libname(g_1003f1c8, 1, 4, 1);
}
