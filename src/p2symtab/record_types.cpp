// build: /Zc:wchar_t-
__declspec(noreturn) void assert(const unsigned short *, int);
enum tagSSR_TYPE { SSR_UNKNOWN = 0 };

// @ 0x101239c0 forced 0,1,2,3,4,5,6,13,16,26,17,18,19,24,27,7,12,15,20,23,8,9,10,14,11,21,22,25/28,30,31,32,29
int ssr_sizeof(tagSSR_TYPE type)
{
    switch ((int)type) {
    case 1: case 11: case 26: return 0x68;
    case 2: case 7: return 0x70;
    case 3: return 0x52;
    case 4: return 0x5c;
    case 5: return 0x47;
    case 8: return 0x72;
    case 9: return 0x6b;
    case 13: case 19: return 0;
    case 14: return 0xc2;
    case 16: return 0x60;
    case 33: return 0x3b;
    default: assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2symtab.c", 0x107d);
    }
}
