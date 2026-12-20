// Writes one linker comment into the COFF object (coff.obj).
struct comment {
    comment *next;
    int kind;
    char *text;
};

struct Options {
    char pad_0[0x388];
    unsigned long flags_388;
};

extern __declspec(thread) Options *tls_850;
extern const char COMPILER_VERSION[];
extern char g_100015c4[];
extern char g_100163b1[];
extern char g_1001caa8[];
extern char g_1001cab8[];

void __fastcall coff_directive(const char *name, const char *a, const char *b, int c);
void __fastcall CoffObjComment(char *comment);

// @ 0x10100a00 layout
void __fastcall coff_comment(comment *c)
{
    switch (c->kind) {
    case 1:
        CoffObjComment((char *)COMPILER_VERSION); // cast: the original takes char *
        break;
    case 3:
        coff_directive(g_1001cab8, c->text, 0, 1);
        break;
    case 4:
        coff_directive(g_100015c4, c->text, 0, 1);
        break;
    case 6:
        CoffObjComment(c->text);
        break;
    case 7:
        if (tls_850)
            tls_850->flags_388 |= 0x20;
        break;
    case 9:
        coff_directive(g_1001caa8, c->text, 0, 1);
        break;
    case 10:
        coff_directive(g_100163b1, c->text, 0, 0);
        break;
    }
}
