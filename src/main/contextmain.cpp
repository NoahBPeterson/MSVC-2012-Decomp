// Main entry point body for the compiler back-end context.
template <class T>
struct InterlockedCounter {
    T value;
};

extern int P2IsCOM;
extern int LurUnrollWhileLoopMaxCnt;
extern int CilToObjPass;
extern InterlockedCounter<long> Nerrors;

void __fastcall MainInit(int argc, unsigned short **argv);
void __fastcall MainCont();
void __fastcall MainEnd();
void __fastcall MainFinal();

// @ 0x100f8d30 open 43% frame: whole body; every instruction matches except an 8-byte aligned ebp frame (push ebp/mov ebp,esp/and esp,-8) in the original
int __fastcall context_main(int argc, unsigned short **argv)
{
    MainInit(argc, argv);
    LurUnrollWhileLoopMaxCnt = 10000;
    if (!P2IsCOM) {
        if (!CilToObjPass)
            MainCont();
        MainEnd();
    }
    MainFinal();
    return Nerrors.value;
}
