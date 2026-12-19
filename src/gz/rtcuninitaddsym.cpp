// Records a symbol in the RTC uninitialized-variable check list.
struct tagSYM {
    char pad_00[0x20];
    unsigned int size;     // 0x20
};

struct RtcUninitNode {
    tagSYM *sym;           // 0x00
    unsigned int id;       // 0x04
    RtcUninitNode *next;   // 0x08
};

char *__fastcall getmem(unsigned int pool, unsigned int size);

extern __declspec(thread) RtcUninitNode *tls_e0b4;
extern __declspec(thread) unsigned int tls_e0b8;
extern __declspec(thread) unsigned int tls_e0bc;

// @ 0x100faa60 open 66% frame: whole body; every instruction matches except pop edi/pop esi placed before the final tls_e0bc compare-and-update in stock /O1 instead of after it
void __fastcall RtcUninitAddSym(tagSYM *sym)
{
    RtcUninitNode *node = (RtcUninitNode *)getmem(0, 0xc);
    node->sym = sym;
    node->next = tls_e0b4;
    node->id = tls_e0b8++;
    tls_e0b4 = node;
    if (tls_e0bc < sym->size)
        tls_e0bc = sym->size;
}
