// Checks whether a function entry tuple has a hidden __$ReturnUdt parameter.
#include <string.h>
#pragma intrinsic(strlen)

struct NameRef {
    int pad_00;
    const char *text; // 0x04
};

struct tagSYM {
    int pad_00;
    NameRef *name;    // 0x04
};

struct SymWrap {
    char pad_00[0x0c];
    tagSYM *sym;      // 0x0c
};

struct ParamRef {
    char pad_00[0x24];
    SymWrap *wrap;    // 0x24
};

struct ParamList {
    int pad_00;
    ParamList *next;  // 0x04
    char pad_08[0x1c];
    SymWrap *wrap;    // 0x24
};

class Tuple {
public:
    char pad_00[0x2c];
    ParamList *params; // 0x2c
};

// @ 0x10095c30 forced 0,1,2,3,8,9,10,12,13,4,5,6,7,11
tagSYM *__fastcall EntryHasReturnUDT(Tuple *entry)
{
    ParamList *p = entry->params;
    for (int i = 0; i < 2; i++) {
        if (p) {
            const char *name = p->wrap->sym->name->text;
            if (name) {
                const char *hit = strstr("__$ReturnUdt", name);
                if (hit && hit - "__$ReturnUdt" <= 1 && strlen(name) >= 0xb)
                    return p->wrap->sym;
                p = p->next;
            }
        }
    }
    return 0;
}
