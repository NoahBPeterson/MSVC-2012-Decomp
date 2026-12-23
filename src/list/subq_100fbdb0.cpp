// @ 0x100fbdb0 forced 0,5/1,2,3,4; frame align pad+callee
// LiModuleBegin (list.obj): the listing's header comment, from the 2005 reference adapted
// to the 17.00 names (Module is TLS at 0x850, flags at +0x394, Listing at g_103e7f64).
#include "list.h"

void __fastcall LiInit();
extern unsigned char g_103e78df;        // chMdComment
extern int g_103e7f64;                  // Listing
extern char g_10028324[];
extern const char COMPILER_VERSION[];

// The first slot of the listing callback table (tls_98a4).
struct tagListFuncTableBegin {
    void (__fastcall *moduleBegin)(unsigned short *);
};

void __fastcall LiModuleBegin(unsigned short *name)
{
    char bom[4];

    bom[0] = (char)0xef; bom[1] = (char)0xbb; bom[2] = (char)0xbf; bom[3] = 0;
    if (!(tls_0.module->field_394 & 1))
        return;
    g_103e7f64 = 1;
    LiInit();
    g_103e78df = ';';
    if (tls_0.module != 0 && (tls_0.module->field_394 & 0x40))
        LiPrint(g_10028320, bom);
    LiStartComment();
    LiPrint(g_10028324, COMPILER_VERSION);
    tls_0.column = 0;
    LiPrint(szNewline);
    tls_0.column = 0;
    LiPrint(szNewline);
    ((tagListFuncTableBegin *)tls_0.funcTable)->moduleBegin(name);
}
