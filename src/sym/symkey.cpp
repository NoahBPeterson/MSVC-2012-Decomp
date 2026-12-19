// Symbol lookup by key: the key's high bits pick the 32-entry bucket chunk,
// the low bits the 100-byte symbol inside it.

struct tagSYM {
    unsigned char body[0x64];
};

struct Bucket {
    char hdr[0xc];              // the symbol lookup fills the first 12 bytes
    tagSYM slots[32];
};

extern __declspec(thread) unsigned char tls_0[0x12000];

// @ 0x1010e5b0 exact
tagSYM *__fastcall SymKeyToSym(unsigned long key)
{
    char *holder = *(char **)&tls_0[0x11534];
    Bucket **buckets = *(Bucket ***)(holder + 4);
    return &buckets[key >> 5]->slots[key & 0x1f];
}
