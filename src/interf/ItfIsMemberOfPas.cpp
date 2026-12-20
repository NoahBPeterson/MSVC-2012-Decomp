// Is a symbol a member of the pointer-alias set `a`? (interf.obj)
struct PasEntry;
struct PasInfo {
    char field_0[0x20];
    unsigned flags;
};

struct tagSYM {
    int field_0;
    PasInfo *info;
    unsigned char kind;
    unsigned char flags;
    char field_a[2];
    tagSYM *field_c;
    char field_10[0x28];
    PasEntry *members;
};

struct PasEntry {
    PasEntry *next;
    tagSYM *sym;
};

struct PasMapEntry {
    unsigned first;
    unsigned field_4;
    unsigned field_8;
    unsigned field_c;
};

extern __declspec(thread) int tls_index;
extern __declspec(thread) PasEntry **tls_ebf0;
extern __declspec(thread) PasMapEntry *tls_ec1c;
extern __declspec(thread) tagSYM *tls_ec30;
extern __declspec(thread) tagSYM *tls_ec34;
extern __declspec(thread) unsigned tls_ec48;
extern __declspec(thread) unsigned tls_ec60;

// build: /O2
// @ 0x100de090 open 83% regalloc: the original keeps the pas index in esi and the TLS base in ecx (no edi); this build puts the index in edi and the TLS base in esi; the profile also peeled kind 4 out of the switch and shares the return-1 block
int __fastcall ItfIsMemberOfPas(tagSYM *sym, unsigned a)
{
    if (a == 1)
        return 1;
    tagSYM *owner = sym->field_c;
    unsigned idx = a;
    if (idx >= tls_ec48)
        idx = tls_ec1c[idx - tls_ec48].first;
    PasEntry *e;
    switch (owner->kind) {
    case 4:
    case 5:
        if (!(owner->flags & 2))
            return 0;
        if (!(owner->flags & 4)) {
            if (idx >= tls_ec60) {
                e = tls_ebf0[idx];
                if (e) {
                    do {
                        if (e->sym == owner)
                            return 1;
                        e = e->next;
                    } while (e);
                }
            }
            return 0;
        }
        e = tls_ebf0[idx];
        if (e) {
            do {
                tagSYM *s = e->sym;
                if (s->kind == 0xc) {
                    PasEntry *m = s->members;
                    if (m) {
                        do {
                            if (m->sym == owner)
                                return 1;
                            m = m->next;
                        } while (m);
                    }
                } else if (s == owner)
                    return 1;
                e = e->next;
            } while (e);
        }
        return 0;
    case 7:
    case 8: {
        if ((owner->flags & 4) && !(owner->flags & 2))
            return 0;
        e = tls_ebf0[idx];
        if (owner->info && (owner->info->flags & 0x2000)) {
            if (e) {
                do {
                    tagSYM *s = e->sym;
                    if (s == owner || s == tls_ec34)
                        return 1;
                    e = e->next;
                } while (e);
            }
        } else if (e) {
            do {
                tagSYM *s = e->sym;
                if (s == owner || s == tls_ec30)
                    return 1;
                e = e->next;
            } while (e);
        }
        return 0;
    }
    case 6:
        return 0;
    }
    return 0;
}
