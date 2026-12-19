// Extracts the raw bytes pointer and length from a string literal tuple.
#pragma pack(push, 1)
struct tagSTRDATA {
    char pad_00[0x0c];
    unsigned short len;          // 0x0c
    const unsigned char *bytes;  // 0x0e
};
#pragma pack(pop)

struct tagSTRINFO {
    int field_00;          // 0x00
    tagSTRDATA *data;      // 0x04
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char pad_00[0x37];
    tagSTRINFO *str;       // 0x37
};
#pragma pack(pop)

struct tagSYM {
    char pad_00[0x04];
    tagSYMBOL *symbol;     // 0x04
    char pad_08[0x03];
    unsigned char flags;   // 0x0b
};

class Tuple {
public:
    char pad_00[0x0c];
    unsigned char kind;    // 0x0c
    char pad_0d[0x17];
    tagSYM *sym;           // 0x24
};

int __fastcall IsStringLiteral(tagSYMBOL *sym);

// @ 0x101505c0 open 94% regalloc: whole body; original keeps symbol in edx across IsStringLiteral and loads bytes before the null checks without pushing edi
bool __fastcall GetConstBytes(Tuple *t, const unsigned char **outBytes, unsigned int *outLen)
{
    if (t->kind != 3)
        return false;
    tagSYM *sym = t->sym;
    if (!(sym->flags & 0x80))
        return false;
    tagSYMBOL *symbol = sym->symbol;
    if (!symbol || !IsStringLiteral(symbol))
        return false;
    tagSTRDATA *data = symbol->str->data;
    if (outLen)
        *outLen = data->len;
    if (outBytes)
        *outBytes = data->bytes;
    return true;
}
