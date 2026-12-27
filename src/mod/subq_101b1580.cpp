// build: ltcg /GS
// @ 0x101b1580 forced 0,1,2,5,6,12,13/3,4,7,8,9,11,10
// ModPchAdjustPath from mod.obj: apply the -pchmap table to the PCH name.
// The 2005 source has the same function; the 2012 build uses p2wcsdup and
// an assert instead of ICE.
#include <wchar.h>
#include <string.h>
#pragma intrinsic(wcslen)

struct ILMAP {
    void *cur;    // 0x08
    void *base;   // 0x0c
    unsigned aux; // 0x10
};

struct tagPCHFILELIST {
    tagPCHFILELIST *next;   // 0x00
    wchar_t *name;       // 0x04
    ILMAP map;           // 0x08
    wchar_t *path;       // 0x14
    int f18;             // 0x18
    void *owner;         // 0x1c
    unsigned char *id;   // 0x20
};

struct tagFILENAMEMAP {
    tagFILENAMEMAP *next; // 0x00
    wchar_t *from;   // 0x04
    wchar_t *to;     // 0x08
};

template<class T, class V> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagFILENAMEMAP *, ValidateNoWorkerWrite> PchMap;

unsigned short *__fastcall p2wcsdup(const unsigned short *s);

__declspec(noreturn) void assert(const unsigned short *, int);

void __fastcall ModPchAdjustPath(tagPCHFILELIST *p)
{
    wchar_t cur[260];
    wchar_t tmp[260];

    if (p->owner == 0 && p->name == p->path) {
        tagFILENAMEMAP *e;
        wcscpy_s(cur, 0x104, p->name);
        for (e = PchMap.value; e != 0; e = e->next) {
            if (_wcsicmp(e->from, cur) == 0) {
                if (wcslen(e->to) >= 0x104)
                    assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\mod.c", 0xa6d);
                wcscpy_s(tmp, 0x104, e->to);
                p->path = (wchar_t *)p2wcsdup((const unsigned short *)tmp);
                break;
            }
        }
    }
}
