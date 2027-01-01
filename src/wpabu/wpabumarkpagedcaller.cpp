// Records the paged code segment a function runs in and passes it on to the functions that call it.
#include "fesymbol.h"
struct tagCALLGRAPHNODE;
struct tagMOD {
    int field_0;
    int field_4;
    char field_8[0x10];
    int field_18;
    int field_1c;
    char field_20[0x368];
    unsigned char field_388;
};
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 1)
struct tagCALLEDGE {
    tagCALLEDGE *next;
    char field_4[8];
    tagCALLGRAPHNODE *caller;       // 0x0c
};
struct tagCALLGRAPHNODE {
    int field_0;
    tagSYMBOL *symbol;              // 0x04
    int field_8;
    tagCALLEDGE *callers;           // 0x0c
    char field_10[0x92];
    tagSYMBOL *pagedSegment;        // 0xa2; -1: more than one
};
#pragma pack(pop)
extern "C" __declspec(dllimport) int __cdecl strncmp(const char *, const char *, unsigned);
extern "C" int __cdecl strcmp(const char *, const char *);
#pragma intrinsic(strcmp)
tagSYMBOL *extract_base_text_segm(tagSYMBOL *segment);

// @ 0x1019b710 forced 0,1,2,3,4,5,6,25/7,8,9,10,11,12,13,14,15,16,18,17,19,20,21,22,23,24; reg t196 ecx
void WpaBUMarkPagedCaller(tagCALLGRAPHNODE *node, tagSYMBOL *segment)
{
    tagSYMBOL *own = node->pagedSegment;
    if (own == (tagSYMBOL *)-1)
        return;
    if (segment != (tagSYMBOL *)-1) {
        tagSYMBOL *text = node->symbol->segment;
        if (node->symbol->flags & 0x20)
            text = extract_base_text_segm(text);
        if (!own)
            own = strncmp(text->name, "PAGE", 4) == 0 ? text : 0;
        if (segment == own)
            return;
        if (!segment)
            segment = own;
        else if (own) {
            if (strcmp(segment->name, own->name) == 0)
                segment = own;
            else
                segment = (tagSYMBOL *)-1;
        }
    }
    if (node->pagedSegment != segment) {
        tagCALLEDGE *edge = node->callers;
        node->pagedSegment = segment;
        for (; edge; edge = edge->next) {
            tagSYMBOL *caller = edge->caller->symbol;
            if (caller->field_5c & 0x2080)
                WpaBUMarkPagedCaller(caller->entry, segment);
        }
    }
}
