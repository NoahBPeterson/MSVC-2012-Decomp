// build: /GS
#include "context.h"
struct tagSYMBOL { int pad_00; char *name; };
struct tagMOD { char pad_00[0x394]; int flags; };
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(
    unsigned codePage, unsigned flags, const unsigned short *wideStr, int wideLen,
    char *multiByteStr, int multiByteLen, const char *defaultChar, int *usedDefaultChar);
int LiPrint(const char *fmt, ...);
int __fastcall LiNextComment(int flag);
unsigned short *__fastcall cxx_undnamew(char *name, int flag);
char *__fastcall cxx_undname_aux(char *name, int flag1, int flag2);
// @ 0x101d0960 forced frame align pad; reg _flag$GSCopy$1 edi; reg t206 esi
int __fastcall LiUndnameComment(tagSYMBOL *sym, int flag)
{
    char *name = sym->name;
    char buf[0x1020];
    if (!(tlsContext.module->flags & 0x40)) {
        unsigned short *undW = cxx_undnamew(name, flag);
        if (undW[0]) {
            WideCharToMultiByte(0, 0, undW, -1, buf, sizeof(buf), 0, 0);
            flag = LiNextComment(flag);
            tlsContext.column += LiPrint("%s", buf);
        }
    } else {
        char *und = cxx_undname_aux(name, 0, 1);
        if (und[0]) {
            flag = LiNextComment(flag);
            tlsContext.column += LiPrint("%s", und);
        }
    }
    return flag;
}
