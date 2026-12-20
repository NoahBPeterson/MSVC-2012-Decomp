// Fact hash table: interns an instruction in a 16-bucket per-thread table.
// Tuple is declared locally with only what this function reads (0x14, 0x18, 0x1a).

class Tuple {
public:
    char field_0[0x14];
    struct FactEntry *fact;     // 0x14
    unsigned hashKey;           // 0x18; the byte at 0x1a is the label/kind byte read below
    static int __fastcall CmpInstrs(Tuple *a, Tuple *b);
};

struct FactEntry {
    FactEntry *next;     // 0x00
    Tuple *tuple;        // 0x04
    int count;           // 0x08
    int field_c;         // 0x0c
};

char *__fastcall getmem(unsigned pool, unsigned size);
extern __declspec(thread) FactEntry *tls_dc00[16];

// @ 0x10189aa0 layout
void __fastcall FactHashAdd(Tuple *t)
{
    unsigned h = ((t->hashKey >> 8) ^ t->hashKey) & 0xf;
    FactEntry *e = tls_dc00[h];
    while (e && Tuple::CmpInstrs(t, e->tuple))
        e = e->next;
    if (!e) {
        e = (FactEntry *)getmem(8, 0x10);
        e->count = 1;
        e->field_c = ((unsigned char *)t)[0x1a] + 1;
        e->tuple = t;
        e->next = tls_dc00[h];
        tls_dc00[h] = e;
    } else {
        e->count++;
    }
    t->fact = e;
}
