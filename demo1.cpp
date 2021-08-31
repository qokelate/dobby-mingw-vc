//
// Created by admin1 on 2021/8/31.
//

#include <windows.h>
#include <iostream>
#include "include/dobby.h"

DECLSPEC_NOINLINE static void dib(RegisterContext *ctx, const HookEntryInfo *info)
{
    MessageBoxW(NULL, L"hook success", L"NICE", 0);

#if __x86_64__
    ctx->general.regs.rdx = (uint64_t) "new text";
    ctx->general.regs.r8 = (uint64_t) "new title";
#else
    //    ctx->general.regs.edx = (uint64_t)"NICE";
    auto esp1 = (void **)ctx->esp;
    auto esp2 = (void **)ctx->general.regs.esp;

    //    esp2[0] => return to Caller
    //    esp2[1] => arg1=0
    esp2[2] = (void *)"new text";
    esp2[3] = (void *)"new title";

    printf("eax %x\n", ctx->general.regs.eax);
    printf("ebx %x\n", ctx->general.regs.ebx);
    printf("ecx %x\n", ctx->general.regs.ecx);
    printf("edx %x\n", ctx->general.regs.edx);
    printf("ebp %x\n", ctx->general.regs.ebp);
    printf("esp %x\n", ctx->general.regs.esp);
    printf("esi %x\n", ctx->general.regs.esi);
    printf("edi %x\n", ctx->general.regs.edi);
#endif

    //  BreakPointHere;
}

int main(int argc, char **argv)
{
    setlocale(LC_ALL, "chs");

    DobbyInstrument((void *)MessageBoxA, dib); //add hook
    MessageBoxW(NULL, L"HOOK START", L"MessageBoxW", 0);
    MessageBoxA(NULL, "hook me", "MessageBoxA", 0); //test hook
    MessageBoxW(NULL, L"HOOK END", L"MessageBoxW", 0);
    return 0;
}
