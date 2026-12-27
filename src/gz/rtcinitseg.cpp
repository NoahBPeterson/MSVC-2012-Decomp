// Initializes the .rtc$IMZ and .rtc$TMZ sections for runtime checks.
struct tagSYMBOL;

unsigned long __fastcall newkey();
tagSYMBOL *__fastcall newseg(const char *name, char *cls, unsigned long key, int align, int flags);
tagSYMBOL *__fastcall seginit(tagSYMBOL *seg);

template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> g_103e79bc;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> g_103e79c0;

// @ 0x10100d10 exact
void __fastcall RtcInitSeg()
{
    unsigned long k1 = newkey();
    g_103e79bc.value = newseg(".rtc$IMZ", (char *)"CONST", k1, 4, 1);
    seginit(g_103e79bc.value);
    unsigned long k2 = newkey();
    g_103e79c0.value = newseg(".rtc$TMZ", (char *)"CONST", k2, 4, 1);
    seginit(g_103e79c0.value);
}
