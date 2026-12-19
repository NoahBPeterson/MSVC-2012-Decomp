// build: /Zc:wchar_t-
// Reads a NUL-terminated string from an IL map cursor into dst, asserting on overrun.
struct tagILMAP {
    char *cursor; // 0x00
};

__declspec(noreturn) void __fastcall assert(const unsigned short *file, int line);

// @ 0x10187bf0 forced 0,1,2,3,5/4
void __fastcall zsread(tagILMAP *map, char *dst, int maxLen)
{
    char *limit = dst + maxLen;
    char ch;
    do {
        ch = *map->cursor++;
        *dst = ch;
        if (dst > limit)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\common\\ioin.c", 0x149);
        dst++;
    } while (ch != 0);
}
