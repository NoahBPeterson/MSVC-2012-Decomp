// build: /Zc:wchar_t-
// The parser of the PCH, PDB and WinMD file name maps (filename_maps.cpp): options of the form `:from="to"`.
#include <string.h>
#include <wchar.h>

struct tagFILENAMEMAP {
    tagFILENAMEMAP *next;
    wchar_t *from;
    wchar_t *to;
};

void *p2malloc(unsigned size);
wchar_t *p2wcsdup(const wchar_t *s);
void assert(const wchar_t *file, int line);
#pragma intrinsic(wcscmp)

// Add the pair `from`, `to` to `map`, unless the map has it.
static __forceinline void AddFileNameMap(tagFILENAMEMAP **map, wchar_t *from, wchar_t *to)
{
    tagFILENAMEMAP *entry;
    for (entry = *map; entry; entry = entry->next) {
        if (wcscmp(to, entry->to) == 0) {
            if (wcsncmp(from, entry->from, to - from - 1) != 0) {
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\misc.c", 0x63d);
                __assume(0);
            }
            return;
        }
    }
    entry = (tagFILENAMEMAP *)p2malloc(sizeof(tagFILENAMEMAP));
    to[-1] = 0;
    entry->from = p2wcsdup(from);
    to[-1] = L'=';
    entry->to = p2wcsdup(to);
    entry->next = *map;
    *map = entry;
}

// Parse the option `:from="to"`. The option's text is used up.
// @ 0x101d61a0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,21,19,22,20,23,24; shrinkwrap off
extern "C" void __fastcall sub_101d61a0(wchar_t **option, tagFILENAMEMAP **map, int)
{
    wchar_t *text = *option;
    if (!text || !*text)
        return;
    if (*text == L':') {
        wchar_t *from = text + 1;
        wchar_t *to = wcschr(from, L'=');
        if (to && from != to) {
            ++to;
            if (*to) {
                wchar_t *quote = wcschr(to, L'"');
                if (quote)
                    *quote = 0;
                AddFileNameMap(map, from, to);
                **option = 0;
                *option = 0;
                return;
            }
        }
    }
    *option = 0;
}
