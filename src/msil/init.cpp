// build: ltcg /Ob1 /Oy /GS /Zc:wchar_t-
// MSIL module initialisation: the variables that the module's data sections hold.
#include <stdio.h>
#include <string.h>
#pragma function(memcpy)
#pragma intrinsic(strlen)

struct tagCILMETASCOPE;
enum tagMEMPOOL { MEMPOOL_4 = 4, MEMPOOL_READER = 8 };
enum INIT_TYPE { INIT_HEADER = 0, INIT_BYTES = 1, INIT_ADDRESS = 2, INIT_NEW_ADDRESS = 0x14 };
enum { SYMFLAG_HAS_TOKEN = 0x200000 };
enum { SECTION_UNINITIALIZED = 0x80 };                // IMAGE_SCN_CNT_UNINITIALIZED_DATA
enum { MAX_INIT_BYTES = 0xffff };

#pragma pack(push, 1)
// A piece of a variable's initial value.
struct initil {
    union {
        struct {
            INIT_TYPE kind;
            initil *next;
        };
        struct {                                          // the head of the list
            char pad_0[0xc];
            int field_c;
            unsigned long variable;                       // the key of the variable
        } head;
        struct {                                          // plain bytes
            char pad_0[8];
            int type;
            unsigned short size;
            char *data;
            char field_12[8];
            int count;
        } bytes;
        struct {                                          // the address of a symbol
            char pad_0[8];
            unsigned long symbol;                         // its key; until all variables are known, the RVA
            int offset;
            char size;                                    // 0: symbol is still an RVA
        } address;
    };
};
struct tagSYMBOL {
    int field_0;
    char *name;
    int field_8;
    tagSYMBOL *segment;
    char field_10[0x10];
    unsigned flags;
    int field_24;
    unsigned long key;
    char field_2c[9];
    unsigned char level;
    unsigned char field_36_0 : 5;
    unsigned char field_36_5 : 1;
    unsigned char field_36_6 : 2;
    initil *initializer;
    char field_3b[4];
    unsigned char field_3f_0 : 1;
    unsigned char field_3f_1 : 1;
    unsigned char field_3f_2 : 2;
    unsigned char field_3f_4 : 4;
    char field_40[3];
    int field_43;
    char field_47[6];
    unsigned long dataToken;
    char field_51;
    unsigned characteristics;                         // of a segment
};
#pragma pack(pop)

struct NtHeaders {
    char field_0[0x30];
    unsigned __int64 imageBase;
};
struct tagCILMETASCOPE {
    char *image;
    NtHeaders *header;
};
struct tagMOD {
    char field_0[0x2f4];
    tagCILMETASCOPE scope;
};
struct Relocation {
    Relocation *next;
    unsigned offset;                                  // in the section
    int isToken;                                      // the word there is a metadata token, not an address
};
struct RVAMapStruct {
    Relocation *relocations;
    unsigned rva, rawOffset, rawSize, virtualSize;
    char *name;
    unsigned characteristics;
    tagSYMBOL *segment;
};
struct RVAMapElem {
    RVAMapElem *next;
    unsigned rva;
    RVAMapStruct *section;
    tagSYMBOL *symbol;
    unsigned long token;
};
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<RVAMapElem *, ValidateNoWorkerWrite> g_103fa174;                        // the tokens with an RVA, by RVA

__declspec(noreturn) void assert(const unsigned short *, int);
char *getmem(unsigned, unsigned);
void freemem(tagMEMPOOL);
tagSYMBOL *newname(unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long);
tagSYMBOL *newseg(const char *, char *, unsigned long, int, int);
unsigned long newkey();
int MSILGetSegType(RVAMapStruct *);
tagSYMBOL *MSILMakeTokenSym(tagCILMETASCOPE *, unsigned long, int);
initil *new_init(INIT_TYPE);
initil *put_init(initil *);
void SsrSegmap(tagSYMBOL *, int);
long datalloc(tagSYMBOL *);
int to_be_emitted(tagSYMBOL *, int);

// The start of MSILAddRVA (0x101f9f20, control.cpp): it takes the address of the list's head, so the link has every store
// through a pointer reach g_103fa174.value, and the loops below read it again.
RVAMapElem *FindRvaPlace(unsigned long rva)
{
    RVAMapElem *before = (RVAMapElem *)&g_103fa174.value;
    while (before->next && rva > before->next->rva)
        before = before->next;
    return before;
}

// @ 0x101fc9a0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,62,63,64,65,61,66,67,68,69,70,71,72,73,74,75,76,77; frame align on; reg _sym$1 ebx; reg _elem$1 esi; reg _value$1 ecx; reg _offset$1#2 edx
void MSILCreateGlobalVars(tagMOD *mod)
{
    tagCILMETASCOPE *scope = &mod->scope;
    char *image = scope->image;
    unsigned imageBase = (unsigned)scope->header->imageBase;
    int index;
    RVAMapElem *elem;
    for (elem = g_103fa174.value, index = 0; elem; elem = elem->next, ++index) {
        if (!elem->token)
            continue;
        RVAMapStruct *section = elem->section;
        unsigned offset = elem->rva - section->rva;
        unsigned fileOffset = section->rawOffset + offset;
        RVAMapElem *next = elem->next;
        unsigned size;
        if (next && next->section == section)
            size = next->rva - elem->rva;
        else
            size = section->virtualSize - offset;
        // The part of it that the file holds.
        unsigned dataSize;
        if (section->virtualSize > section->rawSize) {
            if (offset >= section->rawSize) {
                dataSize = 0;
            } else {
                dataSize = section->rawSize - offset;
                if (dataSize > size)
                    dataSize = size;
            }
        } else {
            dataSize = size;
        }
        unsigned long kind;
        if (dataSize)
            kind = 0x980;
        else
            kind = 0x900;
        tagSYMBOL *sym = newname(6, size, 2, MEMPOOL_4, 4, kind);
        sym->level = 0;
        sym->flags &= ~0x800;
        char buffer[0x100];
        sprintf_s(buffer, sizeof(buffer), "GlobalVar%d", index);
        unsigned length = strlen(buffer) + 1;
        sym->name = getmem(4, length);
        strcpy_s(sym->name, length, buffer);
        elem->symbol = sym;
        if (!section->segment) {
            if (section->name[7]) {
                char *name = getmem(4, 9);            // not used after all
                strncpy_s(name, 9, section->name, 8);
            }
            int type = MSILGetSegType(section);
            unsigned long key = newkey();
            tagSYMBOL *segment = newseg(section->name, "", key, type, 1);
            segment->field_43 = 4;
            segment->characteristics = section->characteristics;
            section->segment = segment;
        }
        sym->segment = section->segment;
        if (elem->token) {
            sym->flags |= SYMFLAG_HAS_TOKEN;
            sym->dataToken = elem->token;
        }
        if (dataSize) {
            char *data = getmem(4, dataSize);
            if (section->characteristics & SECTION_UNINITIALIZED)
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\msil.c", 0x1883);
            memcpy(data, image + fileOffset, dataSize);
            // With the promise c2 reads the key before it writes to the head.
            initil *__restrict head = new_init(INIT_HEADER);
            head->head.field_c = 0;
            head->head.variable = sym->key;
            unsigned remaining = dataSize;
            initil *last = head;
            do {
                unsigned piece = MAX_INIT_BYTES;
                if (remaining <= MAX_INIT_BYTES)
                    piece = remaining;
                initil *bytes = new_init(INIT_BYTES);
                last->next = bytes;
                bytes->bytes.data = data;
                bytes->bytes.count = 1;
                bytes->bytes.type = 6;
                bytes->bytes.size = piece;
                last = bytes;
                data += piece;
                remaining -= piece;
            } while (remaining);

            // Each relocated word is cut out of the bytes and becomes an address.
            for (Relocation *reloc = section->relocations; reloc; reloc = reloc->next) {
                unsigned where = reloc->offset;
                if (where < offset || where >= dataSize + offset)
                    continue;
                where -= offset;
                unsigned position = 0;
                initil *before = head;
                initil *bytes = head->next;
                while (bytes) {
                    if (bytes->kind == INIT_BYTES) {
                        if (where >= position && where < position + bytes->bytes.size)
                            break;
                        position += bytes->bytes.size;
                    } else {
                        position += 4;
                    }
                    before = bytes;
                    bytes = bytes->next;
                }
                initil *address = new_init(INIT_NEW_ADDRESS);
                where -= position;
                unsigned value = *(unsigned *)(bytes->bytes.data + where);
                if (!reloc->isToken) {
                    address->address.symbol = value - imageBase;
                } else {
                    address->address.symbol = MSILMakeTokenSym(scope, value, 0)->key;
                    address->address.size = 4;
                }
                if (where == 0) {
                    before->next = address;
                    address->next = bytes;
                    bytes->bytes.size -= 4;
                    if (bytes->bytes.size)
                        bytes->bytes.data += 4;
                    else
                        address->next = bytes->next;
                } else if (where < bytes->bytes.size - 4) {
                    address->next = bytes->next;
                    bytes->next = address;
                    initil *rest = new_init(INIT_BYTES);
                    rest->next = address->next;
                    address->next = rest;
                    rest->bytes.count = 1;
                    rest->bytes.type = 6;
                    rest->bytes.size = bytes->bytes.size - where - 4;
                    rest->bytes.data = bytes->bytes.data + 4 + where;
                    bytes->bytes.size = where;
                } else {
                    address->next = bytes->next;
                    bytes->next = address;
                    bytes->bytes.size -= 4;
                }
            }
            put_init(head);
        } else {
            if (!(section->characteristics & SECTION_UNINITIALIZED)) {
                sym->segment = 0;
                sym->field_3f_1 = 0;
                sym->field_3f_2 = 1;
                SsrSegmap(sym, 0);
            }
            datalloc(sym);
            to_be_emitted(sym, sym->field_36_5);
        }
    }

    // The addresses in the image become addresses in the variables. The test is on `list`, not on `elem`, because the
    // original tests that register.
    RVAMapElem *list = g_103fa174.value;
    elem = list;
    if (list) do {
        if (!elem->symbol)
            continue;
        for (initil *init = elem->symbol->initializer; init; init = init->next) {
            if (init->kind == INIT_ADDRESS && !init->address.size) {
                unsigned rva = init->address.symbol;
                RVAMapElem *first = g_103fa174.value;
                RVAMapElem *found = 0;
                for (RVAMapElem *candidate = first; candidate; candidate = candidate->next) {
                    if (candidate->rva > rva)
                        break;
                    found = candidate;
                }
                if (!found)
                    found = first;
                init->address.symbol = found->symbol->key;
                init->address.offset = rva - found->rva;
                init->address.size = 4;
            }
        }
    } while ((elem = elem->next) != 0);
    freemem(MEMPOOL_READER);
}
