// Lists symbols via the listing callback table when symbol listing is enabled.
struct tagSYMBOL;

struct TagModule {
    char pad_00[0x394];
    int flags; // 0x394
};

struct FuncTable {
    int pad_00;
    int pad_04;
    void (__fastcall *listSymbols)(); // 0x08
};

tagSYMBOL *__fastcall LiPrintSegEnd(tagSYMBOL *seg);

extern __declspec(thread) TagModule *tls_850;
extern __declspec(thread) tagSYMBOL *tls_989c;
extern __declspec(thread) FuncTable *tls_98a4;

// @ 0x1019ef20 forced 0,2/1
void __fastcall LiListSymbols()
{
    if (tls_850->flags & 1) {
        tls_98a4->listSymbols();
        tls_989c = LiPrintSegEnd(tls_989c);
    }
}
