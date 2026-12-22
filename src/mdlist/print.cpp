// Printing the machine description of instructions.
#include "fleet/mdlist_s065.h"

// The 2nd argument of MdPrintInstr is dead at every call site; c2.dll was linked with whole-program optimisation,
// which removed it.  A cast to a one-argument function pointer reproduces that without changing the symbol.
#define MdPrintInstr1(t) ((int (__fastcall *)(Tuple *))MdPrintInstr)(t)

// @ 0x102517c0 exact
int __fastcall LiMdPrintValidInstr(Tuple *t1, Tuple *t2, char *s)
{
    if (!MdPrintInstr1(t1))
        return 0;
    if (t2 != t1)
        MdPrintInstr1(t2);
    return 1;
}

// @ 0x10252720 exact
void __fastcall MdPrintOrg(long v)
{
    tls_98a0 += LiPrint((const char *)&g_1003f078, (int)v);
}

// @ 0x10251de0 forced frame align pad
void __fastcall MdPrintOffset(long off, int n)
{
    if (off == 0)
        return;
    tls_98a0 += LiPrint((const char *)&g_1003f1a0, off);
}

// @ 0x10251680 exact
void __fastcall LiMdDefaultLibs()
{
    char *libs = default_lib();
    if (libs != 0)
        LiPrint((const char *)&g_1003f098, libs);
    if (g_103e77ac == 0)
        LiPrint((const char *)&g_1003f0a8);
}

// @ 0x10251900 exact
char *__fastcall MdGetOpcodeSuffix(int n)
{
    switch (n) {
    case 1:  return (char *)&g_1001ae98;
    case 2:  return (char *)&g_1003a7c8;
    case 4:  return (char *)&g_100284d4;
    case 8:  return (char *)&g_1001aea4;
    }
    assert((const unsigned short *)&g_1003f0f8, 0x2fd);
    return 0;
}

// @ 0x10251940 exact
char *__fastcall MdGetSymStorageSz(int n)
{
    switch (n) {
    case 1: return (char *)&g_10028618;
    case 2: return (char *)&g_1003f0ec;
    case 4: return (char *)&g_10028634;
    case 6: return (char *)&g_1003f0f0;
    case 8: return (char *)&g_10028650;
    }
    assert((const unsigned short *)&g_1003f0f8, 0x169);
    return 0;
}

// @ 0x102519e0 exact
void __fastcall MdModuleEnd()
{
    tls_989c = (int)LiPrintSegEnd((tagSYMBOL *)tls_989c);
    LiPrint((const char *)&g_1003f0c0);
    tls_98a0 = 0;
    LiPrint(szNewline);
}

// @ 0x10251850 exact
tagSYMBOL *__fastcall LiMdX86PrintSegEnd(tagSYMBOL *s)
{
    if (s == 0)
        return 0;
    unsigned char k = s->field_4b;
    if (k == 7) {
        unsigned char v = s->field_62;
        if (v != 5 && v != 8)
            s = (tagSYMBOL *)s->field_5e;
    }
    LiPrint((const char *)&g_1003f1bc, MdGetSegName(s));
    tls_98a0 = 0;
    LiPrint(szNewline);
    return 0;
}

// @ 0x102518a0 exact
void __fastcall MdFuncEnd(tagFUNC *f)
{
    tagSYM *sym = f->field_0;
    LiPrintFeSym((tagSYMBOL *)sym);
    LiSetColumn(8);
    tls_98a0 += LiPrint((const char *)&g_1003f0cc);
    char *name = (char *)sym->field_4;
    if (*name == 0x3f)
        LiUndnameComment((tagSYMBOL *)sym, 1);
    tls_98a0 = 0;
    LiPrint(szNewline);
}

// @ 0x10251980 exact
void __fastcall MdModuleBegin(unsigned short *name)
{
    int *p = &tls_98a0;
    int *q = &tls_989c;
    LiPrint((const char *)&g_1003f084);
    *p = 0;
    LiPrint(szNewline);
    *p = 0;
    LiPrint(szNewline);
    LiMdDefaultLibs();
    *p = 0;
    LiPrint(szNewline);
    *q = 0;
}

// @ 0x102517f0 exact
void __fastcall LiMdX86PrintSegDefHelper(tagSYMBOL *s, char *p, int n)
{
    tls_98a0 += LiPrint((const char *)&g_100286d8, MdGetSegName(s));
    if (n != 0) {
        tls_98a0 += LiPrint((const char *)&g_100286e4, LiAlignToSz(s->field_43), p, s->field_3b);
    }
}

// @ 0x10251d60 forced frame align pad
void __fastcall MdPrintLocals()
{
    LocalNode *s = (LocalNode *)tls_123f0;
    while (s != 0) {
        unsigned char kind = s->field_8;
        if (kind == 3) {
            tls_98a0 += LiPrint((const char *)&g_1003f0d4, s->field_20, s->field_28);
        } else {
            LocalInfo *p = s->field_4;
            if (kind == 5) {
                void *q = p->field_4;
                if (q != 0 && *(char *)q == 0) {
                    s = s->next;
                    continue;
                }
            }
            tls_98a0 += LiPrint((const char *)&g_1003f0e0, list_namestring((tagSYMBOL *)p), p->field_18);
        }
        tls_98a0 = 0;
        LiPrint(szNewline);
        s = s->next;
    }
}

// @ 0x10251bf0 open regalloc: the original saves ebx/edi in the prologue and schedules the operand-count loads after MdPrintOpcode; ours saves them later or hoists the loads
int __fastcall MdPrintInstr(Tuple *t, char *s)
{
    LiSetColumn(8);
    if (MdPrintSpecial(t))
        return 1;
    MdPrintOpcode(t);
    int n = (signed char)Opcode_oprnum[t->opcode];
    if (n <= 0)
        return 1;
    Tuple *op = (Opcode_dope[t->opcode] & 0x800) ? t->dst : t->src;
    MdPrintOperand(t, op, *(unsigned short *)&op->type & 0xfff);
    if (n <= 1)
        return 1;
    tls_0.field_98a0 += LiPrint((const char *)&g_10028578);
    if (op == t->dst)
        op = t->src;
    else
        op = op->next;
    MdPrintOperand(t, op, *(unsigned short *)&op->type & 0xfff);
    if (--n == 0)
        return 1;
    do {
        tls_0.field_98a0 += LiPrint((const char *)&g_10028578);
        op = op->next;
        MdPrintOperand(t, op, *(unsigned short *)&op->type & 0xfff);
    } while (--n != 0);
    return 1;
}

// @ 0x10251ce0 forced 0,1,2,3,4,5,7,8,9,10,6,11,12,13,14,15,16,17,18,19,20,21; reg _prev$1 esi
void __fastcall MdPrintLocal(tagSYM *s)
{
    if (s->field_c != s)
        return;
    unsigned char kind = s->field_8;
    if (kind == 3 || kind == 4 || kind == 5 || kind == 6) {
        if (kind == 5) {
            if ((s->field_9 & 0x20) == 0)
                return;
        } else {
            if (s->field_4 == 0) {
                if ((s->field_9 & 0x20) == 0)
                    return;
            }
            if (s->field_4 != 0) {
                if ((((unsigned char *)s->field_4)[0x36] & 1) == 0)
                    return;
            }
        }
    } else {
        return;
    }

    tagSYM *head = (tagSYM *)tls_123f0;
    tagSYM *prev = 0;
    while (head != 0 && s->field_28 > head->field_28) {
        prev = head;
        head = head->field_2c;
    }
    s->field_2c = head;
    if (prev != 0)
        prev->field_2c = s;
    else
        tls_123f0 = s;
}

// @ 0x10252750 open regalloc: the original saves ecx/esi/edi and keeps the TLS base in esi, the size in eax; ours saves edi/ebx/esi and keeps the size in esi
void __fastcall MdPrintPrefix(Tuple *t, Tuple *t2, int n)
{
    unsigned op = (unsigned)t2->opcode;
    switch (op) {
    case 0x4fc:
    case 0x4fe:
    case 0x4ff:
    case 0x500:
    case 0x501:
    case 0x504:
        break;
    case 0x4fd:
        if (t2->kind != 2)
            return;
        break;
    default:
        return;
    }
    int sz = iltype(t2->type);
    if (n != 0x20) {
        switch (sz) {
        case 0x14: sz = 0xd; break;
        case 0x15: sz = 0x12; break;
        case 0x16: sz = 0x11; break;
        }
    }
    tls_98a0 += LiPrint((const char *)&g_1003f17c, LiSizeToMasmSz1(sz, n));
    unsigned reg = ((unsigned)t2->block >> 10) & 7;
    if (reg != 0) {
        unsigned short idx = (unsigned short)(reg + 0x44);
        tls_98a0 += LiPrint((const char *)&g_1002d624, RegName[idx]);
    }
}

// @ 0x102516b0 open other: a 261-byte function with nested loops over the local lists and several TLS fields; the register allocation and block layout do not match
void __declspec(noinline) __fastcall LiMdFuncBegin(tagFUNC *f)
{
}

// @ 0x10251a30 open other: a 440-byte function with a jump table over operand kinds; the block layout and register allocation do not match
void __declspec(noinline) __fastcall MdPrintComment(Tuple *t, char *s, int n)
{
}

// @ 0x10251e10 open other: a 530-byte opcode switch with many cases; the branch tree and register allocation do not match
void __declspec(noinline) __fastcall MdPrintOpcode(Tuple *t)
{
}

// @ 0x10252810 open other: a 777-byte function with a large opcode switch and several printing paths; the branch tree and register allocation do not match
unsigned char __declspec(noinline) __fastcall MdPrintSpecial(Tuple *t)
{
    return 0;
}
