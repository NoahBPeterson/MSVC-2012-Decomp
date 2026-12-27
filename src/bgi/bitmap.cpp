// Creating the bitmap references used by the buffer-overflow checker.
struct tagSYMBOL;
struct tagSYMTAB;
enum tagMEMPOOL;
extern tagSYMTAB Symtab0;
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> g_103e7980;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> g_103e797c;
tagSYMBOL *newnametabwithname(char *, tagSYMTAB *, unsigned, long, unsigned short,
                              tagMEMPOOL, int, unsigned long, unsigned char, int, int);

// @ 0x101c6830 forced frame align on
void __fastcall CreateBitmapReferences()
{
    g_103e797c.value = newnametabwithname("_guard_writeTable", &Symtab0, 3, 8, 2, (tagMEMPOOL)4, 2, 0, 0, 1, 0);
    g_103e7980.value = newnametabwithname("_guard_icallTable", &Symtab0, 3, 8, 2, (tagMEMPOOL)4, 2, 0, 0, 1, 0);
}
