// build: /O2
// Global initialisers from ltcg.obj, compiled for speed (mov, not and, stores the zero).
// The functions carry their addresses.
class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled {
public:
    T value;
};

extern AccessControlled<unsigned long, ValidateNoWorkerWrite> LtcgModuleCount;
extern AccessControlled<unsigned char, ValidateNoWorkerWrite> ModuleGeneratesCode;
extern struct DiffSizeNode *g_103e7f68;    // head of the list of symbols whose sizes disagree
extern char *g_103e7f88;    // the directives as multibyte text
extern int g_103e7f8c;    // set while g_103e7f88 is there to write to
extern unsigned __int64 g_103e7f78;    // the tick total of LtcgStartFunction
extern struct tagOBJMAPLIST *g_103e7f94;    // first of the object maps
extern struct tagOBJMAPLIST *g_103e7f98;    // last of the object maps
extern struct CilSection *g_103e7f90;    // the section that LtcgWriteCilObjHeader describes
extern unsigned __int64 g_103e7f80;    // the tick total of LtcgInlClassify
extern int g_103e7f74;    // length of the text at g_103e7f88
extern int g_103e7fb0;
extern unsigned g_103e7fac;    // the next number to give out

// @ 0x10283f40 exact
void sub_10283f40()
{
    g_103e7f68 = 0;
}

// @ 0x10283f50 exact
void sub_10283f50()
{
    g_103e7f88 = 0;
}

// @ 0x10283f60 exact
void sub_10283f60()
{
    LtcgModuleCount.value = 0;
}

// @ 0x10283f70 exact
void sub_10283f70()
{
    g_103e7f8c = 0;
}

// @ 0x10283f80 exact
void sub_10283f80()
{
    ModuleGeneratesCode.value = 0;
}

// @ 0x10283f90 exact
void sub_10283f90()
{
    g_103e7f78 = 0;
}

// @ 0x10283fb0 exact
void sub_10283fb0()
{
    g_103e7f94 = 0;
}

// @ 0x10283fc0 exact
void sub_10283fc0()
{
    g_103e7f98 = 0;
}

// @ 0x10283fd0 exact
void sub_10283fd0()
{
    g_103e7f90 = 0;
}

// @ 0x10283fe0 exact
void sub_10283fe0()
{
    g_103e7f80 = 0;
}

// @ 0x10284000 exact
void sub_10284000()
{
    g_103e7f74 = 0;
}

// @ 0x10284010 exact
void sub_10284010()
{
    g_103e7fb0 = 0;
}

// @ 0x10284020 exact
void sub_10284020()
{
    g_103e7fac = 0;
}
