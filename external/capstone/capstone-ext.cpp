//
// Created by admin1 on 2021/9/1.
//

#include "../../external/capstone/libcapstone/mingw64/include/capstone/capstone.h"
#include "capstone-ext.h"

#undef  printf
#ifdef DOBBY_DEBUG
#define printf(...) fprintf(stderr, __VA_ARGS__)
#else
#define printf(...)
#endif

int cs_insn_len(void *code, size_t codelen, size_t insn_count)
{
    static csh handle = 0;

    cs_mode mode = CS_MODE_32;
#if defined(__x86_64__) || defined(_WIN64)
    mode = CS_MODE_64;
#endif

    if (0 == handle && cs_open(CS_ARCH_X86, mode, &handle))
    {
        handle = 0;
        printf("ERROR: Failed to initialize engine!\n");
        return -1;
    }

    int len = 0;
    cs_insn *insn = NULL;
    printf("cs_disasm(): %p, %zu\n", code, codelen);
    auto count = cs_disasm(handle, (unsigned char *)code, codelen, (uint64_t)code, insn_count, &insn);
    if (count)
    {
        for (size_t j = 0; j < count; j++)
        {
            printf("[*] [capstone] cs_disasm(): 0x%llx: %s %s\n", insn[j].address, insn[j].mnemonic, insn[j].op_str);
            len += insn[j].size;
        }

        cs_free(insn, count);
    }
    else
    {
        len = -2;
        printf("ERROR: Failed to disassemble given code!\n");
    }

//    cs_close(&handle);
    return len;
}
