// Takes a symbol's relocations out of its list, and first points them at another symbol when asked to.
struct _IMAGE_RELOCATION {
    unsigned long address;
    unsigned long symbol;
    unsigned short type;
};
struct RelocNode {
    unsigned key;
    _IMAGE_RELOCATION *record;
    RelocNode *next;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0xc];
    tagSYMBOL *segment;
    char field_10[0x10];
    unsigned flags;
    int field_24;
    unsigned key;
    char field_2c[8];
    unsigned char storage;
    char field_35[6];
    unsigned bits;
    char field_3f[15];
    RelocNode *relocs;
    char field_52[0x54];
    RelocNode *extraRelocs;
};
#pragma pack(pop)
extern RelocNode *g_103e5fa0[1024];
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> STls;
// @ 0x10120a70 forced 0,3,5,6,20,23,25,26,7,8,17,18,19,9,10,11,16,1,2,21,22,4,24,12/13,14,15; reg t266 ebx
void RemoveOrPatchReloc(tagSYMBOL *sym, unsigned long symbol, int patch, int sectionRelative)
{
    unsigned key = sym->key;
    RelocNode *list;
    if (sym->storage == 4 && (sym->bits & 0x88000))
        list = sym->extraRelocs;
    else if (sym->storage == 3)
        list = sym->relocs;
    else
        list = g_103e5fa0[key & 1023];
    RelocNode **link = &list;
    while (RelocNode *node = *link) {
        if (node->key == key && (!patch || (node->record->type == 0xd) == sectionRelative)) {
            if (patch) {
                node->record->symbol = symbol;
                if (sym->storage == 1 && (sym->flags & 0x1000) && sym->segment == STls.value && node->record->type == 0xb)
                    node->record->type = 0xc;
            }
            *link = node->next;
        } else
            link = &node->next;
    }
    if (sym->storage == 4 && (sym->bits & 0x88000))
        sym->extraRelocs = list;
    else if (sym->storage == 3)
        sym->relocs = list;
    else
        g_103e5fa0[key & 1023] = list;
}
