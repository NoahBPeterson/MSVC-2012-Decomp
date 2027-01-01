#include "fesymbol.h"

class ValidateNoWorkerWrite {};
template <typename T, typename V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;

extern "C" __declspec(dllimport) int * __stdcall PogoDbGetLogicalModule();
extern "C" __declspec(dllimport) unsigned int __stdcall PogoDbLookupId(unsigned a, unsigned b, int c);

struct ProgInfo { char field_0[0x14]; unsigned int field_14; };
struct tagPROBEINFO {
    ProgInfo *field_0;
    char field_4[0xc];
    unsigned int field_10;
};
struct Module2 { char field_0[0x2f0]; int *field_2f0; };
struct FlowRecord { char field_0[4]; unsigned int field_4; unsigned short words[1]; };
extern "C" __declspec(dllimport) FlowRecord * __stdcall PogoDbReadLinearFlowInlinees(unsigned id);

// @ 0x102172b0 exact
int __fastcall PogoQueryLinearFlowInlinee(tagSYMBOL *sym, tagPROBEINFO *pi)
{
    ProgInfo *pinfo = pi->field_0;
    unsigned int symId = (unsigned int)sym->name;
    int *pmodule;
    if (Ltcg.value) {
        pmodule = ((Module2 *)sym->module)->field_2f0;
        if (!pmodule)
            return 0;
    } else {
        pmodule = PogoDbGetLogicalModule();
    }
    unsigned int id = PogoDbLookupId(symId, 0xfffff, *pmodule);
    if (!id)
        return 0;
    unsigned int target = pi->field_10;
    FlowRecord *rec = PogoDbReadLinearFlowInlinees(id);
    while (rec) {
        if (rec->field_4 == pinfo->field_14) {
            unsigned short *p = rec->words;
            unsigned short word = *p;
            if (word == 0)
                return 0;
            unsigned value = word; // The zero test and the ID comparison use separate registers.
            do {
                if ((unsigned short)value == target)
                    return 1;
                word = *++p;
                value = word;
            } while (word);
            return 0;
        }
        rec = PogoDbReadLinearFlowInlinees(0);
    }
    return 0;
}
