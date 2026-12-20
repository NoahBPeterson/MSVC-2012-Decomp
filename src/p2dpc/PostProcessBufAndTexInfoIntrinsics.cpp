// Walks a function's list of nodes and post-processes buffer / texture-info intrinsic calls.
struct tagFUNC;
struct ShaderCtx { char pad[0x20]; int field_20; char pad2[0x30]; void *field_54; };
struct TlsInfo { char pad[0x48]; unsigned field_48; };
struct Node {
    char pad0[4];
    Node *next;
    char pad8[4];
    unsigned char kind;
    unsigned char flags;
    char pad_e[0x12];
    unsigned short field_20;
    char pad_22[0x26];
    unsigned short opcode;
};
struct NodeEnd { char pad[0x20]; Node *last; };
struct NodeList { char pad[0x1c]; struct { char pad[4]; Node *first; } *head; };
struct tagFUNC {
    char pad[8];
    struct { NodeList *list; NodeEnd *end; } *field_8;
};

extern "C" ShaderCtx *__fastcall sub_102342d0();
extern "C" void *__fastcall sub_10236440(Node *, unsigned, void *);
extern "C" void *__fastcall sub_10236040(Node *, unsigned, void *);
extern "C" void __fastcall sub_10236640(void *, Node *);
struct ThreadState {
    char pad_0[0xdcb0];
    unsigned field_dcb0;
    char pad_dcb4[8];
    unsigned field_dcbc;
    char pad_dcc0[0xc];
    TlsInfo *field_dccc;
};
extern __declspec(thread) ThreadState tls_0;

struct PointsToAnalysis {
    void __thiscall PostProcessBufAndTexInfoIntrinsics(tagFUNC *func);
};

// @ 0x10235440 open 92% frame: original is double-aligned (and esp,-8 / push ecx, prologue pushes before the first call) and keeps the thread block pointer in edx with ecx as tls_index
void __thiscall PointsToAnalysis::PostProcessBufAndTexInfoIntrinsics(tagFUNC *func)
{
    if (sub_102342d0()->field_20 == 0)
        return;
    Node *end = ((NodeEnd *)func->field_8->end)->last;
    Node *n = func->field_8->list->head->first;
    while (n != end) {
        Node *next = n->next;
        if (n->flags & 1) {
            tls_0.field_dcbc = n->field_20;
            if (n->field_20 != 0)
                tls_0.field_dcb0 = n->field_20 + tls_0.field_dccc->field_48;
            if (n->kind == 0x12) {
                switch (n->opcode) {
                case 0x94c:
                    sub_10236640(sub_10236040(n, 0, sub_102342d0()->field_54), n);
                    break;
                case 0xb7b:
                    sub_10236640(sub_10236440(n, 0, sub_102342d0()->field_54), n);
                    break;
                }
            }
        }
        n = next;
    }
}
