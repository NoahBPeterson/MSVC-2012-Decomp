// build: /O2
// Writes one linker comment into an /LTCG object (coff.obj).
struct comment {
    comment *next;
    int kind;
    char *text;
};
struct tagSYMBOL;

extern char g_100015b0[];
extern char g_100015b8[];
extern char g_100015c4[];
extern char g_100163b1[];
extern char g_1001cab8[];

char *__fastcall namestring2(tagSYMBOL *sym, unsigned char flags);
void __fastcall LtcgDirective(const char *name, const char *a, const char *b, int c);
int __fastcall CoffAddAssembly(char *name, void **list);

// @ 0x10100610 layout
void __fastcall coff_ltcg_comment(comment *c)
{
    switch (c->kind) {
    case 3:
        LtcgDirective(g_1001cab8, c->text, 0, 0);
        break;
    case 4:
        LtcgDirective(g_100015c4, c->text, 0, 1);
        break;
    case 10:
        LtcgDirective(g_100163b1, c->text, 0, 0);
        break;
    case 11:
        LtcgDirective(g_100015b8, namestring2((tagSYMBOL *)c->text, 0), 0, 0);
        break;
    case 12:
        LtcgDirective(g_100015b8, namestring2((tagSYMBOL *)c->text, 0), g_100015b0, 0);
        break;
    case 13:
        CoffAddAssembly(c->text, 0);
        break;
    case 1:
    case 6:
        break;
    default:
        __assume(0); // the original has no range check: kinds are known to be 1..13
    }
}
