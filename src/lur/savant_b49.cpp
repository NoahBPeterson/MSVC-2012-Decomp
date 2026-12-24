// build: /GS
// switchmd.obj function reconstructed together (batch 49).
#include "tuple.h"

enum SR_Action { SR_None = 0, SR_Add = 1, SR_Rotate = 2 };

extern TupleType g_103e7fc0;

// The compiler's per-thread block.  Two views: some code reaches it at TLS
// offset 8 (tls_8), the rest at offset 0 (tls_0).
struct ThreadState {
    char pad_0[0x850];
    char *field_850;                               // 0x850
    char pad_854[0xdcb0 - 0x854];
    int field_dcb0;                                // 0xdcb0
    char pad_dcb4[0xdcbc - 0xdcb4];
    int field_dcbc;                                // 0xdcbc
    char pad_dcc0[0xdd08 - 0xdcc0];
    int field_dd08;                                // 0xdd08
    char pad_dd0c[0x1073c - 0xdd0c];
    int field_1073c;                               // 0x1073c
    char pad_10740[0x107fc - 0x10740];
    int field_107fc;                               // 0x107fc
};
extern __declspec(thread) ThreadState tls_0;

struct SsaThreadState {
    char pad_0[0x114d4];
    int ssaDefNo;                                  // 0x114d4
};
extern __declspec(thread) SsaThreadState tls_8;

// Callees.  The first has one parameter fewer in 17.00 than its 2008 public name says.
Tuple *__fastcall sub_1004ad50(Tuple *t, tagBLOCK *block, int n, int action);
Tuple *__fastcall LurAddToIvHash(Tuple *t, TupleType type, int n, SR_Action action);
int __fastcall LurFindVar(Tuple *t, Tuple **arr, int n);

// ---------------------------------------------------------------------------
// switchmd.obj

struct tagFUNC {
    char field_0[8];
    Tuple *field_8;         // +8
    char field_c[0x3c];
    int field_48;           // +48
};

// A case of a switch: the tuple and its jump-table indices.
struct CaseNode {
    void *field_0;          // +0
    CaseNode *next;         // +4
    char pad[8];            // +8
    int field_10;           // +10
    int field_14;           // +14
    Tuple *t;               // +18
};

extern TupleType g_103fa868;
extern TupleType g_103fa86c;
extern "C" void *g_103fa6d8;    // ImageBaseSsr, an access-controlled tagSYMBOL *

struct tagSYMBOL;
tagSYM *__fastcall SymMakeUserVar(tagSYMBOL *sym);
void __fastcall sub_10155870(Tuple *t);        // Tuple::RemoveSwitch

// @ 0x101023f0 open 70% other: the case-list walks and the branch/label-ref fixups are outlined from the disassembly, but the cold paths (FindNextOpcode, the mode-2 Unlink branch) and the index loops are not reproduced, and several Make* argument sources are guessed
void __fastcall SwMdLowerJumpTable(Tuple *t, tagFUNC *func)
{
    ThreadState *st = &tls_0;
    int one = 1;
    CaseNode *node;

    for (node = (CaseNode *)*(void **)((char *)t + 0x40); node != 0; node = node->next)
        *(unsigned short *)((char *)node->t->parameters + 0x47) |= (unsigned short)one;

    Tuple *where = 0;
    if (st->field_107fc != 0)
        where = Tuple::FindNextOpcode(t, 0x59f);
    if (!where) {
        Tuple *q = (Tuple *)func->field_8->next;
        q = *(Tuple **)((char *)q + 0x20);
        while (q->kind != 0x18)
            q = q->prev;
        where = q;
    }

    Tuple *userVar = (Tuple *)SymMakeUserVar((tagSYMBOL *)g_103fa6d8);
    Tuple *addr = Tuple::MakeDataAddr(0x4fd, (tagSYM *)userVar);
    Tuple *branch = Tuple::MakeBranch(0x103, 0, t->src, 0, 0, Tuple::InsertBefore, t);
    (void)addr;

    if (*(int *)((char *)t + 0x44) == 0) {
        Tuple::InsertBefore(where, *(Tuple **)((char *)t + 0x48));
        Tuple::AddToBranchList(*(Tuple **)((char *)t + 0x48), branch);
        for (node = (CaseNode *)*(void **)((char *)t + 0x40); node != 0; node = node->next) {
            if (!Tuple::IsInBranchList(node->t, branch))
                Tuple::AddToBranchList(node->t, branch);
        }

        st->field_dcbc = (unsigned short)where->line;
        if (where->line != 0)
            st->field_dcb0 = (int)func->field_48 + (unsigned short)where->line;

        int idx = 0;
        for (node = (CaseNode *)*(void **)((char *)t + 0x40); node != 0; ) {
            if (idx < node->field_10) {
                int old = idx;
                ++idx;
                if (*(unsigned char *)((char *)t + 0x50) & 2) {
                    Tuple *c = Tuple::MakeIntConst(g_103fa868, 0);
                    Tuple *u = Tuple::MakeUnaryNoDst(0x74, g_103fa868, c, Tuple::InsertBefore, where);
                    Tuple::AppendSrc(u, branch);
                }
                if (!Tuple::IsInBranchList(t->condSetterList, branch))
                    Tuple::AddToBranchList(t->condSetterList, branch);
                Tuple *ref = Tuple::MakeLabelRef(t->condSetterList, old);
                Tuple *u = Tuple::MakeUnaryNoDst(0x74, g_103fa868, ref, Tuple::InsertBefore, where);
                Tuple::AppendSrc(u, branch);
            } else {
                for (int k = idx; k <= node->field_14; ++k) {
                    Tuple *ref = Tuple::MakeLabelRef(node->t, k);
                    Tuple *u = Tuple::MakeUnaryNoDst(0x74, g_103fa868, ref, Tuple::InsertBefore, where);
                    Tuple::AppendSrc(u, branch);
                    idx = k + 1;
                }
                node = node->next;
            }
        }
    } else {
        Tuple::InsertBefore(where, *(Tuple **)((char *)t + 0x48));
        Tuple::AddToBranchList(*(Tuple **)((char *)t + 0x48), branch);
        Tuple::AddToBranchList(t->condSetterList, branch);
        for (node = (CaseNode *)*(void **)((char *)t + 0x40); node != 0; node = node->next) {
            if (!Tuple::IsInBranchList(node->t, branch))
                Tuple::AddToBranchList(node->t, branch);
        }

        for (node = (CaseNode *)*(void **)((char *)t + 0x40); node != 0; node = node->next)
            node->t->field_24 = 0;
        short number = 0;
        for (node = (CaseNode *)*(void **)((char *)t + 0x40); node != 0; node = node->next) {
            if ((unsigned short)node->t->field_24 == 0) {
                ++number;
                node->t->field_24 = -(short)number;
            }
        }

        st->field_dcbc = (unsigned short)where->line;
        if (where->line != 0)
            st->field_dcb0 = (int)func->field_48 + (unsigned short)where->line;

        for (node = (CaseNode *)*(void **)((char *)t + 0x40); node != 0; node = node->next) {
            int index = 1;
            while ((unsigned short)node->t->field_24 < 0) {
                int label = 0xffff - (unsigned short)node->t->field_24;
                node->t->field_24 = label;
                Tuple *ref = Tuple::MakeLabelRef(node->t, label);
                Tuple *u = Tuple::MakeUnaryNoDst(0x74, g_103fa868, ref, Tuple::InsertBefore, where);
                Tuple::AppendSrc(u, branch);
            }
            if (index != 0) {
                int count = node->next ? node->next->field_10 : 0;
                index = node->field_14 != count - 1;
            }
        }

        Tuple::InsertBefore(where, *(Tuple **)((char *)t + 0x44));
        Tuple::AddToBranchList(*(Tuple **)((char *)t + 0x44), branch);
        for (node = (CaseNode *)*(void **)((char *)t + 0x40); node != 0; node = node->next) {
            for (int i = 0; i < node->field_10; ++i) {
                Tuple *c = Tuple::MakeIntConst(g_103fa86c, i);
                Tuple::MakeUnaryNoDst(0x74, g_103fa86c, c, Tuple::InsertBefore, where);
            }
            for (int i = 0; i <= node->field_14; ++i) {
                Tuple *c = Tuple::MakeIntConst(g_103fa86c, (unsigned short)node->t->field_24);
                Tuple::MakeUnaryNoDst(0x74, g_103fa86c, c, Tuple::InsertBefore, where);
            }
        }
    }

    if (st->field_1073c == 2 && (*(unsigned char *)(st->field_850 + 0x394) & 0x20)) {
        *(int *)((char *)branch + 0x28) = (int)t->reg;
        *(int *)((char *)t->reg + 0x28) = (int)t;
        Tuple::Unlink(t);
        for (node = (CaseNode *)*(void **)((char *)t + 0x40); node != 0; node = node->next)
            Tuple::RemoveFromBranchList(node->t, t);
        Tuple::RemoveFromBranchList(t->condSetterList, t);
        return;
    }
    sub_10155870(t);
}
