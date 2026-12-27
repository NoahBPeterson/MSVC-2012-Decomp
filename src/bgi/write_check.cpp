// The name substituted for a failing function in a bounds-check message.
#include "fleet/bgi_s029.h"

// @ 0x101c97f0 exact
const char *__fastcall WriteCheckFailFunctionName(unsigned __int64 which)
{
    switch (which) {
    case 1:  return "_guard_check_write_failed1";
    case 2:  return "_guard_check_write_failed2";
    case 4:  return "_guard_check_write_failed4";
    default: return "_guard_check_write_failed";
    }
}
