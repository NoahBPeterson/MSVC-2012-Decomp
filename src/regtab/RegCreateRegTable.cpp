// build: /O2 /Ob1 /EHs-c-
#include <cstring>

// One entry of the register table: 100 bytes, two of them link to other entries.
struct tagSYM {
    char field_00[0x0c];
    tagSYM *field_0c;      // 0x0c
    tagSYM *field_10;      // 0x10
    char field_14[100 - 0x14];
};

const int RegTableCount = 364;

extern tagSYM g_103ea530[RegTableCount];

template <int Pool, class T> T *__fastcall AllocateArray(unsigned count);

// A copy of the static table; the links inside it are moved to point into the copy.
// @ 0x10093c30 open 93% other: original calls AllocateArray without setting ecx (no mov ecx, 0x16c); /O2 adds a loop pad lea ebx,[ebx]
tagSYM *__fastcall RegCreateRegTable()
{
    tagSYM *table = AllocateArray<0, tagSYM>(RegTableCount);
    memcpy(table, g_103ea530, sizeof(g_103ea530));
    for (int i = 0; i < RegTableCount; i++) {
        tagSYM *e = &table[i];
        tagSYM *a = e->field_0c;
        tagSYM *b = e->field_10;
        if (a)
            e->field_0c = table + (a - g_103ea530);
        if (b)
            e->field_10 = table + (b - g_103ea530);
    }
    return table;
}
