// Emits a fixup referencing the image base symbol and writes a zero 4-byte placeholder value.
struct tagSYMBOL;

class DATABUF {
public:
    void Fixup(unsigned long offset, tagSYMBOL *sym, unsigned short type);
};

void __fastcall value(__int64 val, int size);

extern __declspec(thread) int tls_115c4;
extern __declspec(thread) DATABUF *tls_115dc;

// @ 0x100c3f80 exact
void __fastcall labelimagebase(tagSYMBOL *sym)
{
    if (tls_115c4)
        tls_115dc->Fixup(0, sym, 3);
    value(0, 4);
}
