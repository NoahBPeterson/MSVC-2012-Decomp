// Debug-cookie classification for a managed symbol.
enum CV_cookietype_e { CookNormal = 1, CookCheck = 2, CookSecurity = 3 };

struct tagSYMBOL {
    char gap[0x18];
    long value;                                     // +0x18
};

struct CookieHolder {
    char gap[0x20];
    int index;                                      // +0x20
};

struct CookieRoot {
    char gap[0x7c];
    CookieHolder *holder;                           // +0x7c
};

struct TlsRoot {
    char gap[0xdcc4];
    CookieRoot *root;                               // +0xdcc4
};

extern __declspec(thread) TlsRoot tls_8;
extern const unsigned short g_10022368[356];

// @ 0x100fe0b0 forced 0,1,3/2
CV_cookietype_e __fastcall MdmDebugCookieInfo(tagSYMBOL *sym, long *out, unsigned short *out2)
{
    TlsRoot *holder = &tls_8;
    __assume(holder != 0);                          // keeps the pointer (docs/codegen.md, "Thread-local state")
    unsigned short kind = g_10022368[holder->root->holder->index];
    *out2 = kind;
    int r = (kind == 0x14f) ? 1 : 2 + (kind == 0x155);
    *out = sym->value;
    return (CV_cookietype_e)r;
}
