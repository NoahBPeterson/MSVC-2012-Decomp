#pragma once
// What a symbol of another module or of the metadata is linked to.
struct tagSYMBOL;
struct tagSYMLINK {
    int field_0;
    tagSYMBOL *symbol;                     // 0x4
    unsigned char storageClass;            // 0x8: as in the object file
    unsigned char bits_0 : 5;
    unsigned char isMemory : 1;
    unsigned char bits_6 : 2;
    short field_a;
    void *field_c;
    int field_10;
};
