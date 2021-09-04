//
// Created by admin1 on 2021/8/31.
//

#include <windows.h>
#include <iostream>
#include "include/dobby.h"

#define printf(...) fprintf(stderr, __VA_ARGS__)

DECLSPEC_NOINLINE static void dib(RegisterContext *ctx, const HookEntryInfo *info)
{
//    MessageBoxW(NULL, L"hook success", L"NICE", 0);
//    return;

#if defined(__x86_64__) || defined(_WIN64)
    if (MessageBoxA == info->target_address)
    {
        ctx->general.regs.rdx = (uint64_t)"new text";
        ctx->general.regs.r8 = (uint64_t)"new title";
    }

    if (MessageBoxW == info->target_address)
    {
        ctx->general.regs.rdx = (uint64_t)L"new text";
        ctx->general.regs.r8 = (uint64_t)L"new title";
    }

    printf("dib.info %llx\n", info);
    printf("info->target_address %llx\n", info->target_address);

    printf("flags %llx\n", ctx->flags);
    printf("rax %llx\n", ctx->general.regs.rax);
    printf("rbx %llx\n", ctx->general.regs.rbx);
    printf("rcx %llx\n", ctx->general.regs.rcx);
    printf("rdx %llx\n", ctx->general.regs.rdx);
    printf("rbp %llx\n", ctx->general.regs.rbp);
    printf("rsp %llx\n", ctx->general.regs.rsp);
    printf("rsi %llx\n", ctx->general.regs.rsi);
    printf("rdi %llx\n", ctx->general.regs.rdi);
    printf("r8 %llx\n", ctx->general.regs.r8);
    printf("r9 %llx\n", ctx->general.regs.r9);
    printf("r10 %llx\n", ctx->general.regs.r10);
    printf("r11 %llx\n", ctx->general.regs.r11);
    printf("r12 %llx\n", ctx->general.regs.r12);
    printf("r13 %llx\n", ctx->general.regs.r13);
    printf("r14 %llx\n", ctx->general.regs.r14);
    printf("r15 %llx\n", ctx->general.regs.r15);
#else
    //    ctx->general.regs.edx = (uint64_t)"NICE";
    auto esp1 = (void **)ctx->esp;
    auto esp2 = (void **)ctx->general.regs.esp;

    // hook MessageBoxA()
//    esp2[2] = (void *)"new text";
//    esp2[3] = (void *)"new title";

    // MessageBoxA() + 0x12
//    esp2[0] = (void *)"new text";
//    esp2[1] = (void *)"new title";

    // MessageBoxTimeoutA() + 0x16
    esp2[0x1c/4] = (void *)"new text";
    esp2[0x20/4] = (void *)"new title";

    printf("flags %x\n", ctx->flags);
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

static void get_os_version()
{
    OSVERSIONINFOEXA info = {0};
    info.dwOSVersionInfoSize = sizeof(OSVERSIONINFOEXA);
    GetVersionExA((LPOSVERSIONINFO)&info);//info requires typecasting

    printf("Windows version: %u.%u\n", info.dwMajorVersion, info.dwMinorVersion);
}

#if defined(__x86_64__) || defined(_WIN64)

int main(int argc, char **argv)
{
    get_os_version();
    setlocale(LC_ALL, "chs");

    //x64不能HOOK跳转指令处（JXX，CALL），会有锅
    DobbyInstrument((void *)MessageBoxA, dib); //add hook，普通测试
    DobbyInstrument((void *)MessageBoxW, dib); //add hook，普通测试
    MessageBoxW(NULL, L"HOOK START", L"MessageBoxW", 0);
    MessageBoxA(NULL, "hook me", "MessageBoxA", 0); //test hook
    MessageBoxW(NULL, L"HOOK END", L"MessageBoxW", 0);
    return 0;
}

#else
int main(int argc, char **argv)
{
    setlocale(LC_ALL, "chs");

    auto code = (void *)"\xEB\x00" "0000000000";

    auto MessageBoxTimeoutA = GetProcAddress(GetModuleHandleW(L"user32.dll"), "MessageBoxTimeoutA");
//    auto time1 = (uint64_t(*)(void *))(void*)0x7663049E;//(void *)GetProcAddress(GetModuleHandleW(L"kernelbase.dll"), "time");
//    auto time2 = (uint64_t(*)(void *))(void*)0x7663048B;//(void *)GetProcAddress(GetModuleHandleW(L"kernelbase.dll"), "time");
//    auto time2 = (uint64_t(*)(void *))(void *)GetProcAddress(GetModuleHandleW(L"kernelbase.dll"), "time");

//    DobbyInstrument((void *)MessageBoxA, dib); //add hook，普通测试
    DobbyInstrument((void *)((byte *)MessageBoxA + 0x49), dib); //add hook，测试覆盖CALL
//    DobbyInstrument((void *)((byte *)MessageBoxA + 0x10), dib); //add hook，测试覆盖CALL
//    DobbyInstrument((void *)((byte *)MessageBoxTimeoutA + 0x17), dib); //add hook，测试覆盖JE
//    MessageBoxW(NULL, L"HOOK START", L"MessageBoxW", 0);
//    DobbyInstrument((void *)((byte *)time1), dib); //add hook，测试覆盖JMP
    MessageBoxW(NULL, L"HOOK START", L"MessageBoxW", 0);
//    time2(NULL);
    MessageBoxA(NULL, "hook me", "MessageBoxA", 0); //test hook
    MessageBoxW(NULL, L"HOOK END", L"MessageBoxW", 0);
    return 0;
}
#endif


