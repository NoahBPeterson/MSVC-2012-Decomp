// build: ltcg /GS /Oi
#include "pogopdb.h"

extern __declspec(dllimport) unsigned int __stdcall PogoDbGetDllVersion();
extern "C" __declspec(noreturn) void __cdecl fatal(unsigned int code);
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoDisableCompletely;
extern unsigned int *g_103fa248;

typedef unsigned short Wide;
typedef __int64 Weight;
struct Module { int field_0; int functions; };
struct Function { char pad[0x34]; unsigned long id; };
struct Selector {
    Function *function;
    Weight weight;                                 // 0x8
};
struct History {
    int field_0, field_4;
    char pad[0x18];
    int kind;                                      // 0x20
    int field_24;
};
struct SymtabRecord { char pad[0xc]; unsigned module; };
struct Name { int field_0; const Wide *text; };
struct SymbolInfo {
    char pad[8];
    Name *name;
    char pad_c[0x50];
    unsigned char flags;                           // 0x5c
    char pad_5d[0x51];
    unsigned char field_ae;                        // 0xae
};
struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;
    SymbolInfo *symbol;
    char pad[0xf6];
    unsigned char flags;                           // 0xfe
};
struct FunctionInfo { char pad[0xfc]; unsigned flags; };
struct PogoSymbol { char pad[0x58]; FunctionInfo *info; };
struct PogoHeader { char pad[0x40]; unsigned time; };
struct ReportFile;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern const Wide g_1003cb60[], g_1003cd6c[], g_1003cd7c[], g_1003cd94[], g_1003bee8[];
extern const Wide g_100176d8[], g_1003cdc8[], g_1003cdd0[], g_100163bc[], g_1003cddc[];
extern const Wide g_1003cdec[], g_1003ce00[], g_1003ce10[], g_1003ce20[], g_1003ce34[], g_1003ce40[];
extern const char g_100163b1[], g_1003cc38[], g_1003cc88[], g_1003ccd0[], g_1003cd20[], g_1003cda8[];

char *getmem(unsigned, unsigned);
Wide *__NMSG_TEXT(unsigned);
Wide *und_namew(tagSYMBOL *, int);
int __cdecl dbprint(const char *, ...);
int __cdecl PGUSortSelector(const void *, const void *);
template<size_t N> int __cdecl swprintf_s(Wide (&)[N], const Wide *, ...);
extern "C" {
    size_t __cdecl wcslen(const Wide *);
    __declspec(dllimport) Module *__stdcall PogoDbReadModule(Module *);
    __declspec(dllimport) Weight *__stdcall PogoDbReadStream(unsigned, unsigned *);
    __declspec(dllimport) Function *__stdcall PogoDbReadFunction(Function *);
    __declspec(dllimport) int __stdcall PogoDbUpdateHistory(History *, const Wide *);
    __declspec(dllimport) int __stdcall PogoDbFormatTime_s(unsigned *, char *, unsigned);
    __declspec(dllimport) SymtabRecord *__stdcall PogoDbGetSymtabRecord(unsigned long);
    __declspec(dllimport) const Wide *__stdcall PogoDbGetSymbolW(unsigned long);
    __declspec(dllimport) unsigned long __stdcall GetEnvironmentVariableW(const Wide *, Wide *, unsigned long);
    __declspec(dllimport) void __stdcall Sleep(unsigned long);
    __declspec(dllimport) int __cdecl wcscat_s(Wide *, size_t, const Wide *);
    __declspec(dllimport) int __cdecl _wsplitpath_s(const Wide *, Wide *, size_t, Wide *, size_t,
                                                   Wide *, size_t, Wide *, size_t);
    __declspec(dllimport) int __cdecl _wmakepath_s(Wide *, size_t, const Wide *, const Wide *, const Wide *, const Wide *);
    __declspec(dllimport) int __cdecl _wfopen_s(ReportFile **, const Wide *, const Wide *);
    __declspec(dllimport) int __cdecl fwprintf(ReportFile *, const Wide *, ...);
    __declspec(dllimport) int __cdecl fclose(ReportFile *);
    __declspec(dllimport) void __cdecl qsort(void *, size_t, size_t, int (__cdecl *)(const void *, const void *));
}

// @ 0x102165c0 forced frame align pad+callee; prio t664 first; prio _used$1 2; prio _weightNote$1 3; reg t664 edi; reg _used$1 esi; reg _count$1#4 edx
void PogoDumpPGUReport()
{
    History history = { 0, 0 };
    Weight total = 0, missing = 0;
    unsigned streamSize = 0;
    ReportFile *report = 0;
    Module *module = PogoDbReadModule(0);
    Selector *rows;
    unsigned count;
    double percent, weighted;
    Wide message[125];

    if (module->functions && CGnodes.value) {
        count = 0;
        Weight *weights = PogoDbReadStream(0x18, &streamSize);
        if (weights && streamSize) {
        rows = (Selector *)getmem(8, module->functions * sizeof(Selector));
        for (Function *f = PogoDbReadFunction(0); f; f = PogoDbReadFunction(f)) {
            Weight w = *weights++;
            total += w;
            PogoSymbol *sym = (PogoSymbol *)PogoCgMapPogoSymIdToSsr(f->id);
            if (sym && (sym->info->flags & 0x2000))
                continue;
            rows[count].function = f;
            rows[count].weight = w;
            ++count;
            missing += w;
        }
        unsigned used = module->functions - count;
        percent = 100.0 * used / module->functions;
        weighted = total == 0 ? 0 : 100.0 * (total - missing) / total;
        swprintf_s(message, g_1003cb60, used, module->functions, percent, total - missing, total, weighted);
        history.kind = 4;
        PogoDbUpdateHistory(&history, message);
        const char *weightNote = g_100163b1, *note = weightNote;
        if (count)
            note = g_1003cc38;
        dbprint(g_1003cc88, module->functions - count, module->functions, percent, note);
        if (missing)
            weightNote = g_1003ccd0;
        dbprint(g_1003cd20, total - missing, total, weighted, weightNote);
        }
    }

    Wide env[8192], drive[3], dir[256], base[256], name[256], ext[256], path[260];
    unsigned long len = GetEnvironmentVariableW(g_1003cd6c, env, 8192);
    if (!len || len > 8192 || env[0] == '0')
        return;
    const Wide *filename;
    len = GetEnvironmentVariableW(g_1003cd7c, env, 8192);
    if (len - 1 <= 8191) {
        if (_wsplitpath_s(env, drive, 3, dir, 256, name, 256, ext, 256))
            return;
        if (!drive[0]) {
            if (_wsplitpath_s(PogoPGDName.value, drive, 3, base, 256, 0, 0, 0, 0))
                return;
            if (wcscat_s(base, 256, dir))
                return;
            if (_wmakepath_s(path, 260, drive, base, name, ext))
                return;
            filename = path;
        } else {
            filename = env;
        }
    } else {
        if (_wsplitpath_s(PogoPGDName.value, drive, 3, dir, 256, name, 256, 0, 0))
            return;
        if (_wmakepath_s(path, 260, drive, dir, name, g_1003cd94))
            return;
        filename = path;
    }
    unsigned waited = 0;
    int error;
    while ((error = _wfopen_s(&report, filename, g_1003bee8)) != 0) {
        if (error != 13 || waited >= 300000) {
            dbprint(g_1003cda8, filename);
            return;
        }
        Sleep(500);
        waited += 500;
    }

    const Wide *text;
    if (module->functions) {
        fwprintf(report, g_100176d8);
        fwprintf(report, __NMSG_TEXT(250));
        fwprintf(report, g_1003cdc8);
        text = __NMSG_TEXT(251);
        fwprintf(report, text, PogoPGDName.value);
        fwprintf(report, g_100176d8);
        char time[31];
        if (PogoDbFormatTime_s(&((PogoHeader *)g_103fa244)->time, time, 31))
            fwprintf(report, g_1003cdd0, time);
        text = __NMSG_TEXT(252);
        fwprintf(report, text, 62, module->functions - count, module->functions, percent);
        fwprintf(report, g_100176d8);
        text = __NMSG_TEXT(253);
        fwprintf(report, text, 62, total - missing, total, weighted);
        fwprintf(report, g_1003cdc8);
        if (count) {
            qsort(rows, count, sizeof(Selector), PGUSortSelector);
            fwprintf(report, __NMSG_TEXT(254));
            fwprintf(report, g_1003cdc8);
            text = __NMSG_TEXT(255);
            fwprintf(report, text, g_100163bc);
            fwprintf(report, g_100176d8);
            const Wide *columns = __NMSG_TEXT(257);
            text = __NMSG_TEXT(256);
            fwprintf(report, text, columns);
            fwprintf(report, g_100176d8);
            for (unsigned i = 0; i < count; ++i) {
                Selector *row = &rows[i];
                unsigned long id = row->function->id;
                SymtabRecord *rec = PogoDbGetSymtabRecord(id);
                const Wide *symbol = PogoDbGetSymbolW(id);
                unsigned length = wcslen(symbol);
                if (length > 30)
                    fwprintf(report, g_1003cddc, symbol, 32);
                else
                    fwprintf(report, g_1003cdec, symbol);
                fwprintf(report, g_1003ce00, !PogoCgMapPogoSymIdToSsr(id) ? __NMSG_TEXT(258) : __NMSG_TEXT(259));
                fwprintf(report, g_1003ce10, row->weight);
                fwprintf(report, g_1003ce20, 100.0 * row->weight / total);
                fwprintf(report, g_1003ce34, PogoDbGetSymbolW(rec->module & 0xfffff));
            }
        }
    }

    unsigned functions = 0, excluded = 0;
    for (tagCALLGRAPHNODE *node = CGnodes.value; node; node = node->next) {
        SymbolInfo *s = node->symbol;
        if ((s->flags & 2) && !(s->field_ae & 0x80)) {
            ++functions;
            if (node->flags & 1)
                ++excluded;
        }
    }
    if (functions) {
        fwprintf(report, g_100176d8);
        text = __NMSG_TEXT(260);
        fwprintf(report, text, functions - excluded, functions, 100.0 * (functions - excluded) / functions);
        fwprintf(report, g_1003cdc8);
        if (excluded) {
            fwprintf(report, __NMSG_TEXT(261));
            fwprintf(report, g_1003cdc8);
            for (tagCALLGRAPHNODE *node = CGnodes.value; node; node = node->next) {
                SymbolInfo *s = node->symbol;
                if ((s->flags & 2) && !(s->field_ae & 0x80) && (node->flags & 1))
                    fwprintf(report, g_1003ce40, und_namew((tagSYMBOL *)s, 0), s->name->text);
            }
        }
    }
    fclose(report);
}
