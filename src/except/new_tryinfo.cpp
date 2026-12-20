// new_tryinfo: allocate a try-info record and link it into the per-thread lists.
struct tagSEHINFO {
    tagSEHINFO *next;
    int handler;
    int field_8;
    int level;
    int field_10;
    int field_14;
    int field_18;
};
extern __declspec(thread) int tls_dbe0;
extern __declspec(thread) int tls_dbe4;
extern __declspec(thread) int tls_dd48;
extern __declspec(thread) tagSEHINFO *tls_dbf4;
char *__fastcall getmem(unsigned pool, unsigned size);
tagSEHINFO *__fastcall nearest_enclosing_try();
tagSEHINFO *__fastcall enclosing_try_or_handler();
void __fastcall except_push(tagSEHINFO *info);

// @ 0x101a2150 open 77% schedule: original lays the cold branches (level=0, tls_dd48 fallbacks) out of line and keeps an unused push ecx slot; tail walk uses ecx/eax differently
tagSEHINFO *__fastcall new_tryinfo()
{
    tagSEHINFO *info = (tagSEHINFO *)getmem(0, 0xa8);
    info->handler = 0;
    if (tls_dbe0 == tls_dd48) {
        info->level = 0;
    } else {
        info->level = tls_dbe0;
        tls_dbe0++;
    }
    info->field_10 = tls_dbe4;
    tagSEHINFO *t = nearest_enclosing_try();
    info->field_14 = t ? t->level : tls_dd48;
    t = enclosing_try_or_handler();
    info->field_18 = t ? t->level : tls_dd48;
    except_push(info);
    tagSEHINFO **p = &tls_dbf4;
    tagSEHINFO *n = *p;
    while (n) {
        p = (tagSEHINFO **)n; // next is the first member
        n = *p;
    }
    *p = info;
    return info;
}
