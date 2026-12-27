#pragma once
// What an option that may be given several times collects (kind LIST_OF in getflags/switches.cpp).
struct LIST {
    int count;
    void *items[200];           // 0x4, the texts
};
extern LIST CIl_List;           // the arguments of -Fl: the IL files of a /LTCG compilation
