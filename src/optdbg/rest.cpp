#include "fleet/optdbg_s039.h"

namespace OptDbg {

// (also written as 0x101daf70 in src/optdbg/symdefrange.cpp, exact there; that one counts)
// other: stub; the 67-byte AddReachingNameRanges is not reconstructed
void SymDefRangeInfo::AddReachingNameRanges(SYM_ENUM_e a, unsigned int b, unsigned int c, tagSYMBOL *d, unsigned int e, unsigned int f, RangeAttrib g) { (void)a;(void)b;(void)c;(void)d;(void)e;(void)f;(void)g; }

// (also written as 0x101db1f0 in src/optdbg/collect.cpp, open there; that one counts)
// other: stub; not reconstructed
void BinaryAnnotationEmitter::CollectBinaryAnnotation(bool a) { (void)a; }

// @ 0x101db230 open
// other: stub; the 512-byte CollectBinaryAnnotation is not reconstructed
void CDbgInfoGenerator::CollectBinaryAnnotation() {}

// @ 0x101db430 open
// other: stub; the 586-byte CollectDefRange is not reconstructed
void CDbgInfoGenerator::CollectDefRange(ReachingName::ReachingNamingDefInfo *a, tagSYMBOL *b, Tuple *c, unsigned int d) { (void)a;(void)b;(void)c;(void)d; }

// @ 0x101db6b0 open
// other: stub; not reconstructed
void CDbgInfoGenerator::DiscoverTrackingLocalSyms() {}

// @ 0x101dbd50 open
// other: stub; not reconstructed
void CDbgInfoGenerator::ExposeImplicitDefinition(Tuple *t) { (void)t; }

// (also written as 0x101dbeb0 in src/optdbg/generator.cpp, open there; that one counts)
// other: stub; not reconstructed
void CDbgInfoGenerator::ExposeImplicitDefinition() {}

// @ 0x101dbfa0 open
// other: stub; the 467-byte GenLocBlkWorkList is not reconstructed
CDbgInfoGenerator::LocBlkList *CDbgInfoGenerator::GenLocBlkWorkList() { return 0; }

// @ 0x101dcf90 open
// other: stub; the 432-byte VisitingTuple is not reconstructed
void BinaryAnnotationEmitter::VisitingTuple(Tuple *t, unsigned long a, int b, int c) { (void)t;(void)a;(void)b;(void)c; }

// @ 0x101dc180 open
// other: stub; not reconstructed
void CDbgInfoGenerator::GenSymDbgInfoForLocBlk(tagLOCBLK *b) { (void)b; }

// @ 0x101dc2c0 open
// other: stub; the 773-byte GenerateDefRangeSym is not reconstructed
void CDbgInfoGenerator::GenerateDefRangeSym(SYM_ENUM_e a, unsigned int b, unsigned int c, Array<CV_LVAR_ADDR_RANGE, 0x40> &d, tagSYMBOL *e) { (void)a;(void)b;(void)c;(void)d;(void)e; }

// @ 0x101dc730 open
// other: stub; not reconstructed
void CDbgInfoGenerator::GenerateProcSym() {}

// @ 0x101dc8b0 open
// other: stub; not reconstructed
void CDbgInfoGenerator::GenerateSDefRangeSym(SymDefRangeInfo *s) { (void)s; }

} // namespace OptDbg
