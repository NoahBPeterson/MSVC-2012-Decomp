#include "context.h"
#pragma once
#include "symbol.h"

struct tagBV;
struct tagSYM;
enum tagMEMPOOL { MP_HEAP = 0 };




struct tagMOD {
    char field_0[0x364];
    unsigned char vex;
    char field_365[0x33];
    unsigned char flags;
};

struct RegisterEntry { char data[100]; };
struct BuilderState {
    char field_0[0x848];
    tagMOD *module;
    char field_84c[0x113ec - 0x84c];
    RegisterEntry *registers;
};
unsigned long MapOpcode(unsigned long);
