// Collects the /LTCG linker directives of a module into the mbyte buffer.

struct tagMOD;
struct tagSYMBOL;
class CLinkData {
public:
    void *AllocBuffer(int len);   // __thiscall: this in ecx, len on stack
};

extern __declspec(thread) tagMOD *tls_850;
extern int g_103e7f74;        // next free byte in the mbyte buffer
extern char *g_103e7f88;      // mbyte buffer
extern int g_103e7f8c;        // mbyte tracing enabled
extern int DirectivesAreUTF8;
extern const char g_100163b1[];

void obj_add_comments();
tagSYMBOL *__fastcall LtcgGetNextSym(tagMOD *mod);
void __fastcall coff_export_comment(tagSYMBOL *sym);
void obj_ltcg_comments(int keep);
void LtcgWriteMbyte(const char *p, int n);

// @ 0x10117570 open 71% other: the two LtcgGetNextSym calls (first with mod, then xor ecx) are tail-merged here (jmp into the shared call); the original keeps both calls and jumps to the test
void __fastcall LtcgGetDirectives(void *out, void *mod)
{
    tls_850 = (tagMOD *)mod;
    obj_add_comments();
    tagSYMBOL *sym = LtcgGetNextSym((tagMOD *)mod);
    if (sym) {
        do {
            coff_export_comment(sym);
            sym = LtcgGetNextSym(0);
        } while (sym);
    }
    g_103e7f74 = 0;
    g_103e7f8c = 0;
    obj_ltcg_comments(0);
    int size = g_103e7f74 + 1;
    DirectivesAreUTF8 = 0;
    g_103e7f88 = (char *)((CLinkData *)out)->AllocBuffer(size);
    g_103e7f74 = 0;
    g_103e7f8c = 1;
    obj_ltcg_comments(1);
    LtcgWriteMbyte(g_100163b1, 1);
}
