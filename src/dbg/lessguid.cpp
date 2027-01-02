#include "guid.h"
#include <string.h>
class IdScopeManager {
public:
    struct LessGuid {
        bool operator()(const _GUID &a, const _GUID &b) const;
    };
};

// Orders GUIDs by their bytes.
// @ 0x101b30b0 exact
bool IdScopeManager::LessGuid::operator()(const _GUID &a, const _GUID &b) const
{
    return memcmp(&a, &b, sizeof(_GUID)) < 0;
}
