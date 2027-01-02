// Symbol-table types used by the debug-info emitter.
#pragma once
#include "fesymbol.h"

enum tagSSR_TYPE;
struct tagMOD;

// The extended record reached through a symbol's field_5f.
struct tagSymDetail {
    unsigned char field_0[0x20];
    unsigned field_20;
};

// A lexical block passed to db_inlineSite.
struct tagLOCBLK {
    unsigned char field_0[0x10];
    void *field_10;
};

// The per-block record reached through a tagLOCBLK's field_10.
struct LocDetail {
    unsigned char field_0[4];
    void *field_4;
    tagMOD *field_8;
    unsigned char field_c[0x2c - 0xc];
    unsigned field_2c;
};

// The binary annotation passed to db_inlineSite.
namespace CodeViewInfo {
class BinaryAnnotation {
public:
    unsigned char field_0[0x20];
    const unsigned char *field_20;
    const unsigned char *field_24;
};
}

// A node in the annotation list reached through a symbol's field_10.
struct BioAnnNode {
    BioAnnNode *next;
    char *name;
};

// The compiler's symbol, as far as the debug emitter is concerned.

tagSSR_TYPE __fastcall sub_10116a20(tagSYMBOL *);
unsigned __fastcall sub_101239c0(tagSSR_TYPE);
