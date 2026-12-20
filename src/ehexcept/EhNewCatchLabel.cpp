#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[4];
    char *name;                 // +4
    char field_8[0x2d];
    unsigned char kind;         // +0x35
    char field_36[0x11];
    unsigned short flags;       // +0x47
};
#pragma pack(pop)
struct EhName { int field_0; const char *text; };
extern __declspec(thread) int tls_db48;         // label counter
extern __declspec(thread) EhName **tls_dccc;    // name table root
extern const char g_1001b0d8[];
tagSYMBOL *__fastcall newlabel();
char *__fastcall getmem(unsigned int cb, unsigned int flags);
extern "C" int __declspec(dllimport) __cdecl sprintf_s(char *buf, unsigned int size, const char *fmt, ...);

// @ 0x100c5530 exact
tagSYMBOL *__fastcall EhNewCatchLabel()
{
    tagSYMBOL *label = newlabel();
    label->flags |= 1;
    label->kind = 0x56;
    const char *base = (*tls_dccc)->text;
    const char *end = base + 1;    // inline strlen idiom
    while (*base++)
        ;
    unsigned int size = (base - end) + 0x15;
    char *buf = getmem(4, size);
    sprintf_s(buf, size, g_1001b0d8, (*tls_dccc)->text, tls_db48++);
    label->name = buf;
    return label;
}
