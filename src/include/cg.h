// Call graph (cg.obj). The nodes are functions, the edges are caller/callee relations, and each edge owns a list of
// call sites (one for each place in the caller that calls the callee).
#pragma once
#include "callgraphnode.h"
#include "callgraphcallsite.h"
#include "callgraphedge.h"
#include "fesymbol.h"
#include "access.h"

struct tagCALLGRAPHNODE;
struct CallGraphModule {
    char field_0[0x390];
    unsigned short order;
};

struct tagCALLGRAPHEDGE;
struct tagCALLGRAPHCALLSITE;




// The pool heads: the first field of every pooled item is its link in the free list.
extern AccessControlled<tagCALLGRAPHEDGE *, ValidateNoWorkerWrite> g_103e5f48;
extern AccessControlled<tagCALLGRAPHCALLSITE *, ValidateNoWorkerWrite> g_103e5f4c;
// The global list of all call graph nodes (CGnodes in the original).
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;

tagCALLGRAPHEDGE *CgFindCalleeEdge(tagCALLGRAPHNODE *caller, tagCALLGRAPHNODE *callee);
tagCALLGRAPHEDGE *CgFindCallerEdge(tagCALLGRAPHNODE *callee, tagCALLGRAPHNODE *caller);
tagCALLGRAPHEDGE *CgAllocCallee(tagCALLGRAPHNODE *callee);
tagCALLGRAPHEDGE *CgAllocCallEdge(tagCALLGRAPHNODE *caller, tagCALLGRAPHNODE *callee);
tagCALLGRAPHEDGE *CgAddCalleeEdge(tagCALLGRAPHEDGE *edge, tagCALLGRAPHNODE *node);
tagCALLGRAPHEDGE *CgAddCallerEdge(tagCALLGRAPHEDGE *edge, tagCALLGRAPHNODE *node);
void CgRemoveOneCallSite(tagCALLGRAPHCALLSITE *site);
void CgRemoveCallSites(tagCALLGRAPHEDGE *edge);
void CgRemoveCallerEdge(tagCALLGRAPHEDGE *edge, tagCALLGRAPHNODE *node);
tagCALLGRAPHEDGE *CgAddCallEdgeInteral(tagCALLGRAPHNODE *caller, tagSYMBOL *callee, int flag);
tagCALLGRAPHCALLSITE *CgAddCallSite(tagCALLGRAPHEDGE *edge, tagSYMBOL *sym, unsigned position);
tagCALLGRAPHEDGE *CgAddCalleeInteral(tagCALLGRAPHNODE *caller, tagSYMBOL *callee, int flag);
int MscNumFormalParameters(tagSYMBOL *sym);
