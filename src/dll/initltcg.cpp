// build: /Zc:wchar_t-



template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int (__fastcall *)(void), ValidateNoWorkerWrite> pfn_FreeOneMappedFile;
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> P2IsCOM;
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
class ValidateNoWorkerWrite;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> Obj_name;
int DoStartupInits();
void DllSetSystemAllocGranularityAndILMapThreshold();
int LtcgUnmapAFileOrAnObj();
int context_main(int argc, unsigned short **argv);

// Sets the DLL up for the linker's /LTCG calls.
// @ 0x100f8340 exact
void DllInitLtcg()
{
    DoStartupInits();
    DllSetSystemAllocGranularityAndILMapThreshold();
    Ltcg.value = 1;
    P2IsCOM.value = 1;
    pfn_FreeOneMappedFile.value = LtcgUnmapAFileOrAnObj;
    context_main(0, 0);
    Obj_name.value = L"__ltcg.obj";
}
