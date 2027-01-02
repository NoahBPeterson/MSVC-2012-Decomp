#include "context.h"
#pragma once
#include "module.h"
#include "symbol.h"

struct tagBV;
struct tagSYM;
enum tagMEMPOOL { MP_HEAP = 0 };





struct RegisterEntry { char data[100]; };
struct BuilderState {
    char field_0[0x848];
    tagMOD *module;
    char field_84c[0x113ec - 0x84c];
    RegisterEntry *registers;
};
unsigned long MapOpcode(unsigned long);
