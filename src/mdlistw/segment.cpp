// build: /Oi
// The directive that names a segment, chosen by the symbol's segment kind.
#include "fleet/mdlistw_s058.h"
#include <string.h>

// @ 0x101f4740 exact
const char *__fastcall WvmMdGetSegDirective(tagSYMBOL *symbol)
{
    const char *name;
    const char *result;
    switch (symbol->segmentKind_4c_c) {
    case 4: name = ConstName.value; result = ".rdataseg"; break;
    case 3: name = BssName.value;   result = ".bssseg"; break;
    case 1: name = DataName.value;  result = ".dataseg"; break;
    case 0: name = TextName.value;  result = ".textseg"; break;
    default: return 0;
    }
    if (strcmp(list_segnamestring(symbol), name))
        return result;
    return 0;
}
