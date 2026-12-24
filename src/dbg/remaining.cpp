// Functions of dbg.obj that remain open.
// 0x101be860: HashedArray::ExtendTable is a template-heavy copy of a fixed-size array; source not reconstructed.
#include "dbg.h"

// @ 0x101bea10 open other: IdScopeManager::RecordExtraFile uses several STL map/vector template calls; source not reconstructed
void IdScopeManager::RecordExtraFile(tagSYMBOL *, unsigned long)
{
}

// @ 0x101bf140 open other: wmdb_procstart is a large emitter with TLS state and a chain of nested bit tests; source not reconstructed
namespace DebugInfoClasses {
void DebugSSymbols::wmdb_procstart(tagSYMBOL *)
{
}
}
