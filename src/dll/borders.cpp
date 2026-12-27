// Where the table of start-up functions begins and ends. Every file adds the functions that set up its global objects to the
// section `.rdata$init` (include/startup_table.h). The linker sorts sections by what follows the `$`, so these two stand in front
// of them and behind them. DoStartupInits skips the zeros.
typedef void (__cdecl *InitFunc)();
extern "C" const InitFunc InitFuncStart[], InitFuncEnd[];

#pragma section(".rdata$inia", read)
#pragma section(".rdata$iniz", read)

__declspec(allocate(".rdata$inia")) const InitFunc InitFuncStart[1] = { 0 };           // 0x1001b580
__declspec(allocate(".rdata$iniz")) const InitFunc InitFuncEnd[1] = { 0 };             // 0x1001c858

// The entry of a start-up function that is written out by hand (debug/initializers.cpp): the compiler makes the others.
#pragma section(".rdata$init", read)
void sub_102561f0();
extern "C" __declspec(allocate(".rdata$init")) const InitFunc IostreamObjectInit[1] = { (InitFunc)sub_102561f0 };       // 0x1001b638
