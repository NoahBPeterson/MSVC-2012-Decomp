// build: /GS
struct tagILMAP {
    char *cursor;
    char read() {
        char ch = *cursor;
        ++cursor;
        return ch;
    }
};
enum tagMEMPOOL { MP_HEAP = 0 };
struct tagCORSIG {
    int length;
    char data[1];
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x55];
    tagCORSIG *signature;
};
#pragma pack(pop)
struct tagSYMTAB;
extern tagSYMTAB Symtab0;
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103ea44c;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103ea438;
unsigned long keyread(tagILMAP *);
long loread(tagILMAP *);
tagSYMBOL *symtablook(tagSYMTAB *, unsigned long);
void nread(tagILMAP *, int, char *);
void zsread(tagILMAP *, char *, int);
char *getmem(unsigned, unsigned);
char *pstrdup(const char *, tagMEMPOOL);
void add_comment(int, char *);

// @ 0x1012cf30 forced 0,3,4,6,7,1,2,5; shrinkwrap off; speed off
tagCORSIG *ReadCorSig(tagILMAP *map, int pool, int direct)
{
    tagCORSIG *sig;
    if (direct || !g_103ea438.value) {
        int length = g_103ea44c.value ? loread(map) : map->read();
        sig = (tagCORSIG *)getmem(pool, sizeof(int) + length);
        sig->length = length;
        nread(map, length, sig->data);
    } else {
        sig = symtablook(&Symtab0, keyread(map))->signature;
    }
    return sig;
}

// @ 0x10187b20 forced 0,4,5,1,2,3; reg p edx; prio p first; prio text last; speed off
void read_comment(tagILMAP *map, int kind)
{
    char buffer[0x20c4];
    char *text;
    if (kind == 7) {
        int length = map->read();
        char *p = getmem(MP_HEAP, length + 1);
        text = p;
        *p = (char)length;
        while (length--)
            *++p = map->read();
    } else {
        zsread(map, buffer, 0x20bc);
        text = pstrdup(buffer, MP_HEAP);
    }
    add_comment(kind, text);
}
