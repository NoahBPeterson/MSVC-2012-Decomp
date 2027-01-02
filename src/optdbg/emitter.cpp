// BinaryAnnotationEmitter and CDbgInfoGenerator helpers (optdbg.obj).
#include "fleet/optdbg_s038.h"

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

namespace OptDbg {

// @ 0x101dcf30 exact
void BinaryAnnotationEmitter::VisitingSegmentStart(unsigned long a, tagSYMBOL *sym, unsigned long b)
{
    CollectBinaryAnnotation(false);
    VisitingStart();
    field_58 = 0;
    _ReadWriteBarrier(); // keeps the sym load after this store, as in the original
    field_50 = (unsigned long)sym;
    field_54 = 0;
    this->field_18 = a;
    this->state = 2;
    this->field_1c = 1;
    this->field_14 = this->field_4;
}

// @ 0x101dac80 exact
BinaryAnnotationEmitter::BinaryAnnotationEmitter(tagFUNC *f, int n, InlinedFrame *fr)
    : func(f), field_30(n), frame(fr), emit(false)
{
}

// @ 0x101dcf70 exact
void BinaryAnnotationEmitter::VisitingStart()
{
    func->x;
    field_4c = 0;
    field_44 = 0;
    field_48 = 0;
    field_50 = func->x;
    field_58 = 0;
    field_54 = 0;
}

} // namespace OptDbg
