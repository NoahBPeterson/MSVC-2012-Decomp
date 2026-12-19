// Emits an immediate call instruction with optional relative fixup.
struct tagSYMBOL;

class Tuple {
public:
    char pad_00[0x24];
    tagSYMBOL *sym;        // 0x24
};

extern __declspec(thread) int tls_115bc;
extern __declspec(thread) int tls_115c0;
extern __declspec(thread) int tls_115c4;

void __fastcall code_fixrelative(unsigned long off, tagSYMBOL *sym);
void __fastcall value(__int64 val, int size);

// @ 0x100c45f0 open 80% layout: whole body; original hoists tls_115bc - tls_115c0 and t->sym before the tls_115c4 check and places the size==6 branch in cold
void __fastcall immedcall(Tuple *t, int size, int disp)
{
    unsigned long off = (unsigned long)(tls_115bc - tls_115c0);
    if (tls_115c4)
        code_fixrelative(off, t->sym);
    if (size == 6) {
        value(0, 2);
        value((__int64)disp, 4);
    } else {
        value((__int64)disp, size);
    }
}
