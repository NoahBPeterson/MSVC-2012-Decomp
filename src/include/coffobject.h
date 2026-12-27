#pragma once

// The object file that the code generation writes: its sections, and its symbol table. The records of the symbol table
// are those of Microsoft's published COFF specification.

struct tagIFILE;
struct tagSYMBOL;
struct tagCOFF_VIRTSECT;

// A section of the file.
struct tagCOFF_PHYSSECT {
    tagCOFF_PHYSSECT *next;             // 0x00
    tagCOFF_VIRTSECT *section;          // 0x04
    unsigned symbolIndex;               // 0x08: of the section's own symbol
    tagIFILE *file;                     // 0x0c: its contents
    unsigned long size;                 // 0x10
    unsigned long virtualAddress;       // 0x14
    unsigned long field_18;
    unsigned long position;             // 0x1c: of the contents in the file
    unsigned long relocPosition;        // 0x20
    int index;                          // 0x24: the section's number in the file
    unsigned short flags;               // 0x28
    unsigned short field_2a;
    unsigned long relocations;          // 0x2c: how many
    unsigned long stringIndex;          // 0x30: of a name of more than 8 characters
    unsigned long symbolValue;          // 0x34
};

// A section as the compiler fills it.
struct tagCOFF_VIRTSECT {
    tagCOFF_PHYSSECT *physical;         // 0x00
    char *name;                         // 0x04
    unsigned long flags;                // 0x08: the characteristics in the file
    unsigned long offset;               // 0x0c
    unsigned index;                     // 0x10
    unsigned short state;               // 0x14: 1: has data, 2: open
};

#pragma pack(push, 2)
struct CoffSymbolRecord {
    union {
        char name[8];
        struct { unsigned long zeroes, offset; } longName;      // in the string table
    };
    unsigned long value;                // 0x08
    short section;                      // 0x0c
    unsigned short type;                // 0x0e
    unsigned char storageClass;         // 0x10
    unsigned char auxCount;             // 0x11
};

// What follows a symbol; which form applies depends on the symbol.
union CoffAuxRecord {
    struct {
        unsigned long tagIndex;         // 0x00
        unsigned long totalSize;        // 0x04
    } function;
    struct {
        unsigned long tagIndex;         // 0x00
        unsigned short lineNumber;      // 0x04
        unsigned short size;            // 0x06
        unsigned long crc;              // 0x08
    } misc;
    struct {
        unsigned long length;           // 0x00
        unsigned short relocations;     // 0x04
        unsigned short lineNumbers;     // 0x06
        unsigned long checkSum;         // 0x08
        unsigned short number;          // 0x0c
        unsigned char selection;        // 0x0e: which of several sections of one name the linker keeps
    } section;
    struct {
        unsigned char auxType;          // 0x00
        unsigned char reserved;         // 0x01
        unsigned long symbolTableIndex; // 0x02
    } token;
};
#pragma pack(pop)

struct CoffFileSymbol {
    int field_0;
    unsigned long value;                // 0x04
};

// An entry of the symbol table while it is being made.
struct tagCOFF_SYM {
    enum Kind { File = 1, Section = 2 };        // from 3 on: records of their own, 5: an auxiliary one
    int kind;                           // 0x00
    int section;                        // 0x04: the section's number
    tagSYMBOL *symbol;                  // 0x08: what the front end calls it
    union {                             // 0x0c
        CoffFileSymbol *file;
        tagCOFF_PHYSSECT *physical;
        CoffSymbolRecord *record;
        CoffAuxRecord *aux;
    };
};
