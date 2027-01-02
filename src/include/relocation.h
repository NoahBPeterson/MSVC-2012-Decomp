#pragma once
struct tagSYMBOL;
// A place in the metadata or the debug information that the linker has to fill in.
struct Relocation {
    int kind;
    unsigned offset;
    tagSYMBOL *symbol;                     // 0x8: whose address goes there
    tagSYMBOL *target;
};
