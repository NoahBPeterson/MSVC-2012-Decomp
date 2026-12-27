// The compiler's state of one thread: one variable, tlsContext, in the original (globals-tls.obj), 76,208 bytes. It
// starts at offset 8 of the thread's block. The number behind each member is its offset in the block, as the code shows
// it: `[ecx + 0xdccc]` is tlsContext.func. A member whose meaning is unknown has that offset for a name.
//
// A structure that stands in here is an array of int with its type in the comment, so that this file needs no other header.
#pragma once

struct Aggregate;
struct AliasList;
struct BlockData;
struct Boundary;
struct ClusterSlot;
struct CmovIndir;
struct CommonState;
struct CseEntry;
struct CseRef;
struct DATABUF;
struct FreePoints;
struct Global;
struct GlobalNode;
struct GsNode;
struct HshEntry;
struct ILReader;
struct IOBUF;
struct InlineData;
struct IntervalNode;
struct ItfSymNode;
struct LabelList;
struct LiSrc;
struct LoopExitStruct;
struct LurInstrNode;
struct ManagedOffset;
struct Node;
struct Overlay;
struct PairingHeuristics;
struct RTCFRAMEDESC;
struct Removal;
struct RemovedTuple;
struct RtcUninitNode;
struct SDUTMP;
struct SSABLKLIST;
struct SYMBOLNODE;
struct Scope;
struct ScopeEntry;
struct SpillRange;
struct SpillRangeNode;
struct SsaDefUses;
struct StateEntry;
struct SymHshEntry;
struct TempEntry;
struct TryNest;
struct TupleLink;
struct TupleRefs;
struct WRNSYMLIST;
struct WvmTCStateRec;
struct _IMAGE_RELOCATION;
struct _eh_info;
struct _eh_try_info;
struct _iobuf;
struct callStubInfo;
struct casenode_st;
struct initil;
struct msnode;
struct symlist;
struct symtable;
struct tagASMINFO;
struct tagBESYMTAB;
struct tagBLKNEST;
struct tagBLOCK;
struct tagBLOCKSTACK;
struct tagBV;
struct tagCALLGRAPHNODE;
struct tagCANDIDATES;
struct tagCOBLOCKLIST;
struct tagCOFF_VIRTSECT;
struct tagCOMPONENT;
struct tagCONS_CELL;
struct tagDAGEDGE;
struct tagDAGGRAPH;
struct tagDAGMEMREFLIST;
struct tagDAGNODE;
struct tagDAGSYMLIST;
struct tagDDEdge;
struct tagDEFLIST;
struct tagEIT;
struct tagFUNC;
struct tagFUNCLOC;
struct tagGLOBLIST;
struct tagGOPTLIST;
struct tagHASHBUCKET;
struct tagHASHENTRY;
struct tagHOTZONE;
struct tagIFILE;
struct tagIMMEDHASH;
struct tagINL_WARNING;
struct tagLINERANGE;
struct tagLOCBLK;
struct tagLOOP;
struct tagLSRAINTERVAL;
struct tagListFuncTable;
struct tagMOD;
struct tagNCOLDDSSYM;
struct tagNCOLLIFETIME;
struct tagNCOLMINLIVE;
struct tagNCOLPHYSREGAVAILS;
struct tagNCOLRANGE;
struct tagNCOLTUPNUMLIST;
struct tagNCOLTUPRGN;
struct tagNODE;
struct tagOPSCHEDINFO;
struct tagOPTRENAME;
struct tagPAS;
struct tagPASBVPAIR;
struct tagPGDFUNCRECORD;
struct tagPOGOCALLSITE;
struct tagPOGOVALUEPROBE;
struct tagREGION;
struct tagREGIONLIST;
struct tagSBV;
struct tagSEGDSCR;
struct tagSEHINFO;
struct tagSSRMAP;
struct tagSYM;
struct tagSYMBOL;
struct tagSYMINFO;
struct tagSYMLIST;
struct tagSYMTAB;
struct tagTUPLIST;
struct tagTUPSTACK;
struct tagVALTABLEENTRY;
class IndirMap;
class Tuple;
class VectorizerDiagnosticManager;
union tagNCOLTRACE;

struct CContext {
    int pools[0xeb];                                // 0x8: struct pool_header[47]: memory pools of this thread
    unsigned long worker;                           // 0x3b4
    tagSYMLIST *freeSymLists;                       // 0x3b8: free list entries
    tagSYMBOL *freeSymbols[34];                     // 0x3bc: by kind
    initil *freeInits;                              // 0x444
    tagSSRMAP *freeSsrMaps;                         // 0x448
    tagHASHBUCKET *freeBuckets;                     // 0x44c
    tagSBV *firstFreeNode[47];                      // 0x450: of the sparse bit vectors, by memory pool
    tagSBV *lastFreeNode[47];                       // 0x50c: their tails
    tagBV *freeVectors[47];                         // 0x5c8: by memory pool
    tagDAGSYMLIST *freeDagSyms;                     // 0x684
    tagDAGMEMREFLIST *freeDagMemRefs;               // 0x688
    tagCALLGRAPHNODE *freeCallNodes;                // 0x68c: free list entries
    void *freeList690;                              // 0x690: PooledMemoryAllocatorFreelist, as the next three
    void *freeList694;                              // 0x694
    void *freeList698;                              // 0x698
    void *freeList69c;                              // 0x69c
    void *freeList6a0;                              // 0x6a0: the same
    char pad_6a4[0x4];
    int tls_6a8;                                    // 0x6a8
    void *streams;                                  // 0x6ac: a std::map from _iobuf * to a stream of text
    void *warnings;                                 // 0x6b0: a std::map from tagMOD * to WARNING_TABLE
    tagBLOCK *tls_6b4;                              // 0x6b4
    void *openSources[10];                          // 0x6b8: the one used longest ago first
    int openCount;                                  // 0x6e0
    char pad_6e4[0x4];
    void *tls_6e8;                                  // 0x6e8: a second stream
    int tls_6ec;                                    // 0x6ec
    int tls_6f0;                                    // 0x6f0
    int tls_6f4;                                    // 0x6f4
    char pad_6f8[0x4];
    Tuple *freeTuples[0x55];                        // 0x6fc: by size in bytes
    tagMOD *module;                                 // 0x850: the module that is compiled
    void *moduleName;                               // 0x854: the name of the module
    void *symbolMap[0x400];                         // 0x858: FESYMMAP: from the numbers of the front end to symbols
    char nameBuffer[0x1020];                        // 0x1858: the undecorated name
    char managedName[0x1020];                       // 0x2878: the name of the class
    unsigned short wideName[0x1020];                // 0x3898: the buffer for wide names
    int symIndex;                                   // 0x58d8: the bucket that the iterator over the symbol table stands at
    tagSYMBOL *symCur;                              // 0x58dc
    tagSYMTAB *symTab;                              // 0x58e0
    tagCOFF_VIRTSECT *section;                      // 0x58e4
    long tls_58e8;                                  // 0x58e8
    tagIFILE *tls_58ec;                             // 0x58ec
    int makesChecksums;                             // 0x58f0: checksums are made
    char pad_58f4[0x4];
    _IMAGE_RELOCATION *newReloc;                    // 0x58f8
    int tls_58fc[5];                                // 0x58fc: _IMAGE_AUX_SYMBOL_EX
    int tls_5910[4];                                // 0x5910: tagCOFF_SYM
    unsigned long tls_5920;                         // 0x5920
    char tls_5924[0x70];                            // 0x5924: tagSYMBOL
    char pad_5994[0x3ee4];
    _iobuf *tls_9878;                               // 0x9878: the stream for debug output
    tagSYMBOL *firstLine;                           // 0x987c: the line that was read last
    tagSYMBOL *curLine;                             // 0x9880: where the last lookup stopped
    IOBUF *stream;                                  // 0x9884
    int markOffset;                                 // 0x9888
    int markLine;                                   // 0x988c
    int tls_9890;                                   // 0x9890
    LiSrc *tls_9894;                                // 0x9894: the current one
    unsigned short *tls_9898;                       // 0x9898
    tagSYMBOL *segment;                             // 0x989c: the one being listed
    int column;                                     // 0x98a0: the output column
    tagListFuncTable *tls_98a4;                     // 0x98a4
    char tls_98a8[0x1037];                          // 0x98a8: the text SymName returns
    char pieceName[0x1037];                         // 0xa8df: the name of a piece of a symbol
    char pad_b916[0x2];
    tagSYMBOL *forwardedSym;                        // 0xb918: the placeholder "deadArgument" that stands for the source of a dead argument
    char pad_b91c[0x34];
    int hasGuards;                                  // 0xb950
    int tls_b954[2];                                // 0xb954
    int unsafeLocals[4];                            // 0xb95c: _tag_NSYMLIST
    int tls_b96c[4];                                // 0xb96c: _tag_NSYMLIST
    int tls_b97c;                                   // 0xb97c
    char pad_b980[0x18];
    int flatScan[5];                                // 0xb998: FlatScan
    char pad_b9ac[0x8];
    tagSBV *tls_b9b4;                               // 0xb9b4
    unsigned tls_b9b8[2];                           // 0xb9b8
    tagBV **postDoms;                               // 0xb9c0
    char tls_b9c4[0x101e];                          // 0xb9c4
    char pad_c9e2[0x22];
    DATABUF *tls_ca04;                              // 0xca04
    tagCOBLOCKLIST *freeBlockLists;                 // 0xca08
    tagDEFLIST *freeDefLists;                       // 0xca0c
    tagGLOBLIST *freeGlobLists;                     // 0xca10
    tagCOMPONENT *components;                       // 0xca14
    int colorBlockCount;                            // 0xca18
    tagBV *newSplits;                               // 0xca1c
    tagSYM *globregs[0x400];                        // 0xca20: hash table by global register number
    tagSYM *uncolored;                              // 0xda20
    int nothingToColor;                             // 0xda24
    tagBV *wantSameReg;                             // 0xda28: the values that want the register chosen next
    tagDEFLIST *lastUseCopies;                      // 0xda2c: copies that end a value there
    tagDAGGRAPH *graph;                             // 0xda30
    tagDAGNODE *tls_da34;                           // 0xda34
    tagDAGNODE *tls_da38;                           // 0xda38
    tagDAGNODE *tls_da3c;                           // 0xda3c
    tagDAGNODE *lastVolatile;                       // 0xda40
    unsigned tls_da44;                              // 0xda44
    unsigned nNodes;                                // 0xda48
    int nEdges;                                     // 0xda4c
    void (__fastcall *nodeFn)(tagDAGNODE *);        // 0xda50
    void (__fastcall *edgeFn)(tagDAGNODE *, tagDAGNODE *, tagDAGEDGE *, unsigned);// 0xda54
    tagDAGSYMLIST *references;                      // 0xda58
    tagDAGSYMLIST *refTail;                         // 0xda5c
    tagDAGSYMLIST *tls_da60;                        // 0xda60
    tagDAGSYMLIST *defTail;                         // 0xda64
    void *memoryReads[2];                           // 0xda68: first and last
    void *memoryWrites[2];                          // 0xda70: first and last
    int (__fastcall *unitFn)(Tuple *);              // 0xda78
    int (__fastcall *latencyFn)(tagDAGNODE *);      // 0xda7c
    char pad_da80[0x80];
    symtable *temporaries;                          // 0xdb00
    char pad_db04[0x8];
    symlist *freeTemporaries;                       // 0xdb0c
    TupleLink *tls_db10;                            // 0xdb10
    Tuple *ehFlagInits;                             // 0xdb14: the last instruction that clears an EH flag
    Tuple *tls_db18;                                // 0xdb18
    int tls_db1c;                                   // 0xdb1c
    _eh_try_info *tls_db20;                         // 0xdb20: the last try that has ended
    _eh_try_info *openTries;                        // 0xdb24: the stack of open tries
    Tuple *tls_db28;                                // 0xdb28
    int nextState;                                  // 0xdb2c
    int tls_db30;                                   // 0xdb30
    _eh_info *asynchronousEh;                       // 0xdb34: the state of kind 4 that later ones share
    _eh_try_info *tls_db38;                         // 0xdb38: the first try that has ended
    _eh_info *tls_db3c;                             // 0xdb3c
    _eh_info *ehState;                              // 0xdb40: the top of the stack of states
    int dtorCount;                                  // 0xdb44
    int funcletCount;                               // 0xdb48: numbers the label names
    Tuple *ehFlags;                                 // 0xdb4c
    _eh_info *ehBuckets[32];                        // 0xdb50
    char pad_dbd0[0x4];
    tagLOCBLK *lineBase;                            // 0xdbd4: the block being written
    tagSYMLIST *firstDeferred;                      // 0xdbd8: the first of the symbols that are written later
    tagSYMLIST *lastDeferred;                       // 0xdbdc
    int tls_dbe0;                                   // 0xdbe0: the next try level
    int ehDepth;                                    // 0xdbe4: how many EH constructs are open
    Tuple *sehLabel;                                // 0xdbe8: the label that ends the function
    ScopeEntry *scopes;                             // 0xdbec: the open scopes
    ScopeEntry *freeScopes;                         // 0xdbf0
    tagSEHINFO *tries;                              // 0xdbf4: every try of the function
    int tls_dbf8;                                   // 0xdbf8
    StateEntry *tls_dbfc;                           // 0xdbfc
    int tls_dc00[16];                               // 0xdc00: the 16 buckets of the thread's fact hash
    unsigned long tls_dc40;                         // 0xdc40: the opcode that is factored
    unsigned long tls_dc44;                         // 0xdc44: the opcode of the unary operation around it
    int arcCount;                                   // 0xdc48: arcs in the function
    int tls_dc4c;                                   // 0xdc4c
    unsigned blockCount;                            // 0xdc50: number of blocks
    int tls_dc54;                                   // 0xdc54
    char pad_dc58[0x4];
    LabelList *tls_dc5c;                            // 0xdc5c
    int exitGotosChanged;                           // 0xdc60
    Tuple *tls_dc64;                                // 0xdc64
    Tuple *tls_dc68;                                // 0xdc68: the last branch that was changed here
    LoopExitStruct *loopExits;                      // 0xdc6c
    unsigned char *loopEntries;                     // 0xdc70: by block: an arc from outside the loop enters it
    tagLOOP **backArcs;                             // 0xdc74: by arc: the loop it is a back arc of
    unsigned char *lastExits;                       // 0xdc78
    char *zeroTripTests;                            // 0xdc7c: by block
    char pad_dc80[0x18];
    unsigned tls_dc98;                              // 0xdc98: TupleType
    char pad_dc9c[0x4];
    unsigned pointerType;                           // 0xdca0: TupleType
    unsigned referenceType;                         // 0xdca4: TupleType
    int keepOneSpecialLabel;                        // 0xdca8
    int tls_dcac;                                   // 0xdcac
    int sourceLine;                                 // 0xdcb0: of the statement that is compiled, in the file
    int tls_dcb4;                                   // 0xdcb4
    int tls_dcb8;                                   // 0xdcb8
    int line;                                       // 0xdcbc: the same, counted from the start of the function
    unsigned savedLine;                             // 0xdcc0: a copy of it
    unsigned short *tls_dcc4;                       // 0xdcc4
    int tls_dcc8;                                   // 0xdcc8
    tagFUNC *func;                                  // 0xdccc: the function that is compiled
    tagFUNC *tls_dcd0;                              // 0xdcd0: a function too; in most places the same one
    int runtimeChecks;                              // 0xdcd4
    int putShorteningConverts;                      // 0xdcd8
    int rtcStackVerify;                             // 0xdcdc
    int uninitChecks;                               // 0xdce0: whether uninitialised uses are recorded for /RTCu
    tagSYM **rethrowVars;                           // 0xdce4: by handler index, as the next two
    tagSYM **storageVars;                           // 0xdce8
    tagSYM **codeVars;                              // 0xdcec
    unsigned char optLevel;                         // 0xdcf0
    char pad_dcf1[0x3];
    int optimizing;                                 // 0xdcf4: global optimisation of this function is on
    int tls_dcf8;                                   // 0xdcf8
    int tls_dcfc;                                   // 0xdcfc
    int tls_dd00;                                   // 0xdd00
    int optimizeG;                                  // 0xdd04
    int favorSpeed;                                 // 0xdd08: the same, for speed
    int defaultInt;                                 // 0xdd0c
    int stackCheck;                                 // 0xdd10
    int temp_base;                                  // 0xdd14: size of the locals
    unsigned tls_dd18;                              // 0xdd18
    tagSYMBOL *tls_dd1c;                            // 0xdd1c
    int tls_dd20;                                   // 0xdd20
    tagSYMBOL *funcSymbol;                          // 0xdd24: the function being compiled
    int inlining;                                   // 0xdd28
    int tls_dd2c;                                   // 0xdd2c
    int compilingInlinee;                           // 0xdd30: compiling an inlinee
    int tls_dd34;                                   // 0xdd34
    int tls_dd38;                                   // 0xdd38
    int tls_dd3c;                                   // 0xdd3c
    int tls_dd40;                                   // 0xdd40
    int tls_dd44;                                   // 0xdd44
    int level;                                      // 0xdd48: the current level
    tagBV *exitLive;                                // 0xdd4c
    tagBV *tls_dd50;                                // 0xdd50
    tagBV *tls_dd54;                                // 0xdd54
    tagBV *tls_dd58;                                // 0xdd58
    tagBV *aliasKill;                               // 0xdd5c
    tagBV *aliasLive;                               // 0xdd60
    tagBV *availableAtEnd;                          // 0xdd64: the values that are available at the end of the block
    tagBV *tls_dd68;                                // 0xdd68: killed and not computed again
    tagBV *killedInBlock;                           // 0xdd6c: killed somewhere in the block
    tagBV *tls_dd70;                                // 0xdd70
    tagBV *tls_dd74;                                // 0xdd74
    tagBV *altered;                                 // 0xdd78: the variables the loop alters
    tagBV *alteredPas;                              // 0xdd7c: the points-at sets it has seen altered
    tagSYM *deadIndirs;                             // 0xdd80
    unsigned char tls_dd84;                         // 0xdd84
    unsigned char inLoop;                           // 0xdd85
    char pad_dd86[0x2];
    unsigned tls_dd88;                              // 0xdd88
    tagBV *tls_dd8c;                                // 0xdd8c: the induction variables
    tagBV *tls_dd90;                                // 0xdd90
    tagBV *inductionVariables;                      // 0xdd94
    tagBV *tls_dd98;                                // 0xdd98: the keys of the induction variables
    tagBV *tls_dd9c;                                // 0xdd9c: variables known not to be induction variables
    tagBV *cantCopyProp;                            // 0xdda0
    tagBV *tls_dda4;                                // 0xdda4
    tagBV *tls_dda8;                                // 0xdda8
    tagBV *tls_ddac;                                // 0xddac
    tagBV *tls_ddb0;                                // 0xddb0
    tagBV *tls_ddb4;                                // 0xddb4
    tagBV *testSet;                                 // 0xddb8: the candidates before this loop
    tagBV *tls_ddbc;                                // 0xddbc
    tagGOPTLIST *tls_ddc0;                          // 0xddc0: the candidates
    tagGOPTLIST *tls_ddc4;                          // 0xddc4: the scratch tuples
    tagGOPTLIST *tls_ddc8;                          // 0xddc8: the tuples to delete
    tagGOPTLIST *tls_ddcc;                          // 0xddcc
    tagSYM *tls_ddd0;                               // 0xddd0: -1 ends the list
    Tuple *tls_ddd4;                                // 0xddd4
    char pad_ddd8[0x8];
    unsigned char tls_dde0;                         // 0xdde0
    char pad_dde1[0x3];
    Tuple *calcBegin;                               // 0xdde4: the calculation list
    Tuple *calcList;                                // 0xdde8: the end of that list
    Tuple *tls_ddec;                                // 0xddec: the head of a scratch list
    Tuple *tls_ddf0;                                // 0xddf0: its tail
    int tls_ddf4;                                   // 0xddf4
    Tuple *tls_ddf8;                                // 0xddf8: the variable that holds the loop count
    Tuple *finalCtl;                                // 0xddfc
    unsigned tls_de00;                              // 0xde00: the type of loop counts, a TupleType
    unsigned char tls_de04;                         // 0xde04
    char pad_de05[0x3];
    tagBV *available;                               // 0xde08: values that are available
    tagBV *killed;                                  // 0xde0c: the symbols that were killed, when somebody asks for them
    tagBV *tls_de10;                                // 0xde10: candidates for equivalence classes
    tagBV *tls_de14;                                // 0xde14: symbols altered in the loop
    tagBV *tls_de18;                                // 0xde18: available symbols
    tagBV *tls_de1c;                                // 0xde1c: symbols altered in the loop
    tagBV *liveOut;                                 // 0xde20: live-out symbols
    int trackLiveOut;                               // 0xde24
    tagBV *headerSet;                               // 0xde28: symbols invariant in the loop
    tagBV *exitSet;                                 // 0xde2c
    tagBV *tls_de30;                                // 0xde30: symbols safe to compute where the block dominates the exits
    tagSYMINFO *tls_de34;                           // 0xde34
    tagBV *tls_de38;                                // 0xde38
    tagBV *tls_de3c;                                // 0xde3c: the candidate symbols
    Tuple *nextTuple;                               // 0xde40: where the pass goes on
    tagGOPTLIST *tls_de44;                          // 0xde44: instructions waiting to be folded again
    int domValid;                                   // 0xde48: 0: set-up, 1 to 3: the passes over the blocks
    unsigned generation;                            // 0xde4c: one number for each instruction
    unsigned char rebuildGraph;                     // 0xde50: the graph has to be built again
    char pad_de51[0x3];
    Tuple *initializerPlace;                        // 0xde54: where new initialisations go
    unsigned char sharesCse;                        // 0xde58: common subexpressions are shared
    unsigned char comparesOnly;                     // 0xde59: only compares are shared
    unsigned char inCodeMotion;                     // 0xde5a: nothing becomes available
    unsigned char tls_de5b;                         // 0xde5b
    unsigned char foldBranches;                     // 0xde5c
    unsigned char foldCompares;                     // 0xde5d
    unsigned char foldReturns;                      // 0xde5e: every return so far gives a constant
    unsigned char inLoopOpt;                        // 0xde5f
    unsigned char tls_de60;                         // 0xde60
    unsigned char tls_de61;                         // 0xde61
    unsigned char skipFour;                         // 0xde62
    unsigned char tls_de63;                         // 0xde63
    unsigned char storeDied;                        // 0xde64
    unsigned char enableClass12;                    // 0xde65
    unsigned char loopStoreDied;                    // 0xde66
    unsigned char tls_de67;                         // 0xde67
    tagBLOCK *instrBlock;                           // 0xde68: the block being worked on
    int tls_de6c;                                   // 0xde6c
    tagGOPTLIST *freeNodes;                         // 0xde70: free list nodes
    tagGOPTLIST *tls_de74;                          // 0xde74: the statements to optimise again
    tagGOPTLIST *deadBlocks;                        // 0xde78: blocks whose arcs the redirection left to delete
    tagBV *tls_de7c;                                // 0xde7c: the globals with an initialiser that are read
    tagHASHENTRY *tls_de80[32];                     // 0xde80
    tagBV *globregsOfClass[8];                      // 0xdf00: by register class
    tagSYM *freeGlobreg;                            // 0xdf20
    tagLOOP *loops;                                 // 0xdf24
    tagBV *tls_df28;                                // 0xdf28
    tagBV *tls_df2c;                                // 0xdf2c
    unsigned char tls_df30;                         // 0xdf30
    char pad_df31[0x3];
    int noreg[25];                                  // 0xdf34: tagSYM: stands for "no register"
    unsigned counter;                               // 0xdf98
    tagSYM **tls_df9c;                              // 0xdf9c: by symbol number
    tagIMMEDHASH *immediates[64];                   // 0xdfa0
    int tls_e0a0;                                   // 0xe0a0
    unsigned tls_e0a4;                              // 0xe0a4
    char pad_e0a8[0x4];
    tagBV *tls_e0ac;                                // 0xe0ac
    char pad_e0b0[0x4];
    RtcUninitNode *tls_e0b4;                        // 0xe0b4
    unsigned tls_e0b8;                              // 0xe0b8
    unsigned tls_e0bc;                              // 0xe0bc
    Tuple **flagVars;                               // 0xe0c0
    RTCFRAMEDESC *frameDescriptors;                 // 0xe0c4
    int tls_e0c8;                                   // 0xe0c8
    char pad_e0cc[0x1c];
    int tls_e0e8[2];                                // 0xe0e8
    void *tls_e0f0[101];                            // 0xe0f0: the buckets of a hash table
    unsigned tls_e284;                              // 0xe284
    int tls_e288;                                   // 0xe288
    int tls_e28c;                                   // 0xe28c
    void *tls_e290;                                 // 0xe290
    tagBV **tls_e294;                               // 0xe294: by pas number
    tagBV **aliasSets;                              // 0xe298: by pas number: the symbols that the memory locations cover
    tagBV **tls_e29c;                               // 0xe29c
    tagBV **tls_e2a0;                               // 0xe2a0
    tagBV *tls_e2a4;                                // 0xe2a4
    tagBV *tls_e2a8;                                // 0xe2a8
    tagBV *killedByCalls;                           // 0xe2ac
    tagBV *tls_e2b0;                                // 0xe2b0
    Tuple *keySources[0x200];                       // 0xe2b4: the source operands of the key being made
    tagPASBVPAIR *tls_eab4;                         // 0xeab4
    int tls_eab8;                                   // 0xeab8
    tagBV *tls_eabc;                                // 0xeabc
    tagBV *tls_eac0;                                // 0xeac0
    IndirMap *tls_eac4;                             // 0xeac4: for a base pointer, the symbols equal to it
    char pad_eac8[0x10];
    int tls_ead8;                                   // 0xead8: the instructions of the function to be inlined
    int inlineSize;                                 // 0xeadc: the instructions of the caller
    int instrCount;                                 // 0xeae0
    int tls_eae4;                                   // 0xeae4: from here to 0xeb9c: the settings of the inliner (tagINLINECONSTS)
    int tls_eae8;                                   // 0xeae8
    int tls_eaec;                                   // 0xeaec
    int tls_eaf0;                                   // 0xeaf0
    int tls_eaf4;                                   // 0xeaf4
    int tls_eaf8;                                   // 0xeaf8
    int tls_eafc;                                   // 0xeafc
    int tls_eb00;                                   // 0xeb00
    int tls_eb04;                                   // 0xeb04
    int tls_eb08;                                   // 0xeb08
    int tls_eb0c;                                   // 0xeb0c
    int tls_eb10;                                   // 0xeb10
    int tls_eb14;                                   // 0xeb14
    int tls_eb18;                                   // 0xeb18
    int tls_eb1c;                                   // 0xeb1c
    int tls_eb20;                                   // 0xeb20
    int tls_eb24;                                   // 0xeb24
    int tls_eb28;                                   // 0xeb28
    int tls_eb2c;                                   // 0xeb2c
    int tls_eb30;                                   // 0xeb30
    int tls_eb34;                                   // 0xeb34
    int tls_eb38;                                   // 0xeb38
    int tls_eb3c;                                   // 0xeb3c
    int tls_eb40;                                   // 0xeb40: the largest loop that is still inlined
    int tls_eb44;                                   // 0xeb44
    int tls_eb48;                                   // 0xeb48
    int tls_eb4c;                                   // 0xeb4c
    int tls_eb50;                                   // 0xeb50
    int branchCost;                                 // 0xeb54
    int selectCost;                                 // 0xeb58
    int tls_eb5c;                                   // 0xeb5c
    int tls_eb60;                                   // 0xeb60
    int tls_eb64;                                   // 0xeb64
    unsigned char tls_eb68;                         // 0xeb68
    char pad_eb69[0x3];
    unsigned char tls_eb6c;                         // 0xeb6c
    char pad_eb6d[0x3];
    int tls_eb70;                                   // 0xeb70
    int tls_eb74;                                   // 0xeb74
    int tls_eb78;                                   // 0xeb78
    int tls_eb7c;                                   // 0xeb7c
    int tls_eb80;                                   // 0xeb80
    int tls_eb84;                                   // 0xeb84
    int tls_eb88;                                   // 0xeb88
    int tls_eb8c;                                   // 0xeb8c
    int tls_eb90;                                   // 0xeb90
    int tls_eb94;                                   // 0xeb94
    int tls_eb98;                                   // 0xeb98
    int tls_eb9c;                                   // 0xeb9c
    int baseDepth;                                  // 0xeba0
    int tls_eba4;                                   // 0xeba4
    tagINL_WARNING *warningHead;                    // 0xeba8: the warnings asked for
    tagINL_WARNING **warningTail;                   // 0xebac
    tagINL_WARNING *warningFree;                    // 0xebb0
    int pogoEdited;                                 // 0xebb4
    int tls_ebb8;                                   // 0xebb8
    tagMOD *tls_ebbc;                               // 0xebbc: the inlinee's module
    int hasPas;                                     // 0xebc0
    unsigned tls_ebc4;                              // 0xebc4: highest PAS index allocated
    tagBV **tls_ebc8;                               // 0xebc8: one bit vector per PAS index
    int tls_ebcc;                                   // 0xebcc
    unsigned setsCapacity;                          // 0xebd0
    char pad_ebd4[0x8];
    int stacked;                                    // 0xebdc: some symbols share a stack slot
    int unknownEffect;                              // 0xebe0
    GlobalNode *tls_ebe4;                           // 0xebe4: used unaliased globals
    GlobalNode *tls_ebe8;                           // 0xebe8: restrict user variables
    ManagedOffset *tls_ebec;                        // 0xebec
    tagPAS **pasLists;                              // 0xebf0: a list per pas
    tagBV **pasSets;                                // 0xebf4: a bit vector per pas
    tagBV *symSets;                                 // 0xebf8
    tagBV *tls_ebfc;                                // 0xebfc
    tagBV *activeSymSets;                           // 0xec00: symbols of the set
    tagBV *modeTwo;                                 // 0xec04
    tagBV *modeOne;                                 // 0xec08
    const unsigned char *firstTable;                // 0xec0c: flags of indirect pas indices
    tagBV *secondTable;                             // 0xec10: flags of direct pas indices
    tagBV *liveOutside;                             // 0xec14: symbols that are live outside the function's normal flow
    tagBV *tls_ec18;                                // 0xec18
    void *pasMap;                                   // 0xec1c: the map table
    unsigned fieldsCapacity;                        // 0xec20
    Removal *removals;                              // 0xec24
    void *pasDefinitions;                           // 0xec28: the table of PAS entries
    unsigned firstIndirect;                         // 0xec2c: lowest indirect descriptor
    tagSYM *tls_ec30;                               // 0xec30
    tagSYM *tls_ec34;                               // 0xec34
    tagSYM *aliasSym;                               // 0xec38: 0 until AllocateSymAliasInfoStructs ran
    unsigned safePas;                               // 0xec3c
    unsigned volatileSet;                           // 0xec40
    tagSYM *scopeSyms;                              // 0xec44
    unsigned tls_ec48;                              // 0xec48: the pas number the map table starts at
    unsigned lastAddressPas;                        // 0xec4c
    unsigned symCount;                              // 0xec50
    unsigned tls_ec54;                              // 0xec54
    tagSYM *tls_ec58;                               // 0xec58
    tagSYM *tls_ec5c;                               // 0xec5c
    unsigned lower;                                 // 0xec60: highest PAS number filed
    unsigned defCount;                              // 0xec64
    unsigned tls_ec68;                              // 0xec68: the first number that belongs to a symbol
    unsigned volatileSymbolPas;                     // 0xec6c
    int mergeAliases;                               // 0xec70
    int hasBarrier;                                 // 0xec74
    char *tls_ec78;                                 // 0xec78
    unsigned char compareFields;                    // 0xec7c: a mode of the interference test, off while the loop is walked
    char pad_ec7d[0x3];
    RemovedTuple *tls_ec80;                         // 0xec80: list of definitions made
    tagBV *tls_ec84;                                // 0xec84
    tagBV *pasInterf;                               // 0xec88
    tagBV *tls_ec8c;                                // 0xec8c
    unsigned tls_ec90;                              // 0xec90
    tagBV *tls_ec94;                                // 0xec94
    tagBV *tls_ec98;                                // 0xec98
    unsigned lastValue;                             // 0xec9c: counter of the values made
    char pad_eca0[0x4];
    unsigned tls_eca4;                              // 0xeca4
    unsigned tls_eca8;                              // 0xeca8
    unsigned tls_ecac;                              // 0xecac
    unsigned tls_ecb0;                              // 0xecb0
    CseEntry *valueTable;                           // 0xecb4: the value table, 16 bytes an entry
    ItfSymNode *tls_ecb8;                           // 0xecb8: head of the list
    ItfSymNode *tls_ecbc;                           // 0xecbc: first node ever added
    ItfSymNode *freeList;                           // 0xecc0: free nodes
    unsigned nextValue;                             // 0xecc4: entries used
    CseRef **tls_ecc8;                              // 0xecc8: references by value number
    unsigned refCount;                              // 0xeccc: entries used
    tagBV **paramPas;                               // 0xecd0: what each parameter leads to
    int paramCount;                                 // 0xecd4: the number of parameters
    Aggregate *aggregates;                          // 0xecd8
    tagBV *tls_ecdc;                                // 0xecdc: bit vector of aggregate pas indices
    int leafPasMerge;                               // 0xece0
    int tls_ece4;                                   // 0xece4
    tagTUPLIST *tls_ece8;                           // 0xece8: the scopes that have ended
    AliasList *tls_ecec;                            // 0xecec: the list of symbol numbers
    tagBV *tls_ecf0;                                // 0xecf0
    tagASMINFO *asmInfo;                            // 0xecf4: the asynchronous-EH record list
    tagBV *tls_ecf8;                                // 0xecf8
    tagBV *tls_ecfc;                                // 0xecfc
    int maxLoopDepth;                               // 0xed00: maximum loop depth
    int tailsFixed;                                 // 0xed04
    int tls_ed08;                                   // 0xed08
    tagVALTABLEENTRY *tls_ed0c;                     // 0xed0c: by definition number
    void **chains;                                  // 0xed10: the uses of each definition
    unsigned char *tls_ed14;                        // 0xed14: a byte for each, all ones at first
    char pad_ed18[0xc];
    int tls_ed24;                                   // 0xed24
    Node *tls_ed28;                                 // 0xed28
    tagSYMLIST *tls_ed2c;                           // 0xed2c: free list nodes
    tagLSRAINTERVAL *tls_ed30;                      // 0xed30
    int physicalDefs;                               // 0xed34
    unsigned instructionCount;                      // 0xed38
    Tuple **tls_ed3c;                               // 0xed3c
    unsigned *blockByPosition;                      // 0xed40
    int symbolCount;                                // 0xed44
    IntervalNode *tls_ed48;                         // 0xed48
    FreePoints *freeRefs;                           // 0xed4c
    int globalCount;                                // 0xed50
    Global **tls_ed54;                              // 0xed54
    tagBLOCKSTACK *tls_ed58;                        // 0xed58
    char pad_ed5c[0x4];
    tagBV *divisionLines;                           // 0xed60: lines warned of: division by zero
    tagBV *remainderLines;                          // 0xed64
    __int64 tls_ed68;                               // 0xed68: the count from which the profile calls code hot
    int pulled[128];                                // 0xed70: LurInvariantEntry[64]: instructions that the unroller moves in front of the loop
    int tls_ef70;                                   // 0xef70
    int tls_ef74;                                   // 0xef74: how many there are
    Tuple *tls_ef78;                                // 0xef78: they are moved in front of this instruction
    int tls_ef7c;                                   // 0xef7c
    int tls_ef80;                                   // 0xef80
    int tls_ef84;                                   // 0xef84
    int tls_ef88;                                   // 0xef88
    int tls_ef8c;                                   // 0xef8c
    int tls_ef90;                                   // 0xef90
    int tls_ef94;                                   // 0xef94
    int tls_ef98;                                   // 0xef98
    int tls_ef9c;                                   // 0xef9c
    int tls_efa0;                                   // 0xefa0
    int tls_efa4;                                   // 0xefa4
    int renameIvs;                                  // 0xefa8: every copy gets induction variables of its own
    int tls_efac;                                   // 0xefac
    int tls_efb0;                                   // 0xefb0
    int tls_efb4;                                   // 0xefb4
    int whileLoopCount;                             // 0xefb8
    Tuple *backBranch;                              // 0xefbc
    Tuple *exitLabel;                               // 0xefc0
    tagCONS_CELL *tls_efc4;                         // 0xefc4
    int tls_efc8;                                   // 0xefc8: an induction variable was seen
    tagCONS_CELL *tls_efcc;                         // 0xefcc: the members of the cycle
    LurInstrNode *tls_efd0;                         // 0xefd0
    char pad_efd4[0x84];
    int renamedCount;                               // 0xf058
    int tls_f05c[0x20];                             // 0xf05c: the partial results, by the place of the reduction in the loop's list
    void *tls_f0dc[64];                             // 0xf0dc
    void *ivRenames[64];                            // 0xf1dc
    tagBV *tls_f2dc;                                // 0xf2dc: the bits of the induction variables in use
    char pad_f2e0[0x20];
    int addressSum[10];                             // 0xf300: DisamTerm
    int addressTerms[160];                          // 0xf328: DisamTerm[16]
    int tls_f5a8;                                   // 0xf5a8: how many terms there are
    unsigned char tls_f5ac;                         // 0xf5ac
    unsigned char allowNotEqual;                    // 0xf5ad: a test for "not equal" will do
    char tls_f5ae;                                  // 0xf5ae: variables whose address is taken do not change
    unsigned char allowConversion;                  // 0xf5af: a conversion may end the cycle
    VectorizerDiagnosticManager *diagnostics;       // 0xf5b0
    bool tls_f5b4;                                  // 0xf5b4: set by Vectorize_Finish: expressions may be optimised
    bool tls_f5b5;                                  // 0xf5b5
    bool tls_f5b6;                                  // 0xf5b6
    char pad_f5b7[0x1];
    tagDDEdge *tls_f5b8;                            // 0xf5b8
    int doLoopNumber;                               // 0xf5bc: the last loop number given out
    unsigned tls_f5c0;                              // 0xf5c0: reference count
    void *tls_f5c4;                                 // 0xf5c4: TuplePairMap
    void *byVersion;                                // 0xf5c8: PromoteMap
    void *forSet;                                   // 0xf5cc: PromoteMap
    tagBV *tls_f5d0;                                // 0xf5d0
    bool tls_f5d4;                                  // 0xf5d4
    bool tls_f5d5;                                  // 0xf5d5: dependence graph available
    bool overflow;                                  // 0xf5d6: a checked operation overflowed
    unsigned char usesRuntimeChecks;                // 0xf5d7
    tagBV *promoted;                                // 0xf5d8
    tagBV *parSyms;                                 // 0xf5dc: the symbols of the parallel loop
    int paramUsed;                                  // 0xf5e0
    GsNode *tls_f5e4;                               // 0xf5e4
    tagBV *shadowParams;                            // 0xf5e8
    int hasBuffer;                                  // 0xf5ec
    Tuple *initializerCall;                         // 0xf5f0: a call to the dummy function
    tagSYMBOL *tls_f5f4;                            // 0xf5f4
    TempEntry *temps;                               // 0xf5f8
    unsigned long calleeSaved;                      // 0xf5fc: the callee-saved registers this function uses
    msnode **tls_f600;                              // 0xf600
    int signedMagic[2];                             // 0xf604: smag
    char pad_f60c[0x4];
    __int64 signedMagic64[2];                       // 0xf610: smag64
    int unsignedMagic[3];                           // 0xf620: umag
    char pad_f62c[0x4];
    __int64 unsignedMagic64[2];                     // 0xf630: umag64
    tagNCOLLIFETIME *candidates;                    // 0xf640: one per candidate
    SpillRange *tls_f644;                           // 0xf644
    BlockData *blockData;                           // 0xf648
    tagBLOCK **blocks;                              // 0xf64c: by number
    unsigned *blockOf;                              // 0xf650: the number of the block that a tuple stands in
    Tuple **tuples;                                 // 0xf654: by number
    tagNCOLTUPRGN **tls_f658;                       // 0xf658
    tagNCOLTUPRGN **avail;                          // 0xf65c: one free-range link per block and register
    SpillRangeNode *tls_f660;                       // 0xf660
    SpillRangeNode *tls_f664;                       // 0xf664
    tagNCOLRANGE *tls_f668;                         // 0xf668
    tagNCOLRANGE *tls_f66c;                         // 0xf66c
    unsigned *loopDepth;                            // 0xf670: by tuple number
    unsigned *zoneDepth;                            // 0xf674
    void *tls_f678;                                 // 0xf678
    unsigned tupleCount;                            // 0xf67c
    ClusterSlot *tls_f680;                          // 0xf680
    tagNCOLTUPNUMLIST **appearances;                // 0xf684: by tuple number: where it is in a loop
    tagBV **tls_f688;                               // 0xf688
    tagNCOLMINLIVE *tls_f68c;                       // 0xf68c
    unsigned tls_f690;                              // 0xf690
    int tls_f694;                                   // 0xf694
    int maxPressure;                                // 0xf698: the length of the longest block, in tuples
    unsigned *pressure;                             // 0xf69c: by block: its length in tuples
    tagNCOLTUPRGN **tls_f6a0;                       // 0xf6a0: ranges preferred by other candidates
    unsigned entryEnd;                              // 0xf6a4
    Tuple *tls_f6a8;                                // 0xf6a8
    tagHOTZONE *zones;                              // 0xf6ac
    int (*clusterCallback)(tagBLOCK*,unsigned);     // 0xf6b0
    tagNCOLTRACE *freeTraces;                       // 0xf6b4: free trace list
    unsigned candidateCount;                        // 0xf6b8
    int tls_f6bc[4];                                // 0xf6bc: tagNCOLDDSSYM
    tagNCOLDDSSYM *groups;                          // 0xf6cc: the head of the list
    unsigned *tls_f6d0;                             // 0xf6d0
    TupleRefs *sinkList;                            // 0xf6d4
    unsigned char tls_f6d8;                         // 0xf6d8
    char pad_f6d9[0x3];
    tagNCOLPHYSREGAVAILS *extraRegs;                // 0xf6dc: registers that removing an instruction would free
    unsigned otherCount;                            // 0xf6e0: how many candidates are not integers or pointers
    Tuple *insertPoint;                             // 0xf6e4: the tuple that followed the statement before it was unlinked
    Tuple *statement;                               // 0xf6e8: the return or branch whose tree is optimised, else 0
    int changed;                                    // 0xf6ec: set when a pass changed the tree
    unsigned char tls_f6f0;                         // 0xf6f0: when set, every pure tree ends at its root
    char pad_f6f1[0x3];
    int optPass;                                    // 0xf6f4: the OptFuncExpr pass (1 or 2) while it runs, else 0
    int round;                                      // 0xf6f8: the optimisation phase
    unsigned char tls_f6fc;                         // 0xf6fc: cleared before each expression
    unsigned char isDouble;                         // 0xf6fd: the tree computes an x87 value of 8 bytes or more
    char pad_f6fe[0x2];
    int tls_f700;                                   // 0xf700
    tagSYMTAB *funcSymtab;                          // 0xf704: the function's
    int labelNumber;                                // 0xf708
    unsigned tls_f70c;                              // 0xf70c: the last emission id given out
    char pad_f710[0x1020];
    SYMBOLNODE *addressed;                          // 0x10730
    int tls_10734;                                  // 0x10734
    char pad_10738[0x4];
    int profileMode;                                // 0x1073c: tagPOGOMODE
    int pogoSpeed;                                  // 0x10740
    int countsOnly;                                 // 0x10744
    int tls_10748;                                  // 0x10748
    int rebuilding;                                 // 0x1074c
    int tls_10750;                                  // 0x10750
    int graphChanges;                               // 0x10754
    int tls_10758;                                  // 0x10758
    int tls_1075c;                                  // 0x1075c
    int flakyCounts;                                // 0x10760: the counts are not to be trusted
    int tls_10764;                                  // 0x10764
    __int64 tls_10768;                              // 0x10768: dynamic instruction count
    int dummyFlow;                                  // 0x10770: some inlinee has scaled counts
    int badCounts;                                  // 0x10774: the counts do not add up
    int tls_10778;                                  // 0x10778
    int tls_1077c;                                  // 0x1077c: some function has a code segment annotation
    int ownSite[16];                                // 0x10780: tagPOGOCALLSITE
    tagPOGOCALLSITE *callsite;                      // 0x107c0: the site that is worked on
    int tls_107c4;                                  // 0x107c4
    int tls_107c8;                                  // 0x107c8
    int tls_107cc;                                  // 0x107cc
    int tls_107d0;                                  // 0x107d0
    int tls_107d4;                                  // 0x107d4: probes are being removed
    int branchesSplit;                              // 0x107d8: branches were split after their probes were bound
    int linkOrder;                                  // 0x107dc
    int tls_107e0;                                  // 0x107e0
    int tls_107e4;                                  // 0x107e4: the number of the last pair of scale probes
    tagSYM *tls_107e8;                              // 0x107e8: the variable the path probes add up
    int tls_107ec;                                  // 0x107ec
    tagPOGOVALUEPROBE *tls_107f0;                   // 0x107f0: first value probe
    int splitCall;                                  // 0x107f4
    int tls_107f8;                                  // 0x107f8
    int separated;                                  // 0x107fc: how many code segments are in use
    int zeroTripCounters;                           // 0x10800: the zero-trip counters so far
    unsigned long tls_10804;                        // 0x10804: first line of the function
    int notProfiled;                                // 0x10808
    int decorated;                                  // 0x1080c
    int tls_10810;                                  // 0x10810
    tagPGDFUNCRECORD *tls_10814;                    // 0x10814
    int tls_10818;                                  // 0x10818
    InlineData *dataSet;                            // 0x1081c: the counts of the call at work
    __int64 thresholds[7];                          // 0x10820: counts that split the blocks into equal parts
    int thresholdCount;                             // 0x10858
    char pad_1085c[0x4];
    __int64 tls_10860;                              // 0x10860
    int *blockEntered;                              // 0x10868: by block number: the block's calls say how often it ran
    int *tls_1086c;                                 // 0x1086c
    void *tls_10870;                                // 0x10870
    __int64 *blockLeft;                             // 0x10874: by block number: how often its last call came back
    __int64 *tls_10878;                             // 0x10878
    int tls_1087c;                                  // 0x1087c
    tagREGIONLIST *tls_10880;                       // 0x10880
    int tls_10884;                                  // 0x10884
    int tls_10888;                                  // 0x10888
    char pad_1088c[0xc];
    __int64 *scaleCount;                            // 0x10898
    __int64 *tls_1089c;                             // 0x1089c: the loop's scale, in parts of 100000000
    int tls_108a0;                                  // 0x108a0: iterations to peel
    char pad_108a4[0x8];
    int tls_108ac;                                  // 0x108ac
    int switchCost;                                 // 0x108b0
    int hasSwitches;                                // 0x108b4
    tagPOGOVALUEPROBE *currentSwitch;               // 0x108b8
    Scope *scope;                                   // 0x108bc
    tagSYM *tls_108c0;                              // 0x108c0: the user variables made last
    unsigned long tls_108c4;                        // 0x108c4: size of the block type at hand
    Tuple *endLabel;                                // 0x108c8
    unsigned char exitUsed;                         // 0x108cc
    char pad_108cd[0x3];
    Tuple *listStart;                               // 0x108d0
    Tuple *listEnd;                                 // 0x108d4
    int maxAlignment;                               // 0x108d8
    ILReader *reader;                               // 0x108dc
    tagNODE *tls_108e0;                             // 0x108e0
    int constructorOffset;                          // 0x108e4
    tagTUPSTACK *freeStacks;                        // 0x108e8: the free stack entries
    casenode_st *cases;                             // 0x108ec: the cases of the switch being read
    bool hasRefs;                                   // 0x108f0: a reference instruction was made from a call
    bool tls_108f1;                                 // 0x108f1: one of them has no instructions of its own: expand it
    char pad_108f2[0x2];
    tagSYM *regmap[0x160];                          // 0x108f4: by register
    tagBV *conflicts[0x15e];                        // 0x10e74: by register
    int tls_113ec;                                  // 0x113ec
    char pad_113f0[0x4];
    tagSYM *registers;                              // 0x113f4: the symbols of the registers, by register
    tagREGION *tls_113f8;                           // 0x113f8
    tagREGION *region;                              // 0x113fc: current region
    tagFUNC *function;                              // 0x11400
    int tls_11404;                                  // 0x11404
    tagREGION *tls_11408;                           // 0x11408: replacement for a dead subtree
    PairingHeuristics *tls_1140c;                   // 0x1140c
    tagDAGGRAPH *tls_11410;                         // 0x11410
    Tuple *blockHead;                               // 0x11414
    Tuple *blockTail;                               // 0x11418
    Tuple *scheduledTail;                           // 0x1141c
    tagDAGNODE *readyHead;                          // 0x11420
    tagDAGNODE *readyTail;                          // 0x11424
    int readyCount;                                 // 0x11428
    tagDAGNODE *selected[4];                        // 0x1142c: the instructions issued in this cycle
    tagDAGNODE *tls_1143c;                          // 0x1143c
    tagDAGNODE *tls_11440;                          // 0x11440: the artificial node that ends the graph
    int tls_11444;                                  // 0x11444
    int tls_11448;                                  // 0x11448: counts the nodes that SchRemoveDag takes out of the graph
    int tls_1144c;                                  // 0x1144c
    int beforeRegalloc;                             // 0x11450: scheduling before register allocation
    tagDAGNODE *lastIssued;                         // 0x11454
    SDUTMP *treeTopTmps;                            // 0x11458
    tagFUNC *tls_1145c;                             // 0x1145c
    tagOPTRENAME **stacks;                          // 0x11460: the rename stacks
    tagOPTRENAME **killsBySymbol;                   // 0x11464: kill objects by symbol hash
    tagOPTRENAME **tls_11468;                       // 0x11468
    tagBV *activeSymbols;                           // 0x1146c
    tagBV *filteredSymbols;                         // 0x11470
    tagBV *stacksInUse;                             // 0x11474
    tagBV *tls_11478;                               // 0x11478
    tagBV *indirects;                               // 0x1147c
    tagBV *undefined;                               // 0x11480
    tagOPTRENAME **renames;                         // 0x11484: by definition number
    int *definitionHash;                            // 0x11488: definition number -> hash value
    HshEntry **tls_1148c;                           // 0x1148c: the operands seen so far, 0xd3 buckets
    SymHshEntry **tls_11490;                        // 0x11490: the symbols
    HshEntry **tls_11494;                           // 0x11494: the constants and addresses seen so far, 0xd3 buckets
    int tls_11498;                                  // 0x11498: how many values there is room for
    int lastOperand;                                // 0x1149c: the last values given out
    int lastSymbol;                                 // 0x114a0
    int tls_114a4;                                  // 0x114a4: the last value given out
    int tls_114a8;                                  // 0x114a8
    int nameCount;                                  // 0x114ac
    int tls_114b0;                                  // 0x114b0
    int tls_114b4;                                  // 0x114b4
    int renamesParts;                               // 0x114b8: parts of a symbol are renamed with it
    CmovIndir *tls_114bc;                           // 0x114bc: the indirect operands found so far
    tagBV **tls_114c0;                              // 0x114c0
    tagBV **tls_114c4;                              // 0x114c4
    int haveDead;                                   // 0x114c8
    SsaDefUses *uses;                               // 0x114cc: the uses of each SSA definition
    tagBLOCK **tls_114d0;                           // 0x114d0: the work list
    int pathLength;                                 // 0x114d4
    int tls_114d8;                                  // 0x114d8
    unsigned lastDefinition;                        // 0x114dc: the last definition number
    unsigned defCapacity;                           // 0x114e0
    int tls_114e4;                                  // 0x114e4: the function is in SSA form
    char pad_114e8[0x4];
    tagBLOCK **byNumber;                            // 0x114ec: by block number
    SSABLKLIST **children;                          // 0x114f0: of the dominator tree, by block number
    tagBV *tls_114f4;                               // 0x114f4
    int phiCount;                                   // 0x114f8
    int tls_114fc;                                  // 0x114fc
    Overlay *tls_11500;                             // 0x11500: the groups of symbols that share a home
    int noDefault;                                  // 0x11504
    int labelGeneration;                            // 0x11508
    char pad_1150c[0x20];
    int tls_1152c;                                  // 0x1152c
    unsigned tls_11530;                             // 0x11530: total size of automatic variables
    tagBESYMTAB *symtab;                            // 0x11534: the function's symbols
    tagLINERANGE *freeRanges;                       // 0x11538: head of the line map
    tagLINERANGE *firstRange;                       // 0x1153c: the first range
    tagLINERANGE *lastRange;                        // 0x11540: the range found last
    int tls_11544;                                  // 0x11544
    unsigned long highestVirtualLine;               // 0x11548: highest virtual line
    const unsigned short *fileName;                 // 0x1154c: current source file
    int tls_11550;                                  // 0x11550: the FILELIST member at 0xc
    tagCANDIDATES *tls_11554;                       // 0x11554
    tagSYM **syms;                                  // 0x11558: the symbols by index
    WRNSYMLIST *tls_1155c;                          // 0x1155c: the list of free nodes
    int tls_11560;                                  // 0x11560: the number of entries in use
    unsigned char *tls_11564;                       // 0x11564
    tagSYMBOL *tls_11568;                           // 0x11568: the outlined functions
    int tls_1156c;                                  // 0x1156c
    tagBLKNEST *nestRoot;                           // 0x11570
    tagBLKNEST **nestLookup;                        // 0x11574: the nest node of every block number
    int tls_11578;                                  // 0x11578
    Tuple *argumentCasts;                           // 0x1157c: the tuple to insert
    int tls_11580;                                  // 0x11580
    unsigned callSites;                             // 0x11584
    char pad_11588[0x4];
    callStubInfo *tls_1158c;                        // 0x1158c
    void *substitutes;                              // 0x11590: SymMap
    void *formals;                                  // 0x11594: FormalMap
    int tls_11598;                                  // 0x11598: the stub has an error
    unsigned char tls_1159c;                        // 0x1159c
    char pad_1159d[0xb];
    unsigned char tls_115a8;                        // 0x115a8
    char pad_115a9[0x3];
    int tls_115ac;                                  // 0x115ac
    int tls_115b0;                                  // 0x115b0
    tagSYMBOL *argSave;                             // 0x115b4
    tagSYMBOL *tls_115b8;                           // 0x115b8
    char *codeCursor;                               // 0x115bc: where the next byte of code goes
    char *tls_115c0;                                // 0x115c0: the instruction's first byte
    int fixups;                                     // 0x115c4: relocations are wanted
    long tls_115c8;                                 // 0x115c8: the instruction's offset in the section
    char tls_115cc;                                 // 0x115cc
    char pad_115cd[0x3];
    _IMAGE_RELOCATION *lastReloc;                   // 0x115d0: the relocation of this instruction
    int fixup[2];                                   // 0x115d4: FixupState
    DATABUF *tls_115dc;                             // 0x115dc
    tagBV *regSet[16];                              // 0x115e0
    char pad_11620[0x2c];
    int regCount[8];                                // 0x1164c: by class: how many registers it has
    unsigned long *regOrder[8];                     // 0x1166c: by class: its registers in order of preference, 0 at the end
    tagSYM *tls_1168c;                              // 0x1168c: current EH state
    char pad_11690[0x8];
    int default_align;                              // 0x11698: the alignment of the stack
    char pad_1169c[0x8];
    int tls_116a4;                                  // 0x116a4
    int realConstants;                              // 0x116a8: real constants other than zero seen
    int usesXmm;                                    // 0x116ac
    int usesX87;                                    // 0x116b0
    int resultReg;                                  // 0x116b4: a register number
    int tls_116b8;                                  // 0x116b8: no use is made of the slots
    int argRegisters;                               // 0x116bc: argument registers taken so far
    int tls_116c0;                                  // 0x116c0: where the parameters without a register start
    int tls_116c4;                                  // 0x116c4: the registers that parameters took
    unsigned tls_116c8;                             // 0x116c8
    char pad_116cc[0x8];
    int onlyXmmSaved;                               // 0x116d4: only the XMM registers are saved here
    Tuple *tls_116d8[163];                          // 0x116d8: the temporary each register is saved in
    int tls_11964;                                  // 0x11964
    void *cleanupList;                              // 0x11968
    unsigned tls_1196c;                             // 0x1196c
    tagBV *registerSets[4];                         // 0x11970: RegisterSets
    tagBV *tls_11980;                               // 0x11980
    tagBV *tls_11984;                               // 0x11984
    tagBV *tls_11988;                               // 0x11988
    tagBV *tls_1198c;                               // 0x1198c
    tagBV *tls_11990;                               // 0x11990
    tagBV *tls_11994;                               // 0x11994
    tagBV *tls_11998;                               // 0x11998
    tagBV *tls_1199c;                               // 0x1199c
    tagBV *tls_119a0;                               // 0x119a0
    tagBV *tls_119a4;                               // 0x119a4
    tagBV *tls_119a8;                               // 0x119a8
    tagBV *tls_119ac;                               // 0x119ac
    tagBV *tls_119b0;                               // 0x119b0
    tagBV *tls_119b4[4];                            // 0x119b4: RegisterSets
    unsigned long *tls_119c4;                       // 0x119c4: room for 15 registers and the 0 that ends the list
    tagBV *tls_119c8;                               // 0x119c8
    tagBV *tls_119cc;                               // 0x119cc
    tagBV *tls_119d0;                               // 0x119d0
    char pad_119d4[0x8];
    tagBV *tls_119dc;                               // 0x119dc
    Boundary *tls_119e0;                            // 0x119e0
    Boundary *tls_119e4;                            // 0x119e4
    int tls_119e8;                                  // 0x119e8: the number of the next funclet
    int tls_119ec;                                  // 0x119ec
    tagFUNCLOC *tls_119f0;                          // 0x119f0
    int tls_119f4;                                  // 0x119f4
    tagSEGDSCR *tls_119f8;                          // 0x119f8
    int unwindLists[128];                           // 0x119fc: tagUWLIST[32]
    int tls_11bfc;                                  // 0x11bfc
    int functionalUnits[15];                        // 0x11c00: FuncUnit[5]
    short issueWidth;                               // 0x11c3c
    short tls_11c3e;                                // 0x11c3e
    short unitCount;                                // 0x11c40
    short tls_11c42;                                // 0x11c42
    void *getFuncUnit;                              // 0x11c44: a function
    short tls_11c48;                                // 0x11c48: the index of the processor
    char pad_11c4a[0x2];
    int separateIndex;                              // 0x11c4c: one more than the place of the last separately issued instruction
    int separateCycle;                              // 0x11c50
    Tuple *proAnchor;                               // 0x11c54
    Tuple *epiAnchor;                               // 0x11c58
    Tuple *saved[20];                               // 0x11c5c
    int tls_11cac;                                  // 0x11cac
    short tls_11cb0;                                // 0x11cb0
    short tls_11cb2;                                // 0x11cb2
    const tagOPSCHEDINFO *opInfo;                   // 0x11cb4: points at the OpInfo table
    char pad_11cb8[0xc];
    int tls_11cc4;                                  // 0x11cc4
    tagTUPLIST *tls_11cc8;                          // 0x11cc8
    tagBV *trackedRegs;                             // 0x11ccc
    Tuple **tls_11cd0;                              // 0x11cd0: a definition's operand
    int trackedIndex[0x160];                        // 0x11cd4: by register
    unsigned *made[33];                             // 0x12254: per block, the definition made in it
    unsigned *atStart[33];                          // 0x122d8: per block, the one that reaches its start
    unsigned *atEnd[33];                            // 0x1235c: per block, the one that reaches its end
    int nextId;                                     // 0x123e0
    Tuple **members;                                // 0x123e4: a set's members
    unsigned *setOf;                                // 0x123e8: a definition's set
    unsigned *parentSet;                            // 0x123ec: a set's parent
    int tls_123f0;                                  // 0x123f0
    int managed;                                    // 0x123f4: the function becomes MSIL (/clr, WinRT)
    int tls_123f8;                                  // 0x123f8
    int tls_123fc;                                  // 0x123fc
    int tls_12400;                                  // 0x12400
    int tls_12404;                                  // 0x12404: which kinds of managed types were seen
    int tls_12408;                                  // 0x12408
    int hasExplicitAlignment;                       // 0x1240c
    int tls_12410;                                  // 0x12410
    int tls_12414;                                  // 0x12414
    int tls_12418;                                  // 0x12418
    tagEIT *tls_1241c;                              // 0x1241c
    tagEIT *tls_12420;                              // 0x12420
    int tls_12424;                                  // 0x12424
    int tls_12428;                                  // 0x12428
    char pad_1242c[0x8];
    Tuple *tls_12434;                               // 0x12434
    Tuple *insertPlace;                             // 0x12438: where new instructions go
    unsigned char tls_1243c;                        // 0x1243c
    unsigned char tls_1243d[0x400];                 // 0x1243d
    char pad_1283d[0x3];
    unsigned char *wvmBuffer;                       // 0x12840
    unsigned wvmCapacity;                           // 0x12844
    unsigned wvmLength;                             // 0x12848
    unsigned wvmLocals;                             // 0x1284c
    int tls_12850;                                  // 0x12850: the stack level the search starts from
    char pad_12854[0x114];
    int cxxEhTokens[5];                             // 0x12968
    int handlerCount;                               // 0x1297c: the number of handlers
    tagSYM *frameSizeVar;                           // 0x12980
    int storageMade;                                // 0x12984
    CommonState *tls_12988;                         // 0x12988
    CommonState *tls_1298c;                         // 0x1298c
    int tls_12990;                                  // 0x12990
    int *tls_12994;                                 // 0x12994
    int tls_12998;                                  // 0x12998
    TryNest *tryNest;                               // 0x1299c
    WvmTCStateRec *tls_129a0;                       // 0x129a0
    tagSEHINFO *clauses;                            // 0x129a4: the exception clauses around the current instruction
    tagSEHINFO *freeClauses;                        // 0x129a8
    char pad_129ac[0x4];
    int noConsts;                                   // 0x129b0
    int hasPragma;                                  // 0x129b4
};

extern __declspec(thread) CContext tlsContext;
