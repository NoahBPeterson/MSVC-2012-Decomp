struct tagIFILE;
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x4d];
    unsigned char flags;
    char field_4e[0x19];
    tagIFILE *file;
};
#pragma pack(pop)
struct DATABUF {
    DATABUF *next;
    unsigned size;
    char field_8[12];
    unsigned char flags;
    char field_15[7];
    tagSYMBOL *entry;
    static DATABUF *FindByEntry(tagSYMBOL *, tagSYMBOL *, unsigned *);
};
struct tagIFILE {
    DATABUF *tail;
    unsigned size, field_8;
    tagIFILE *next;
    tagSYMBOL *section;
};
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<void *(__fastcall *)(unsigned), ValidateNoWorkerWrite> g_103e6fb4;
extern AccessControlled<tagIFILE *, ValidateNoWorkerWrite> g_103e6ff0;
extern AccessControlled<tagIFILE *, ValidateNoWorkerWrite> g_103e6fec;
class rwlock;
extern rwlock *global_symtab_lock;
template<class T, rwlock *&Lock> class LockedAccess { public: T value; };
extern LockedAccess<int, global_symtab_lock> NumberOfSections;
void CoffCheckNumberOfSections(long);

// @ 0x1011daa0 forced 0,1,2,4/3
tagIFILE *IfileCreate(int, int deferred, tagSYMBOL *section)
{
    tagIFILE *file = (tagIFILE *)g_103e6fb4.value(sizeof(tagIFILE));
    file->section = section;
    if (section) {
        section->file = file;
        section->flags = (section->flags & ~2) | ((deferred & 1) << 1);
    }
    file->size = 0;
    file->tail = 0;
    file->field_8 = 0;
    if (!g_103e6fec.value)
        g_103e6ff0.value = file;
    file->next = g_103e6fec.value;
    g_103e6fec.value = file;
    CoffCheckNumberOfSections(++NumberOfSections.value);
    return file;
}

// @ 0x100ffd50 forced 0,1,2,4,5,6,9,11,3,7,8,10
DATABUF *DATABUF::FindByEntry(tagSYMBOL *section, tagSYMBOL *sym, unsigned *offset)
{
    DATABUF *p = section->file->tail;
    unsigned total = 0;
    if (p) {
        DATABUF *last = p;
        do {
            p = p->next;
            unsigned start = total;
            total += (p->flags & 0x40) ? p->size : 0;
            if ((p->flags & 1) && p->entry == sym) {
                *offset = (p->flags & 0x40) ? start : 0;
                break;
            }
        } while (p != last);
    } else {
        // The empty-list path returns the third argument itself (mov esi,[ebp+8]).
        p = (DATABUF *)offset;
    }
    return p;
}
