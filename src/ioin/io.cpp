// build: /Zc:wchar_t-
// Reading numbers and strings from an IL map.
struct tagILMAP {
    unsigned char *p;               // 0x00  the read cursor
};

extern "C" __declspec(dllimport) int *__cdecl _errno(void);

short __fastcall shread(tagILMAP *);
__declspec(noreturn) void __fastcall assert(unsigned short const *, int);
#define CHECK(e) ((e) ? (void)0 : assert((const unsigned short *)#e, 0x161))
unsigned short *__fastcall __NMSG_TEXT(unsigned);
__declspec(noreturn) void __fastcall io_fatal(int, unsigned short *, unsigned short *);

// @ 0x101edf90 exact
short __fastcall lsskip(tagILMAP *map)
{
    short n = (short)shread(map);
    for (short i = 0; i < n; ++i)
        ++map->p;
    return n;
}

// @ 0x101ede70 exact
__declspec(noreturn) void __fastcall ilmap_error(unsigned short *msg, unsigned code)
{
    unsigned err;
    switch (code) {
    case 2:
    case 3:
        err = 2;
        break;
    case 8:
    case 14:
        err = 0xc;
        break;
    default:
        err = 0xd;
        break;
    }
    *_errno() = (int)err;
    io_fatal(0x53, __NMSG_TEXT(0xd3), msg);
}

// @ 0x101edf30 forced prio _map$1 first; reg _map$1 ebx
// The assert string is g_1001a6b8, whose contents are not in the public tables.
short __fastcall lsread(tagILMAP *map, char *buf, int)
{
    short n = (short)shread(map);
    int m = n;
    if (m > 0x1020)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\common\\ioin.c", 0x161);
    for (short i = 0; i < m; ++i) {
        char c = (char)*map->p;
        ++map->p;
        *buf = c;
        ++buf;
    }
    return n;
}

// @ 0x101edeb0 exact
__int64 __fastcall int64read_return(tagILMAP *map)
{
    __int64 result = 0;
    unsigned char c = *map->p++;
    if (c != 0x80) {
        result = (signed char)c;
    } else {
        // Fill the result's bytes in little-endian order from the stream.
        unsigned char *bytes = (unsigned char *)&result;
        char ch;
        ch = (char)*map->p++; bytes[0] = ch;
        ch = (char)*map->p++; bytes[1] = ch;
        ch = (char)*map->p++; bytes[2] = ch;
        ch = (char)*map->p++; bytes[3] = ch;
        ch = (char)*map->p++; bytes[4] = ch;
        ch = (char)*map->p++; bytes[5] = ch;
        ch = (char)*map->p++; bytes[6] = ch;
        ch = (char)*map->p++; bytes[7] = ch;
    }
    return result;
}
