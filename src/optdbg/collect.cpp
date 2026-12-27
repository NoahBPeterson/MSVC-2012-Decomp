// BinaryAnnotationEmitter::CollectBinaryAnnotation (optdbg.obj).
#include "fleet/optdbg_s038.h"

// The original calls the library's clear out of line.
template<> void std::vector<unsigned char, UTCPoolAllocator<8, unsigned char> >::clear();

namespace OptDbg {

// @ 0x101db1f0 exact
void BinaryAnnotationEmitter::CollectBinaryAnnotation(bool flag)
{
    if (!emit) {
        bytes.clear();
    } else {
        if (field_54 != field_58)
            CodeViewInfo::BinaryAnnotation::AddLine(field_48, field_54, field_58);
        Finish(flag);
    }
}

} // namespace OptDbg
