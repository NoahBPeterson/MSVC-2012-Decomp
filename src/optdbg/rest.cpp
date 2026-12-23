#include "fleet/optdbg_s039.h"

// @ 0x101daf00 open
// other: stub; the 100-byte AddLine uses the compiler's resume/append frame which is not reconstructed
void CodeViewInfo::BinaryAnnotation::AddLine(unsigned long a, unsigned long b, unsigned long c) { (void)a;(void)b;(void)c; }

namespace OptDbg {

// @ 0x101dcbf0 open
// other: stub; the 89-byte GetDbgSymbol is not reconstructed
SymDefRangeInfo *CDbgInfoGenerator::GetDbgSymbol(tagSYM *s) { (void)s; return 0; }

// @ 0x101dae80 open
// other: stub; the 126-byte AddDefRangeForParamAtEntry builds a GetDbgSymbol call and is not reconstructed
void CDbgInfoGenerator::AddDefRangeForParamAtEntry(Tuple *t) { (void)t; }

// (also written as 0x101daf70 in src/optdbg/symdefrange.cpp, exact there; that one counts)
// other: stub; the 67-byte AddReachingNameRanges is not reconstructed
void SymDefRangeInfo::AddReachingNameRanges(SYM_ENUM_e a, unsigned int b, unsigned int c, tagSYMBOL *d, unsigned int e, unsigned int f, RangeAttrib g) { (void)a;(void)b;(void)c;(void)d;(void)e;(void)f;(void)g; }

// @ 0x101dadd0 open
// other: stub; the 171-byte ReachingNameRange::operator< is not reconstructed
bool ReachingNameRange::operator<(const ReachingNameRange &o) const { (void)o; return false; }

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

// @ 0x101db980 open
// other: stub; not reconstructed
void CDbgInfoGenerator::EmitDebugInfo() {}

// @ 0x101dba70 open
// other: stub; not reconstructed
void CDbgInfoGenerator::EmitEnregGlobalsAndStatics() {}

// @ 0x101dbd50 open
// other: stub; not reconstructed
void CDbgInfoGenerator::ExposeImplicitDefinition(Tuple *t) { (void)t; }

// (also written as 0x101dbeb0 in src/optdbg/generator.cpp, open there; that one counts)
// other: stub; not reconstructed
void CDbgInfoGenerator::ExposeImplicitDefinition() {}

// @ 0x101dbf10 open
// other: stub; the 130-byte GenDbgInfoForLocBlk is not reconstructed
void CDbgInfoGenerator::GenDbgInfoForLocBlk(LocBlkList *l) { (void)l; }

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

// @ 0x101dcab0 open
// other: stub; not reconstructed
void CDbgInfoGenerator::GenerateSLocalSyms() {}

// @ 0x101dcb40 open
// other: stub; the 173-byte GetBaseRegisterOptimized is not reconstructed
tagSYM *CDbgInfoGenerator::GetBaseRegisterOptimized(::tagFUNC *f, tagSYM *a) { (void)f;(void)a; return 0; }

} // namespace OptDbg
