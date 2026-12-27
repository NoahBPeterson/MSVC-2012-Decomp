#include "coffemit.h"
#include <string.h>
#pragma intrinsic(memset)

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> ECoff;

union _IMAGE_AUX_SYMBOL { unsigned char bytes[18]; };
union _IMAGE_AUX_SYMBOL_EX {
    struct {
        unsigned long length;
        unsigned short relocations, lines;
        unsigned long checksum;
        unsigned short number;
        unsigned char selection, reserved;
        short highNumber;
    } section;
    unsigned char bytes[20];
};
struct SymbolRecord {
    char field_0[17];
    unsigned char auxCount;
};
struct tagSYMBOL;
struct tagCOFF_SYM {
    int kind;
    int section;
    tagSYMBOL *symbol;
    union {
        SymbolRecord *record;
        _IMAGE_AUX_SYMBOL *aux;
        tagCOFF_PHYSSECT *physical;
    };
};
extern AccessControlled<BTree<10, tagCOFF_SYM> *, ValidateNoWorkerWrite> g_103e6fe4;
extern AccessControlled<void *(__fastcall *)(unsigned), ValidateNoWorkerWrite> g_103e6fb4;
unsigned long CoffEmitSymbol(char *, long, unsigned char, unsigned long, unsigned short, tagSYMBOL *);

// @ 0x100f4b90 forced frame align pad
unsigned long CoffEmitSymAndAux(char *name, long section, unsigned char storage, unsigned long value,
                                unsigned short type, _IMAGE_AUX_SYMBOL **out, tagSYMBOL *symbol)
{
    unsigned long index = CoffEmitSymbol(name, section, storage, value, type, symbol);
    ++g_103e6fe4.value->Find(index)->record->auxCount;
    tagCOFF_SYM *entry = (tagCOFF_SYM *)g_103e6fb4.value(sizeof(tagCOFF_SYM));
    entry->kind = 5;
    entry->aux = (_IMAGE_AUX_SYMBOL *)g_103e6fb4.value(sizeof(_IMAGE_AUX_SYMBOL));
    *out = entry->aux;
    g_103e6fe4.value->Append(entry);
    return index;
}

// @ 0x1011e0f0 forced 0,2,3,4,6,5,1
long CoffGetSectionAuxSym(_IMAGE_AUX_SYMBOL_EX *aux, tagCOFF_SYM *symbol)
{
    tagCOFF_PHYSSECT *physical = symbol->physical;
    tagCOFF_VIRTSECT *section = physical->section;
    // Only the standard 18-byte auxiliary record is initialized.
    memset(aux, 0, sizeof(_IMAGE_AUX_SYMBOL));
    aux->section.length = *(unsigned long *)physical->field_10;
    aux->section.relocations = (unsigned short)(physical->relocations < 0xffff ? physical->relocations : 0xffff);
    aux->section.lines = 0;
    aux->section.checksum = section->field_1c;
    long number = 0;
    if (section->flags & 0x1000) {
        aux->section.selection = section->byte_16;
        number = section->field_18;
        aux->section.number = (unsigned short)number;
        if (ECoff.value || aux->section.selection == 8)
            aux->section.highNumber = (short)(number >> 16);
    }
    return number;
}
