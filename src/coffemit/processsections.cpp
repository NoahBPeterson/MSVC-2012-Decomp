// Iterates through physical COFF sections and processes each section marked with flag 2.
struct tagCOFF_PHYSSECT {
    tagCOFF_PHYSSECT *sym; // 0x00
    char pad_04[0x10];
    unsigned int flags;    // 0x14
};

template <int N, class T>
class BTree {
public:
    T *Foreach(bool reset);
};

extern BTree<9, tagCOFF_PHYSSECT> *g_103e6fdc;
extern __declspec(thread) tagCOFF_PHYSSECT *tls_58e4;

void __fastcall CoffProcessSection(tagCOFF_PHYSSECT *sect);

// @ 0x100f5830 open 66% frame: whole body; original reserves a dead push ecx/pop ecx frame slot and saves esi/edi right after Foreach(true)
void __fastcall CoffProcessSections()
{
    g_103e6fdc->Foreach(true);
    tagCOFF_PHYSSECT *s;
    while ((s = g_103e6fdc->Foreach(false)) != 0) {
        if (s->flags & 2) {
            tls_58e4 = s;
            CoffProcessSection(s->sym);
        }
    }
}
