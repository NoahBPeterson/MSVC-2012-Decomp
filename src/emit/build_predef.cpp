// Makes the predefined segments of a module.
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
struct tagSYMBOL;
struct tagMOD {
    char field_0[0x394];
    unsigned flags;
};
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg, Fcvtcil;
extern AccessControlled<const char *, ValidateNoWorkerWrite> DataName, BssName, ConstName;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Data, Const, Bss, DeadData, DeadConst, DeadBss, Tls, STls;
extern __declspec(thread) tagMOD *tls_850;
tagSYMBOL *newseg(const char *, char *, unsigned long, int, int);
tagSYMBOL *seginit(tagSYMBOL *);
void build_Text_seg();
void build_Symbols_seg();
void build_Types_seg();
// @ 0x10100df0 forced 0,1,2,3,4,6,9,7,8,5; frame align pad
void build_predef()
{
    if (!Ltcg.value)
        build_Text_seg();
    Data.value = newseg(DataName.value, "DATA", 2, 1, 1);
    seginit(Data.value);
    Const.value = newseg(ConstName.value, "CONST", 3, 4, 1);
    seginit(Const.value);
    Bss.value = newseg(BssName.value, "BSS", 4, 3, 1);
    seginit(Bss.value);
    DeadData.value = newseg(".data$zz", "DDATA", 0x11, 0x22, 1);
    seginit(DeadData.value);
    DeadConst.value = newseg(".rdata$zz", "DCONST", 0x13, 0x23, 1);
    seginit(DeadConst.value);
    DeadBss.value = newseg(".bss$zz", "DBSS", 0x12, 0x24, 1);
    seginit(DeadBss.value);
    if (!Ltcg.value)
        build_Symbols_seg();
    if (!Ltcg.value && (tls_850->flags & 0x1000))
        build_Types_seg();
    Tls.value = newseg("_TLS", "TLS", 9, 0xb, 1);
    seginit(Tls.value);
    if (Ltcg.value && !Fcvtcil.value) {
        STls.value = newseg(".stls", "STLS", 0x18, 0xb, 1);
        seginit(STls.value);
    }
}
