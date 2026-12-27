// What the writer of the assembly listing calls to print each part: one table for x64 code, one for MSIL (/clr).
class Tuple;
struct tagFUNC;
struct tagSYMBOL;
struct initil;

struct tagListFuncTable {
    void (__fastcall *moduleBegin)(unsigned short *name);
    void (__fastcall *moduleEnd)();
    void (__fastcall *listSymbols)();
    void (__fastcall *funcEnd)(tagFUNC *);
    void (__fastcall *printInitSym)(initil *);
    void (__fastcall *printComment)(Tuple *, char *, int);
    void (__fastcall *printCodeBytes)(long, int, char *);
    tagSYMBOL *(__fastcall *printSegDef)(tagSYMBOL *, int);
    void (__fastcall *printSegDefHelper)(tagSYMBOL *, char *, int);
    tagSYMBOL *(__fastcall *printSegEnd)(tagSYMBOL *);
};

void MdModuleBegin(unsigned short *);
void MdModuleEnd();
void LiMdMasmListSymbols();
void MdFuncEnd(tagFUNC *);
void LiPrintInitSym(initil *);
void MdPrintComment(Tuple *, char *, int);
void MdPrintCodeBytes(long, int, char *);
tagSYMBOL *LiMdMasmPrintSegDef(tagSYMBOL *, int);
void LiMdX86PrintSegDefHelper(tagSYMBOL *, char *, int);
tagSYMBOL *LiMdX86PrintSegEnd(tagSYMBOL *);

void WvmMdModuleBegin(unsigned short *);
void WvmMdModuleEnd();
void LiMdWvmListSymbols();
void WvmMdFuncEnd(tagFUNC *);
void WvmMdPrintInitSym(initil *);
void WvmMdPrintComment(Tuple *, char *, int);
void WvmMdPrintCodeBytes(long, int, char *);
tagSYMBOL *WvmMdPrintSegDef(tagSYMBOL *, int);
tagSYMBOL *LiMdWvmPrintSegEnd(tagSYMBOL *);

extern const tagListFuncTable LiMdNativeFuncTable, LiMdWvmFuncTable;

// @ 0x10009f9c data
const tagListFuncTable LiMdNativeFuncTable = {
    MdModuleBegin, MdModuleEnd, LiMdMasmListSymbols, MdFuncEnd, LiPrintInitSym, MdPrintComment, MdPrintCodeBytes,
    LiMdMasmPrintSegDef, LiMdX86PrintSegDefHelper, LiMdX86PrintSegEnd,
};

// @ 0x100051d8 data
const tagListFuncTable LiMdWvmFuncTable = {
    WvmMdModuleBegin, WvmMdModuleEnd, LiMdWvmListSymbols, WvmMdFuncEnd, WvmMdPrintInitSym, WvmMdPrintComment,
    WvmMdPrintCodeBytes, WvmMdPrintSegDef, 0, LiMdWvmPrintSegEnd,
};
