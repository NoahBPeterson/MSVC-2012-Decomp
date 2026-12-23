// Clears the protection of every local of the function and marks the guarded lists protected again.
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
struct _tag_NSYMLIST {
    unsigned count;
    tagSYMLIST *head;
    tagSYMLIST *tail;
    unsigned pool;
};
class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlledBase {
public:
    operator const T() const;
};
struct tagSYM { char field_0[0x3c]; int protect; };
struct LocalEntry {
    char field_0[8];
    unsigned char kind;
    char field_9[3];
    tagSYM *sym;
    char field_10[0x54];
};
struct LocalChunk {
    LocalChunk *next;
    LocalEntry *end;
    int field_8;
    LocalEntry entries[1];
};
struct LocalTable { char field_0[0x10]; LocalChunk *chunks; };
struct tagFUNC;
extern __declspec(thread) LocalTable *tls_11534;
extern __declspec(thread) _tag_NSYMLIST tls_b95c;
extern __declspec(thread) _tag_NSYMLIST tls_b96c;
extern AccessControlledBase<_tag_NSYMLIST, ValidateNoWorkerWrite> g_103e7954;
void SetProtected(_tag_NSYMLIST);
// @ 0x101c8b50 forced conv ??B?$AccessControlledBase@U_tag_NSYMLIST@@VValidateNoWorkerWrite@@@@QBE?BU_tag_NSYMLIST@@XZ dead=0
void RecomputeSafety(tagFUNC *fn)
{
    for (LocalChunk *c = tls_11534->chunks; c; c = c->next)
        for (LocalEntry *e = c->entries; e < c->end; e++)
            if (e->kind != 0x10)
                e->sym->protect = 0;
    SetProtected(tls_b95c);
    SetProtected(tls_b96c);
    SetProtected(g_103e7954);
}
