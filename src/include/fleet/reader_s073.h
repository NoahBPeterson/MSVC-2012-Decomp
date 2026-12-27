// src/include/reader.h as fleet session s073 wrote it; its files build with this one
// The reader's stack of tuples while it walks the front end's tree (reader.obj).
#pragma once
#include "fleet/tuple_s073.h"

struct tagTUPSTACK;

struct tagLISTHOLDER {
    int field_0;
    Tuple *list;                                    // +4
};

void RdrFreeTupStack(tagTUPSTACK *s);
Tuple *RdrTupStackGen(tagTUPSTACK *s, Tuple *t);
Tuple *RdrTupStackPop(tagTUPSTACK **s);
void RdrTupStackPush(tagTUPSTACK **s, Tuple *t);

struct tagTUPSTACK {
    tagTUPSTACK *next;                              // +0
    tagLISTHOLDER *held;                            // +4
    Tuple *top;                                     // +8
    int field_c;
    int field_10;
    tagTUPSTACK *prelist;                           // +0x14
    tagTUPSTACK *postlist;                          // +0x18
    int field_1c;
    int field_20;
    int field_24;
    int field_28;
    int field_2c;
    Tuple *field_30;
    int field_34;
    void *field_38;
    int field_3c;
};

Tuple *RdrFixVolatileStore(Tuple *, Tuple *);
void SduRemoveNoEffectDef(Tuple *);
Tuple *Init(int, int, int, Tuple *);
Tuple *MakeIntConst(int);
void ReplaceSrc(Tuple *, Tuple *);
Tuple *QuerySideEffectHelper(Tuple *, unsigned char);
Tuple *MakeTmpVar(int *);
void InsertBefore(Tuple *, Tuple *);
Tuple *MakeUnary(int, Tuple *, int *);
Tuple *MakeIndir(int, int *, int, int, int, Tuple *);
void ReplaceDst(Tuple *, Tuple *);
void Unlink(Tuple *);
void UnlinkSrc(Tuple *, Tuple *);
void Free(Tuple *);
void InsertListAfter(Tuple *, Tuple *, int);
void RdrUnextract(tagTUPSTACK *, int *, int *);
Tuple *RdrTopStackDst(tagTUPSTACK *);
Tuple *MakeTmpUnary(int, int *);
extern int g_103ea4cc;
extern int GenApplication;
extern int tls_index;
int libname(int, int, int);
void RdrAddCvts(tagTUPSTACK *, int *, int *);
Tuple *MakeUserVar(int, int *);
Tuple *MakeTmpBinary(int, int *, int *, int);
void MdmGetTlsArrayBase(int *);
Tuple *RdrHoistTupStack(tagTUPSTACK **);
void SduReplicateDeftree(Tuple *, int *, int *);
Tuple *Copy(Tuple *);
Tuple *RdrTupStackPop(tagTUPSTACK **);
Tuple *MapOpcode(int);
Tuple *FixIval(int, int, int, int *);
void aulldiv(int, int, int, int, int *, int *);
void allshl(int, int, int *, int *);
void RdrBinaryOp(tagTUPSTACK **, int, int);
void RdrQuestionOp(tagTUPSTACK **, int, int);
