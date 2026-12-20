struct tagFUNC;

struct LineNode {
    char field_0[4];
    LineNode *next;                                 // 0x4: chain used to find the first line record
    char field_8[4];
    unsigned char kind;                             // 0xc
    char field_d[0xb];
    LineNode *link;                                 // 0x18: chain walked to fill in line numbers
    char field_1c[4];
    unsigned short line;                            // 0x20
};

struct LineBlock {
    char field_0[0x1c];
    LineNode *head;                                 // 0x1c
};

struct LineScope {
    char field_0[0x20];
    LineNode *first;                                // 0x20
};

struct LineBody {
    LineBlock *block;                               // 0x0
    LineScope *scope;                               // 0x4
};

struct tagFUNC {
    char field_0[8];
    LineBody *body;                                 // 0x8
};

namespace MoCOM {
// Fills in missing line numbers from the previous record.
// @ 0x1017b6e0 open 95% layout: profile block order (search loop kept at top, first-line test folds into a zero register)
void __fastcall FixLineNumbers(tagFUNC *func)
{
    LineBody *body = func->body;
    LineNode *head = body->block->head;
    LineNode *n = head->next;
    for (; n; n = n->next) {
        if (n->kind == 0x17)
            break;
    }
    unsigned short first = n->line;
    if (first != 0) {
        unsigned short prev = 0;
        for (LineNode *p = body->scope->first->link; p != head;) {
            LineNode *following = p->link;
            if (prev == 0) {
                prev = p->line;
            } else if (p->line != 0) {
                prev = p->line;
            } else if (p->kind != 0x16 && p->kind != 0x1a) {
                p->line = prev;
            }
            p = following;
        }
    }
}
}
