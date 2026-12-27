// build: /Zc:wchar_t-
// Run the late size-opt passes over one block until nothing changes.
struct tagBLOCK;

extern int __fastcall SzoHiZero(tagBLOCK *);
extern int __fastcall SzoHiGarbage(tagBLOCK *);
extern void __fastcall SzoShortenToWord(tagBLOCK *);
extern void __fastcall SzoWidenImmediates(tagBLOCK *);
__declspec(noreturn) void __fastcall assert(const unsigned short *, int);

// @ 0x101431d0 exact
void __fastcall SizeOptBlock(tagBLOCK *block)
{
    int changed;
    int i = 0;
    do {
        changed = SzoHiZero(block) | SzoHiGarbage(block);
        if (i++ >= 0x32)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\sizeopt.c", 0x37);
    } while (changed);
    SzoShortenToWord(block);
    SzoWidenImmediates(block);
}
