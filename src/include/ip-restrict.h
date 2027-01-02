// Interprocedural restrict analysis.
#pragma once
#include "callgraphedge.h"
#include "restrict_solver.h"

struct tagCALLGRAPHNODE;
struct tagCALLGRAPHEDGE;
struct tagFUNC;
struct tagSYMBOL;

struct EdgeIterator {
    tagCALLGRAPHEDGE *current;
    tagCALLGRAPHEDGE *operator->() const { return current; }
};
inline bool operator!=(const EdgeIterator &a, const EdgeIterator &b) { return a.current != b.current; }
inline EdgeIterator operator++(EdgeIterator &a) { ++a.current; return a; }

bool __fastcall UpdateRestrictness(tagCALLGRAPHNODE *node);
void __fastcall AppendToBottomUpWorkList(void *solver, tagCALLGRAPHNODE *node);
EdgeIterator __fastcall beginRealCalleeEdge(tagCALLGRAPHNODE *node);
EdgeIterator __fastcall endRealCalleeEdge(tagCALLGRAPHNODE *node);
bool __fastcall IsValidNode(void *graph, tagCALLGRAPHNODE *node);

namespace InterProceduralRestrictAnalysis {
void __fastcall SummarizeFunction(tagFUNC *func);
}
