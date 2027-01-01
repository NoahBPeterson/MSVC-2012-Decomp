#include "callgraph.h"
struct tagSYMBOL;
struct tagCONSTGLOBINFO {
    tagSYMBOL *symbol;
    int field_4;
    unsigned char isConstant;
    char field_9[15];
};
struct tagCONSTPARAMINFO {
    unsigned char param;
    char field_1[23];
};
char *getmem(unsigned, unsigned);

// @ 0x1013bb00 forced 0,1,13,14,2,3,5,6,7,8,9,11,4,10,12; shrinkwrap off
void WpaCompressConstGlobInfo(tagCALLGRAPHNODE *node)
{
    tagCONSTGLOBINFO *info = node->constGlobals;
    if (!info)
        return;
    unsigned char count = 0;
    for (unsigned char i = 0; info[i].symbol; ++i)
        if (info[i].isConstant)
            ++count;
    if (!count) {
        node->constGlobals = 0;
        return;
    }
    unsigned char out = 0;
    tagCONSTGLOBINFO *copy = (tagCONSTGLOBINFO *)getmem(5, (count + 1) * sizeof(*info));
    for (unsigned char i = 0; info[i].symbol; ++i) {
        if (info[i].isConstant) {
            copy[out++] = info[i];
            if (out == count)
                break;
        }
    }
    copy[count].symbol = 0;
    node->constGlobals = copy;
}

// @ 0x1013bc90 forced 0,1,12,13,2,3,4,5,6,7,8,9,11,10; shrinkwrap off
void WpaCompressConstParamInfo(tagCALLGRAPHNODE *node)
{
    tagCONSTPARAMINFO *info = node->constParams;
    if (!info)
        return;
    unsigned char count = 0;
    for (unsigned char i = 0; info[i].param; ++i)
        if (info[i].param != 0xff)
            ++count;
    if (!count) {
        node->constParams = 0;
        return;
    }
    unsigned char out = 0;
    tagCONSTPARAMINFO *copy = (tagCONSTPARAMINFO *)getmem(5, (count + 1) * sizeof(*info));
    for (unsigned char i = 0; info[i].param; ++i) {
        if (info[i].param != 0xff) {
            copy[out++] = info[i];
            if (out == count)
                break;
        }
    }
    copy[count].param = 0;
    node->constParams = copy;
}
