// @ 0x1013d7e0 forced 0,10,11,1,2,3,4,5,6,8,9,15,16,17,18,20,21,22,23,12,14,19,7,13; shrinkwrap off
// build: /Oi ltcg
// int __fastcall CoffAddAssembly(char *name, tagASSEMBLYLIST **out) from coff.obj:
// find the assembly by its UTF-8 name, else widen the name and append a new entry.
// Logic from the 2005 reference source (same function there); field offsets from the listing.
#include <string.h>
#include "accesscontrolled.h"

struct tagASSEMBLYLIST {
    char *name8;                 // 0x00 UTF-8 name as given
    wchar_t *name;               // 0x04 display name
    unsigned short *wname;       // 0x08 name widened to UTF-16
    unsigned token;              // 0x0c
    char scope[0x34];            // 0x10 .. 0x44
    int f44;                     // 0x44
    tagASSEMBLYLIST *next;       // 0x48
};

class NoValidation;
extern AccessControlled<tagASSEMBLYLIST *, NoValidation> AssemblyList;

char *__fastcall getmem(unsigned pool, unsigned size);
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(
    unsigned CodePage, unsigned long dwFlags, const char *lpMultiByteStr,
    int cbMultiByte, unsigned short *lpWideCharStr, int cchWideChar);

int __fastcall CoffAddAssembly(char *name, tagASSEMBLYLIST **out)
{
    tagASSEMBLYLIST *prev;
    tagASSEMBLYLIST *p;

    for (p = AssemblyList.value, prev = 0; p; prev = p, p = p->next) {
        if (strcmp(p->name8, name) == 0) {
            if (out)
                *out = p;
            return 0;
        }
    }
    {
        int len = (int)strlen(name);
        unsigned short *w = (unsigned short *)getmem(4, len * 2 + 2);
        tagASSEMBLYLIST *a;
        MultiByteToWideChar(65001, 0, name, -1, w, len + 1);
        a = (tagASSEMBLYLIST *)getmem(4, 0x4c);
        a->name8 = name;
        a->wname = w;
        a->next = 0;
        a->f44 = 0;
        if (!prev)
            AssemblyList.value = a;
        else
            prev->next = a;
        if (out)
            *out = a;
    }
    return 1;
}
