// Prints the initial values of the symbols in a list, each in the module it belongs to.
struct tagMOD;
struct tagSYMBOL;
struct initil;
#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *link;                // 0x00
    int field_4;
    tagMOD *mod;                    // 0x08
    tagSYMBOL *segment;             // 0x0c
    int field_10;
    int field_14;
    int offset;                     // 0x18
    int size;                       // 0x1c
    unsigned flags;                 // 0x20
    int field_24[4];
    unsigned char storage;          // 0x34
    unsigned char field_35;
    unsigned char field_36;
    initil *init;                   // 0x37
    unsigned bits;                  // 0x3b
    unsigned char field_3f;
    unsigned char field_40;
    unsigned char field_41;
    unsigned char field_42;
    int alignment;                  // 0x43
    char field_47[13];
    tagSYMBOL **field_54;           // 0x54
    struct tagFUNCINFO *info;       // 0x58
    unsigned field_5c;
};
#pragma pack(pop)
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *sym;
};
struct tagMOD {
    char field_0[0x394];
    unsigned char flags;
};
struct ListingTable {
    void *field_0[4];
    void (*printInit)(initil *);
};
tagSYMBOL *LiPrintSegEnd(tagSYMBOL *);

template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e7f64;
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern __declspec(thread) tagMOD *tls_850;
extern __declspec(thread) tagSYMBOL *tls_989c;
extern __declspec(thread) ListingTable *tls_98a4;
extern __declspec(thread) int tls_dcb0;
// @ 0x100f43f0 forced 0,11,1/2,3,4,5,6,7,8,9,10
void LiPrintInitSyms(tagSYMLIST *list)
{
    tagMOD *saved = tls_850;
    if (g_103e7f64.value) {
        tls_dcb0 = 0;
        for (; list; list = list->next) {
            tls_850 = list->sym->mod;
            if (!Ltcg.value || (tls_850->flags & 1))
                tls_98a4->printInit(list->sym->init);
        }
        if (tls_850 && (tls_850->flags & 1))
            tls_989c = LiPrintSegEnd(tls_989c);
        tls_850 = saved;
    }
}
