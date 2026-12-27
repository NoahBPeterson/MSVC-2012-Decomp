// build: /Zc:wchar_t-
// Looks a file name up in a list of renamed files.
#include <stddef.h>
struct tagFILENAMEMAP {
    tagFILENAMEMAP *next;
    const wchar_t *from;
    wchar_t *to;
};
extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const wchar_t *, const wchar_t *);

// @ 0x1013db70 forced 0,1,4,5,7,8/2,3,6
wchar_t *__fastcall sub_1013db70(tagFILENAMEMAP *map, wchar_t *name)
{
    if (name) {
        for (; map; map = map->next) {
            if (!_wcsicmp(map->from, name))
                return map->to;
        }
    }
    return name;
}
